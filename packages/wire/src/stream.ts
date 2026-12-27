/**
 * What a game shows, as messages that each say only what changed since the
 * last one. The encoder (server) and the decoder (client) both remember what
 * was sent, so a new client starts with a new pair, and pictures can be left
 * out while a connection is slow. A client that joins behind an open menu gets
 * the field first, as a message of its own (frame 0). The next starts afresh.
 *
 *   message: number of the frame, number of the last input the game has seen,
 *            scene flags (bit 0 field, bit 1 fresh)
 *            optional field movement receipt, pose and visible contacts
 *            [region + 1][word][words][art or register/sprite data]
 *            optional named texture changes, then 0
 *            zero repeats the drawing, one updates a field pose, otherwise
 *            drawing change count + 2 in fields or + 1 in the picture stream
 *            Ghost count, then each Hero’s drawing changes and textures
 *            the same for the inn’s guests
 *            the Extras that changed, as JSON; or nothing
 */
import { type Blocker, type Piece, signed } from "@dqix/rom/walk";
import type { SoundMessage } from "@dqix/sound/messages";
import {
  type ArtIndex,
  type ArtReader,
  firstEndingAfter,
  markRepainted,
  type Origin,
  type Paint,
  UnclassifiedArt,
} from "./art.ts";
import { Reader, Writer } from "./bytes.ts";
import { MODEL_CONFIG, validateDrawing } from "./commands.ts";
import type { Ghost } from "./ghost.ts";
import { type Drawing, ModelResources } from "./model/drawing.ts";
import type { MovieCue } from "./movies.ts";
import { MAX_DRAWING, type Movie, REGIONS, type Scene } from "./picture.ts";
import { readPose, writePose } from "./pose.ts";
import { type Binding, TextureReader, type Textures, writeTextures } from "./textures.ts";

// Only the fixed display controls and sprite attributes carry direct words.
// All palette, tile and texture memory (including Ghosts) needs art references.
const isArt = (address: number) => address >= 0x05000000 && address < 0x07000000;

/** Memory is compared in pieces of so many words. */
const PIECE = 8;
const EMPTY_BINDINGS: readonly Binding[] = [];
const TEXTURE_SETS = 128;
const WALK = 129;
const FIELD = 1,
  FRESH = 2;

const MAX_GHOSTS = 99;

export type Walk = {
  paused?: true;
  camera: number;
  scale: number;
  companions: number[];
  pieces: Piece[];
  blockers: Blocker[];
  pose: [
    x: number,
    y: number,
    z: number,
    yaw: number,
    target: number,
    speed: number,
    moving: number,
    fieldStep: number,
    accepted: number,
  ];
};

type Extras = {
  pieces?: Piece[];

  scene?: Scene;
  movie?: MovieCue | null;
  sound?: SoundMessage[];
};

/** A console accumulates writes until a picture is encoded. Only the last
 * reader can rely on a clean page. Tests can omit tracking to compare all bytes. */
export type VideoWrites = { pages: Uint8Array; repainted?: Set<number>; reader?: symbol };

/** What the game shows now. The memory is the game's own, whole. */
export type Shown = {
  walk?: Walk | undefined;
  /** Counts the game's frames, 60 a second. */
  frame: number;
  bindings?: readonly Binding[];
  origins?: Origin[];
  /** Models of the inn's guests, each captured once as they enter the room. */
  guests?: readonly Ghost[];
  memory: Uint8Array;
  video?: VideoWrites;
  /** The 3D commands, and a number that changes with every new 3D picture. */
  drawing: Uint32Array;
  drawingNumber: number;
  scene: Scene;
  movie: Movie | null;
};

function writeModel(out: Writer, { drawing, textures }: Ghost, old: Ghost | undefined, field: boolean) {
  const previous = old?.drawing;
  if (previous && drawing.length === previous.length && next(drawing, previous, 0) === drawing.length)
    out.number(0);
  else if (!field || !previous || !writePose(out, drawing, previous, true)) {
    validateDrawing(drawing);
    const changes = compare(previous ?? new Uint32Array(), drawing);
    out.number(changes.length + (field ? 2 : 1));
    writeChanges(out, changes);
  }
  writeTextures(out, textures, old?.textures ?? []);
}

// Discard after the tick. Two viewers may have different baselines after
// joining, changing visibility, swapping slots or missing a picture.
export type ModelDeltas = Map<Ghost, Map<Ghost | undefined, { field?: Uint8Array; stream?: Uint8Array }>>;

// A sheet can join neighbouring tiles into a printed label. A stamp can
// change the owner of only a few dots. Compare the source at this tile,
// independent of how a later upload split the surrounding ranges.
function paintAt(origins: readonly Origin[], at: number) {
  let key = "";
  for (let i = firstEndingAfter(origins, at); ; i++) {
    const o = origins[i];
    if (!o || o.start >= at + 32) return key;
    if (o.map) continue;
    if (o.tile) {
      const start = Math.max(at, o.start);
      const { fill, base, stamps } = o.tile;
      key += `/${start - at}:${Math.min(at + 32, o.end) - at}:${o.offset + start - o.start}:${fill}:${base?.archive}:${base?.offset}:${stamps}`;
    } else if (o.start <= at && o.end >= at + 32) return `${o.archive}:${o.offset + at - o.start}`;
  }
}

// The field overlay is shared by outdoor maps (which preload battle code)
// and indoor maps. Enter only with a real Hero, camera and collision data.
// Once inside, a movement lock alone is not a cut. B, a door or an input
// pause can remove the walk receipt and Hero range for a couple of ticks.
function fieldOf({ scene, movie, guests, walk, drawing }: Shown, previous?: string) {
  const { map, place, overlays, mapHero, hero, vitals } = scene;
  if (
    !map ||
    !place ||
    !overlays.includes(17) ||
    (overlays[0] !== 0 && overlays[0] !== 3) ||
    movie ||
    guests?.length ||
    scene.skip ||
    scene.dialogue ||
    scene.dialogueGlyphs ||
    vitals?.battle !== false
  )
    return;
  const key = `${map}/${place}/${mapHero ?? 0}`;
  if (key === previous) return key;
  if (
    walk?.pieces.length &&
    hero &&
    hero[1] >= hero[0] + 51 &&
    drawing[hero[0]] === MODEL_CONFIG &&
    drawing[hero[0] + 38] === 0xc19
  )
    return key;
}

export function cameraCut(before: Walk, after: Walk) {
  return (
    Math.abs(signed(before.camera - after.camera)) > 1024 ||
    Math.hypot(before.pose[0] - after.pose[0], before.pose[2] - after.pose[2]) > 8192
  );
}

/** The server's side: one for each client. */
export class Encoder {
  #stream: SceneEncoder | undefined;
  constructor(
    private readonly art: ArtIndex,
    private readonly missing?: () => void,
  ) {}

  /** A restored guest or skipped scene may reuse the same drawing number. */
  invalidateDrawing() {
    this.#stream = undefined;
  }

  encode(
    shown: Shown,
    sound: SoundMessage[],
    input: number,
    ghosts: readonly Ghost[] = [],
    deltas?: ModelDeltas,
  ) {
    let stream = this.#stream;
    // A Ghost pose omits the camera that the viewer always replaces.
    const field = ghosts.length && !shown.scene.hero ? undefined : fieldOf(shown, stream?.field);
    if (
      !stream ||
      stream.field !== field ||
      (field && stream.walk && shown.walk && cameraCut(stream.walk, shown.walk))
    ) {
      // A menu can open or close halfway through a two-tick picture.
      // Carry that exact drawing, including scenery outside the viewport.
      const held = stream?.held(shown);
      if (held) shown = { ...shown, drawing: held };
      stream = new SceneEncoder(this.art, field, this.missing);
      this.#stream = stream;
    }
    return stream.encode(shown, sound, input, ghosts, deltas);
  }
}

class SceneEncoder {
  walk: Walk | undefined;
  readonly #art: ArtIndex;
  readonly #out = new Writer();
  readonly #sent = REGIONS.map(([, size]) => new Uint32Array(size / 4));
  #drawing: Uint32Array = new Uint32Array(0);
  #drawingNumber = -1;
  #drawnScene?: Scene;
  #ghosts: readonly Ghost[] = [];
  #bindings = EMPTY_BINDINGS;
  #guests: readonly Ghost[] = [];
  #extras = "";
  #movie = "";
  #pieces: Piece[] = [];

  readonly #reader = Symbol();
  #video: VideoWrites | undefined;
  #origins?: Origin[];
  #retry: number[] = [];

  constructor(
    art: ArtIndex,
    readonly field: string | undefined,
    private readonly onMissingArt?: () => void,
  ) {
    this.#art = art;
  }

  held(shown: Shown) {
    if (
      this.#drawingNumber !== shown.drawingNumber ||
      this.#drawnScene?.map !== shown.scene.map ||
      this.#drawnScene.place !== shown.scene.place
    )
      return;
    const n = Math.min(this.#drawing.length, shown.drawing.length);
    if (n && next(this.#drawing, shown.drawing, 0, n) === n) return this.#drawing;
  }

  /** The next message. It is only valid until the one after it is made.
   * Ghosts are immutable snapshots. Keep their order stable for smaller deltas. */
  encode(shown: Shown, sound: SoundMessage[], input: number, ghosts: readonly Ghost[], deltas?: ModelDeltas) {
    const { memory, video, drawing, drawingNumber, scene, movie } = shown;
    const out = this.#out;
    out.clear();
    out.number(shown.frame);
    out.number(input);
    out.number((this.#drawingNumber < 0 ? FRESH : 0) | (this.field ? FIELD : 0));
    this.walk = shown.walk;
    if (shown.walk) {
      const {
        pose: [x, y, z, yaw, target, speed, moving, phase, accepted],
        blockers,
      } = shown.walk;
      out.number(WALK);
      out.number((blockers.length << 3) | (shown.walk.paused ? 4 : 0) | (moving << 1) | phase);
      out.number(accepted);
      out.number(shown.walk.scale);
      out.number(shown.walk.camera >>> 0);
      out.number(shown.walk.companions.length);
      for (const at of shown.walk.companions) out.number(at);
      for (const value of [x, y, z, yaw, target, speed]) out.number((value << 1) ^ (value >> 31));
      // Positive radius for NPCs, zero for pots and negative angles for chests.
      // Bit 16 of the chest value means the lid is closed. Below
      // the chest range, a boss pushes before the stride.
      for (const p of blockers) {
        const shape =
          "radius" in p
            ? p.radius
            : "boss" in p
              ? -131072 - p.boss
              : "pot" in p
                ? 0
                : -1 - (p.chest & 65535) - (p.closed ? 65536 : 0);
        for (const value of [p.x - x, p.y - y, p.z - z, shape]) out.number((value << 1) ^ (value >> 31));
      }
    }
    let missed = false;
    // A restore, another reader or a failed upload
    // invalidates this shortcut. Compare against our own baseline in full.
    const tracked = video && video === this.#video && video.reader === this.#reader;
    const dirty = tracked ? video.repainted : undefined;
    const origins = shown.origins ?? [];
    const repaint = this.#retry;
    this.#retry = [];
    if (!dirty || dirty.size) {
      const current = origins.slice(
        firstEndingAfter(origins, 0x06000000),
        firstEndingAfter(origins, 0x067fffff),
      );
      if (this.#origins) {
        const candidates = dirty ?? new Set<number>();
        if (!dirty) markRepainted(candidates, this.#origins, current);
        for (const at of candidates)
          if (paintAt(this.#origins, at) !== paintAt(current, at)) repaint.push(at);
        repaint.sort((a, b) => a - b);
      }
      this.#origins = current;
    }
    let cursor = 0;
    REGIONS.forEach(([address, size], region) => {
      while ((repaint[cursor] ?? Infinity) < address) cursor++;
      const named = (repaint[cursor] ?? Infinity) < address + size;
      if (tracked && !named && address >= 0x06000000 && address < 0x07000000) {
        let page = address >>> 16;
        const stop = (address + size + 65535) >>> 16;
        while (page < stop && video.pages[page] === 0) page++;
        if (page === stop) return;
      }
      const now = new Uint32Array(memory.buffer, memory.byteOffset + address, size / 4);
      const sent = this.#sent[region] as Uint32Array;
      const write = (from: number, end: number) => {
        const start = out.length;
        out.number(region + 1);
        out.number(from);
        out.number(end - from);
        const chunk = now.subarray(from, end);
        if (isArt(address)) {
          try {
            this.#art.upload(out, chunk, address + from * 4, shown.origins ?? []);
          } catch (error) {
            if (!(error instanceof UnclassifiedArt) || !this.onMissingArt) throw error;
            out.cut(start);
            // A merged run may span several unrelated tiles. Keep just the
            // unverified tiles at their previous values on both ends.
            if (end - from > PIECE) {
              for (let i = from; i < end; i += PIECE) write(i, Math.min(i + PIECE, end));
            } else {
              // Its name was not sent either. Retry even if the pixels
              // return to their old values before the next picture.
              if (address >= 0x06000000 && address < 0x06800000) this.#retry.push(address + from * 4);
              if (!missed) this.onMissingArt();
              missed = true;
            }
            return;
          }
        } else out.data(new Uint8Array(chunk.buffer, chunk.byteOffset, chunk.byteLength));
        sent.set(chunk, from);
      };
      const changed = (at: number) => {
        if (!named) return next(now, sent, at);
        while ((repaint[cursor] ?? Infinity) < address + at * 4) cursor++;
        const limit = Math.min(now.length, ((repaint[cursor] ?? Infinity) - address) / 4);
        return next(now, sent, at, limit);
      };
      for (let from = changed(0); from < now.length; ) {
        let end = Math.min(from + PIECE, now.length);
        let to = changed(end);
        while (to < now.length && to - end <= PIECE) {
          end = Math.min(to + PIECE, now.length);
          to = changed(end);
        }
        write(from, end);
        from = to;
      }
    });
    const sets = shown.bindings ?? EMPTY_BINDINGS;
    if (sets !== this.#bindings) {
      out.number(TEXTURE_SETS);
      writeTextures(out, sets, this.#bindings);
      this.#bindings = sets;
    }
    out.number(0);

    this.#video = missed ? undefined : video;
    if (video) {
      video.reader = this.#reader;
      video.pages.fill(0);
      video.repainted?.clear();
    }
    if (drawingNumber === this.#drawingNumber) out.number(0);
    else {
      if (drawing.length > MAX_DRAWING) throw Error("Oversized drawing");
      const copy = drawing.slice();
      if (!this.field || !shown.walk || !writePose(out, copy, this.#drawing, false)) {
        validateDrawing(drawing);
        const changes = compare(this.#drawing, drawing);
        out.number(changes.length + (this.field ? 2 : 1));
        writeChanges(out, changes);
      }
      this.#drawing = copy;
      this.#drawingNumber = drawingNumber;
      this.#drawnScene = scene;
    }

    const guests = shown.guests ?? [];
    this.#actors(ghosts, this.#ghosts, deltas);
    this.#actors(guests, this.#guests);
    this.#ghosts = ghosts;
    this.#guests = guests;

    const extras: Extras = {};
    const pieces = shown.walk?.pieces;
    if (
      pieces &&
      (pieces.length !== this.#pieces.length ||
        pieces.some((piece, i) => {
          const old = this.#pieces[i];
          if (!old || old.length !== piece.length) return true;
          for (let j = 0; j < piece.length; j++) if (old[j] !== piece[j]) return true;
          return false;
        }))
    ) {
      extras.pieces = pieces;
      this.#pieces = pieces.map((p) => [...p]);
    }
    const [sceneText, movieText] = [JSON.stringify(scene), JSON.stringify(movie)];
    if (sceneText !== this.#extras) extras.scene = scene;
    if (movieText !== this.#movie) extras.movie = movie && this.#art.movies.cue(movie);
    if (sound.length) extras.sound = sound;
    this.#extras = sceneText;
    this.#movie = movieText;
    if (Object.keys(extras).length) out.text(JSON.stringify(extras));
    return out.bytes;
  }

  /** Each model as the changes from the one the client has in the same place. */
  #actors(actors: readonly Ghost[], before: readonly Ghost[], deltas?: ModelDeltas) {
    if (actors.length > MAX_GHOSTS) throw new Error("Too many field actors");
    const out = this.#out;
    out.number(actors.length);
    actors.forEach((ghost, i) => {
      const previous = before[i];
      if (ghost === previous) {
        // This viewer already received this exact immutable snapshot.
        out.number(0); // drawing
        out.number(0); // textures
        return;
      }
      let models = deltas?.get(ghost);
      // Two viewers can share the same pair of snapshots in different scene kinds.
      const kind = this.field ? "field" : "stream";
      const cached = models?.get(previous);
      const delta = cached?.[kind];
      if (delta) {
        out.data(delta);
        return;
      }
      const offset = out.length;
      writeModel(out, ghost, previous, !!this.field);
      if (deltas) {
        if (!models) {
          models = new Map();
          deltas.set(ghost, models);
        }
        const pair = cached ?? {};
        pair[kind] = out.bytes.slice(offset);
        models.set(previous, pair);
      }
    });
  }
}

/** What a client learns from a message. */
type Actor = Pick<Ghost, "drawing"> & { textures: Textures };
export type DisplayGhost = Actor & Drawing;
export type Update = {
  /** A complete scene. Drop any earlier motion history at presentation. */
  cut?: true;
  walk?: Walk | undefined;
  frame: number;
  /** The number of the last input the game had seen. */
  input: number;
  models: Drawing["models"];
  textures: Textures;
  ghosts: DisplayGhost[];
  guests: DisplayGhost[];
  memory: { address: number; data: Uint8Array<ArrayBuffer>; paint?: Paint[] }[];
  /** The same array as before while the game has no new 3D picture. */
  drawing: Uint32Array;
  scene: Scene;
  movie: Movie | null;
  sound: SoundMessage[];
};

// A field Hero supplies placement, lighting and models. Substitute only
// the viewer's camera before evaluating the joints and their skin matrices.
function inCamera(raw: Uint32Array, camera: Uint32Array) {
  if (camera[0] !== MODEL_CONFIG || raw[0] !== MODEL_CONFIG) throw Error("Missing field camera");
  const result = raw.slice();
  for (let at = 0; at < raw.length; ) {
    const header = raw[at] ?? 0;
    if (header === MODEL_CONFIG) {
      result.set(camera.subarray(1, 29), at + 1);
    }
    at += (header >>> 8) + 1;
  }
  return result;
}

/** The client's side: one for each connection. Every message must go through it, in order. */
export class Decoder {
  #field: boolean | undefined;
  readonly #art: ArtReader;
  readonly #resources: ModelResources;
  #models: Drawing["models"] = new Map();
  #drawing: Uint32Array = new Uint32Array(0);
  #ghosts: Actor[] = [];
  readonly #reader: TextureReader;
  #textures: Textures = [];
  #projected: DisplayGhost[] = [];
  #camera?: Uint32Array;
  #guests: DisplayGhost[] = [];
  #scene: Scene = { overlays: [], map: "", place: 0 };
  #movie: Movie | null = null;
  #pieces: Piece[] = [];

  constructor(art: ArtReader) {
    this.#art = art;
    this.#resources = new ModelResources(art);
    this.#reader = new TextureReader(art);
  }

  decode(message: Uint8Array): Update {
    const from = new Reader(message);
    const frame = from.number(),
      input = from.number(),
      flags = from.number();
    if (flags > (FIELD | FRESH)) throw Error("Invalid scene kind");
    const field = !!(flags & FIELD);
    const memory: Update["memory"] = [];
    if (flags & FRESH) {
      if (this.#field !== undefined)
        for (const [address, size] of REGIONS) memory.push({ address, data: new Uint8Array(size) });
      this.#drawing = new Uint32Array();
      this.#models = new Map();
      this.#textures = this.#ghosts = this.#guests = this.#projected = [];
      this.#pieces = [];
      this.#scene = { overlays: [], map: "", place: 0 };
      this.#movie = null;
      this.#field = field;
    } else if (this.#field !== field) throw Error("Missing scene baseline");
    let scale = 0,
      heading = 0;
    const companions: number[] = [];
    let paused = false;
    let pose: Walk["pose"] | undefined;
    const blockers: Walk["blockers"] = [];
    let previousEnd = 0;
    for (let region = from.number(); region; region = from.number()) {
      if (region === WALK) {
        const flags = from.number(),
          accepted = from.number();
        paused = !!(flags & 4);
        if (pose || flags >= 520 || accepted > frame) throw Error("Invalid walk");
        scale = from.number();
        heading = from.number() | 0;
        const n = from.number();
        if (n > 3) throw Error("Invalid companions");
        for (let i = 0; i < n; i++) companions.push(from.number());
        const signed = () => {
          const v = from.number();
          return (v >>> 1) ^ -(v & 1);
        };
        const x = signed(),
          y = signed(),
          z = signed();
        pose = [x, y, z, signed(), signed(), signed(), (flags >> 1) & 1, flags & 1, accepted];
        for (let i = 0; i < flags >>> 3; i++) {
          const p = { x: x + signed(), y: y + signed(), z: z + signed() },
            shape = signed();
          blockers.push(
            shape > 0
              ? { ...p, radius: shape }
              : shape === 0
                ? { ...p, pot: true }
                : shape < -131072
                  ? { ...p, boss: -131072 - shape }
                  : { ...p, chest: ((-1 - shape) << 16) >> 16, closed: shape < -65536 },
          );
        }
        continue;
      }
      if (region === TEXTURE_SETS) {
        this.#textures = this.#reader.read(from, this.#textures, true);
        continue;
      }
      const bounds = REGIONS[region - 1];
      if (!bounds) throw new Error("Invalid display region");
      const [start, size] = bounds;
      const address = start + from.number() * 4;
      const bytes = from.number() * 4;
      // The encoder visits changed runs once, in ascending address order.
      if (!bytes || address < previousEnd || address + bytes > start + size)
        throw new Error("Invalid display span");
      previousEnd = address + bytes;
      const paint: Paint[] = [];
      const data = isArt(start)
        ? this.#art.read(from, bytes, address, paint)
        : Uint8Array.from(from.data(bytes));
      memory.push(paint.length ? { address, data, paint } : { address, data });
    }
    const size = from.number();
    if (size) {
      const raw = this.#read(from, size, this.#drawing, false);
      validateDrawing(raw);
      this.#models = this.#resources.resolve(raw);
      this.#drawing = raw;
    }
    for (const at of companions)
      if (this.#drawing[at] !== MODEL_CONFIG || this.#drawing[at + 38] !== 0xc19)
        throw Error("Invalid companion drawing");
    const previous = this.#ghosts;
    this.#ghosts = this.#actors(from, previous);
    const known = this.#guests;
    this.#guests = this.#actors(from, known).map((model, i) => {
      const old = known[i];
      return old && model === old ? old : this.#display(model);
    });
    const extras: Extras = from.isDone ? {} : JSON.parse(from.text());
    if (extras.pieces) this.#pieces = extras.pieces;
    if (extras.scene) this.#scene = extras.scene;
    if (extras.movie !== undefined) this.#movie = extras.movie && this.#art.movies.resolve(extras.movie);
    if (this.#scene.hero) {
      const [begin, end] = this.#scene.hero;
      if (
        !Number.isInteger(begin) ||
        !Number.isInteger(end) ||
        begin < 0 ||
        begin >= end ||
        end > this.#drawing.length
      )
        throw Error("Invalid Hero range");
    }
    const scene = this.#scene;
    const camera = this.#scene.hero && this.#drawing.subarray(...this.#scene.hero);
    if (field && this.#ghosts.length && !camera) throw Error("Missing field camera");
    this.#projected = this.#ghosts.map((model, i) => {
      const cached = this.#projected[i];
      if (cached && previous[i] === model && this.#camera === this.#drawing) return cached;
      return this.#display(model, camera);
    });
    this.#camera = this.#drawing;
    return {
      ...(flags & FRESH && { cut: true as const }),
      frame,
      input,
      memory,
      drawing: this.#drawing,
      models: this.#models,
      textures: this.#textures,
      ghosts: this.#projected,
      guests: this.#guests,
      scene,
      movie: this.#movie,
      ...(pose && {
        walk: {
          pose,
          scale,
          camera: heading,
          companions,
          pieces: this.#pieces,
          blockers,
          ...(paused && { paused: true as const }),
        },
      }),
      sound: extras.sound ?? [],
    };
  }

  #actors(from: Reader, previous: readonly Actor[]) {
    const count = from.number();
    if (count > MAX_GHOSTS) throw Error("Too many field actors");
    return Array.from({ length: count }, (_, i) => this.#model(from, previous[i]));
  }

  #read(from: Reader, size: number, old: Uint32Array, remote: boolean) {
    if (this.#field && size === 1) return readPose(from, old, remote);
    return apply(old, readChanges(from, size - (this.#field ? 2 : 1)));
  }

  #model(from: Reader, old?: Actor): Actor {
    const size = from.number();
    const previous = old?.drawing ?? new Uint32Array();
    const drawing = size ? this.#read(from, size, previous, true) : previous;
    const textures = this.#reader.read(from, old?.textures);
    if (old && !size && textures === old.textures) return old;
    return { drawing, textures };
  }

  #display(model: Actor, camera?: Uint32Array): DisplayGhost {
    const drawing = camera ? inCamera(model.drawing, camera) : model.drawing;
    validateDrawing(drawing);
    return { ...model, drawing, models: this.#resources.resolve(drawing) };
  }
}

/** The first piece from `at` on that is different, or the end. */
function next(now: Uint32Array, sent: Uint32Array, at: number, limit = now.length): number {
  let i = at;
  // Skip large unchanged spans of video memory with a native byte comparison.
  // Stop on the first changed block and locate the first changed word as usual.
  const block = 4096;
  if (typeof Buffer !== "undefined" && limit - i >= block && now[i] === sent[i]) {
    while (i + block <= limit) {
      const current = new Uint8Array(now.buffer, now.byteOffset + 4 * i, 4 * block);
      const previous = new Uint8Array(sent.buffer, sent.byteOffset + 4 * i, 4 * block);
      if (Buffer.compare(current, previous)) break;
      i += block;
    }
  }
  while (i < limit && now[i] === sent[i]) i++;
  return i < limit ? Math.max(at, i - (i % PIECE)) : limit;
}

// Two 3D pictures after another have nearly the same commands. The changes from one to the next are words:
// commands as they are, but with the arguments minus those of the old command in the same place if that is the
// same kind; and SAME + n for n commands as before, SKIP + n for n commands that are gone.
const SAME = 0xffff0000;
const SKIP = 0xfffe0000;
/** How many commands ahead one that moved is looked for. */
const AHEAD = 40;

const lengthAt = (list: Uint32Array, at: number) => 1 + ((list[at] ?? 0) >>> 8);

function compare(old: Uint32Array, now: Uint32Array): Uint32Array {
  const out = new Uint32Array(now.length * 2 + 2);
  let length = 0;
  let at = 0;
  let same = 0;
  const endSame = () => {
    if (same) out[length++] = SAME + same;
    same = 0;
  };
  for (let i = 0; i < now.length; ) {
    const size = lengthAt(now, i);
    let skipped = 0;
    let found = at;
    for (; skipped < AHEAD && found < old.length; skipped++) {
      let k = 0;
      while (k < size && old[found + k] === now[i + k]) k++;
      if (k === size) break;
      // Prefer a small delta over resynchronizing on a later copy of
      // this command and losing alignment for the rest of the model.
      if (!skipped && old[at] === now[i]) {
        skipped = AHEAD;
        break;
      }
      found += lengthAt(old, found);
    }
    if (skipped < AHEAD && found < old.length) {
      if (skipped) {
        endSame();
        out[length++] = SKIP + skipped;
      }
      if (++same === 0xffff) endSame();
      at = found + size;
    } else {
      endSame();
      const isAlike = at < old.length && old[at] === now[i];
      out[length++] = now[i] ?? 0;
      for (let k = 1; k < size; k++) out[length++] = (now[i + k] ?? 0) - (isAlike ? (old[at + k] ?? 0) : 0);
      if (isAlike) at += size;
    }
    i += size;
  }
  endSame();
  return out.subarray(0, length);
}

function apply(old: Uint32Array, changes: Uint32Array): Uint32Array<ArrayBuffer> {
  // Runs consume old words once, literals consume their own space in changes.
  const out = new Uint32Array(old.length + changes.length);
  let length = 0;
  let at = 0;
  for (let i = 0; i < changes.length; ) {
    const head = changes[i] ?? 0;
    if (head >= SKIP) {
      const start = at;
      for (let left = head & 0xffff; left > 0; left--) {
        if (at >= old.length) throw Error("Invalid drawing run");
        at += lengthAt(old, at);
      }
      if (head >= SAME) {
        if (length + at - start > MAX_DRAWING) throw Error("Oversized drawing");
        out.set(old.subarray(start, at), length);
        length += at - start;
      }
      i++;
      continue;
    }
    const size = lengthAt(changes, i);
    if (i + size > changes.length) throw Error("Truncated drawing command");
    const isAlike = at < old.length && old[at] === head;
    if (length + size > MAX_DRAWING) throw Error("Oversized drawing");
    out[length++] = head;
    for (let k = 1; k < size; k++) out[length++] = (changes[i + k] ?? 0) + (isAlike ? (old[at + k] ?? 0) : 0);
    if (isAlike) at += size;
    i += size;
  }
  return out.slice(0, length);
}

// Zigzag keeps small signed deltas to one or two bytes.
function writeChanges(out: Writer, changes: Uint32Array) {
  for (const word of changes) out.number((word << 1) ^ (word >> 31));
}

function readChanges(from: Reader, count: number) {
  // compare() reserves at most twice the maximum drawing plus two markers.
  if (count > 0x40002) throw Error("Oversized drawing changes");
  const result = new Uint32Array(count);
  for (let i = 0; i < count; i++) {
    const n = from.number();
    result[i] = (n >>> 1) ^ -(n & 1);
  }
  return result;
}

/**
 * What a game shows, as messages that each say only what changed since the
 * last one. The encoder (server) and the decoder (client) both remember what
 * was sent, so a new client starts with a new pair, and pictures can be left
 * out while a connection is slow. A client that joins behind an open menu gets
 * the field first, as a message of its own (frame 0). The next starts afresh.
 *
 *   message: number of the frame, number of the last input the game has seen
 *            HOLD and optional sound only, or a picture (RESUME after HOLD)
 *            FIELD with facts and contacts, or the native regions below
 *            [region + 1][word][words][art or register/sprite data]
 *            optional named texture changes, then 0
 *            zero retains the last drawing, one updates its pose, otherwise
 *            drawing change count + 2, signed changes
 *            Inn guest count, then each guest’s drawing changes and textures
 *            the Extras that changed, as JSON; or nothing
 */
import type { Blocker, Piece } from "@dqix/rom/walk";
import { type AudioCue, Playback } from "@dqix/sound/cues";
import type { SoundMessage } from "@dqix/sound/messages";
import type { Score } from "@dqix/sound/score";
import { applyStage, type SceneStage, type StageChange, stageChange } from "./stage.ts";

export type { Effect } from "@dqix/sound/score";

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
import { validateDrawing } from "./commands.ts";
import type { Field, FieldChange, FieldWindow, Hold } from "./facts.ts";
import {
  validDialogue,
  validFieldWindow,
  validMapDetail,
  validRecordStats,
  validSkillPanel,
  validSkillQuestion,
  validStory,
} from "./facts.ts";
import { applyField, fieldChange } from "./field.ts";
import type { Ghost } from "./ghost.ts";
import { type Drawing, ModelResources } from "./model/drawing.ts";
import type { MovieCue, MovieStart } from "./movies.ts";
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
const HOLD = 127;
const RESUME = 126;
const FIELD = 125;
const CLOCK = 1 << 13;
const OVERLAY = 1 << 14;

// A field panel needs the main chip's text planes and objects. Keep the
// map, 3D settings and textures owned by the local field renderer.
const overlayBytes = new Map<number, number>([
  [0x04000000, 0x60],
  [0x05000000, 0x400],
  [0x06000000, 0x80000],
  [0x06400000, 0x40000],
  [0x07000000, 0x400],
]);

const MAX_GUESTS = 99;
// Counts start after the retain (0) and pose (1) markers.
export const DRAWING_COUNT_OFFSET = 2;

export type Walk = {
  paused?: true;
  camera: number;
  scale: number;
  companions: number[];
  prompt?: { body: number; height: number; sprite: number };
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
  scene?: Scene;
  fieldWindow?: FieldWindow | null;
  selection?: Pick<FieldWindow, "arrow" | "input">;
  movie?: MovieCue | null;
  audio?: AudioCue[];
};

/** A console accumulates writes until a picture is encoded. Only the last
 * reader can rely on a clean page. Tests can omit tracking to compare all bytes. */
export type VideoWrites = { pages: Uint8Array; repainted?: Set<number>; reader?: symbol };

/** Regions of a native drawing replaced by local surfaces, in bytes. */
export type Cover = { at: number; size: number; objects?: true };

// A movement update precedes its visible pose by one display frame.
// Keep the surface boundary explicit, including a resume after a menu.
export type FieldFrame = {
  stage?: SceneStage;
  score?: Score;
  overlay?: true;
  facts: Field;
  step: boolean;
  language: number;
  fade: number;
  secondFade?: number;
  hud: boolean;
  map: boolean;
  accepted: number;
  locked: boolean;
};
type FieldPacket = {
  secondFade?: number;
  stage?: StageChange;
  score?: Score;
  change?: FieldChange;
  scene?: Scene;
  audio?: AudioCue[];
};

function validScore(score: Score) {
  if (!score || typeof score !== "object" || (!score.song && !score.effects)) return false;
  const uint = (n: number, max = 65535) => Number.isSafeInteger(n) && n >= 0 && n <= max;
  const s = score.song;
  if (score.attach !== undefined && (score.attach !== true || !s)) return false;
  if (
    s !== undefined &&
    (!s ||
      !["field", "battle", "victory", "jingle", "inn"].includes(s.kind) ||
      !uint(s.id) ||
      !uint(s.tick, Number.MAX_SAFE_INTEGER) ||
      !uint(s.from, s.tick) ||
      !uint(s.level, 127) ||
      !uint(s.effects, 127) ||
      (s.prepared !== undefined && s.prepared !== true) ||
      (s.fadeIn !== undefined &&
        (!s.fadeIn || !uint(s.fadeIn.tick, s.tick) || !uint(s.fadeIn.paused, s.from))) ||
      (s.delay !== undefined && !uint(s.delay)) ||
      (s.backing !== undefined &&
        (!s.backing || !uint(s.backing.id) || !uint(s.backing.from, s.from) || !uint(s.backing.level, 127))))
  )
    return false;
  const effects = score.effects;
  return (
    effects === undefined ||
    (Array.isArray(effects) &&
      effects.every((e) => {
        if (!e || typeof e !== "object") return false;
        if ("group" in e) return uint(e.group) && uint(e.id) && (e.handle === undefined || uint(e.handle));
        if ("door" in e) return uint(e.door) && typeof e.travel === "boolean";
        if ("paused" in e) return typeof e.paused === "boolean";
        if ("release" in e) return uint(e.release);
        if ("stream" in e) return uint(e.stream) && uint(e.elapsed, Number.MAX_SAFE_INTEGER);
        if (!uint(e.fade)) return false;
        if ("stop" in e) return e.stop === -1 || uint(e.stop);
        if ("volume" in e) return uint(e.volume, 127);
        return e.endStream === true;
      }))
  );
}

function checkFieldScene(scene: Scene, facts: Field) {
  if (
    !scene ||
    !["field", "dialogue"].includes(scene.screen) ||
    scene.hero ||
    scene.story ||
    scene.fieldMenu ||
    (scene.readyStory !== undefined &&
      (!validStory(scene.readyStory) || scene.screen !== "field" || scene.dialogue || scene.caption)) ||
    scene.map !== facts.place.map ||
    scene.place !== facts.place.id ||
    (scene.dialogue !== undefined && !validDialogue(scene.dialogue)) ||
    (scene.caption !== undefined &&
      (scene.dialogue || !validDialogue(scene.caption) || scene.caption.prompt || scene.caption.ahead.length))
  )
    throw Error("Invalid field scene");
}

/** What the game shows now. The memory is the game's own, whole. */
export type Shown = {
  field?: FieldFrame;
  /** Keep displaying the last committed picture while the game runs a hidden task. */
  hold?: boolean;
  /** Counts the game's frames, 60 a second. */
  frame: number;
  bindings?: readonly Binding[];
  origins?: Origin[];
  /** Models of the inn's guests, each captured once as they enter the room. */
  guests?: readonly Ghost[];
  memory: Uint8Array;
  video?: VideoWrites;
  covers?: Cover[];
  /** The 3D commands, and a number that changes with every new 3D picture. */
  drawing: Uint32Array;
  drawingNumber: number;
  scene: Scene;
  fieldWindow?: FieldWindow;
  movie: MovieStart | null;
};

function writeDrawing(out: Writer, drawing: Uint32Array, old: Uint32Array) {
  if (writePose(out, drawing, old)) return;
  validateDrawing(drawing);
  const changes = compare(old, drawing);
  out.number(changes.length + DRAWING_COUNT_OFFSET);
  writeChanges(out, changes);
}

function writeModel(out: Writer, { drawing, textures }: Ghost, old: Ghost | undefined) {
  const previous = old?.drawing;
  if (previous && drawing.length === previous.length && next(drawing, previous, 0) === drawing.length)
    out.number(0);
  else writeDrawing(out, drawing, previous ?? new Uint32Array());
  writeTextures(out, textures, old?.textures ?? []);
}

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

/** The server's side: one for each client. */
export class Encoder {
  readonly #art: ArtIndex;
  readonly #out = new Writer();
  readonly #sent = REGIONS.map(([, size]) => new Uint32Array(size / 4));
  #drawing: Uint32Array = new Uint32Array(0);
  #drawingNumber = -1;
  #bindings = EMPTY_BINDINGS;
  #guests: readonly Ghost[] = [];
  #extras = "";
  #fieldWindow: string | undefined;
  #selection: string | undefined;
  #movie = "";

  readonly #reader = Symbol();
  #video: VideoWrites | undefined;
  #origins: Origin[] | undefined;
  #retry: number[] = [];
  #covered = "";
  #held = false;
  #overlay = false;
  #field: Field | undefined;
  #stage: SceneStage | undefined;

  constructor(
    art: ArtIndex,
    private readonly onMissingArt?: () => void,
  ) {
    this.#art = art;
  }

  /** A guest returned to an earlier drawing counter. Keep the client's delta history. */
  invalidateDrawing() {
    this.#drawingNumber = -1;
  }

  /** The next message. It is only valid until the one after it is made. */
  encode(shown: Shown, audio: AudioCue[], input: number) {
    const { drawing, drawingNumber, scene, movie } = shown;
    const out = this.#out;
    out.clear();
    out.number(shown.frame);
    out.number(input);
    if (shown.hold) {
      this.#held = true;
      out.number(HOLD);
      if (audio.length) out.text(JSON.stringify(audio));
      return out.bytes;
    }
    if (this.#held) {
      out.number(RESUME);
      this.#held = false;
    }
    if (shown.field) {
      if (drawing.length || shown.guests?.length || shown.bindings?.length || movie || shown.fieldWindow)
        throw Error("Competing field picture");
      const { facts, step, hud, map, locked, language, fade, accepted } = shown.field;
      checkFieldScene(scene, facts);
      const packet: FieldPacket = {};
      const stage = stageChange(shown.field.stage, this.#stage);
      if (stage !== undefined) packet.stage = stage;
      if (shown.field.secondFade !== undefined) packet.secondFade = shown.field.secondFade;
      if (shown.field.score) packet.score = shown.field.score;
      const delta = facts !== this.#field ? fieldChange(facts, this.#field) : undefined;
      const clock = Array.isArray(delta) && delta.every((n) => n >>> 0 === n) ? delta : undefined;
      if (!clock && delta) packet.change = delta;
      const key = JSON.stringify(scene);
      if (!this.#field || key !== this.#extras) packet.scene = scene;
      if (audio.length) packet.audio = audio;
      // An unchanged display frame needs only the clock, locks and fade.
      out.number(FIELD);
      out.number(
        (step ? 1 : 0) |
          (hud ? 2 : 0) |
          (locked ? 4 : 0) |
          (map ? 8 : 0) |
          (language << 4) |
          ((fade + 16) << 7) |
          (clock ? CLOCK : 0) |
          (shown.field.overlay ? OVERLAY : 0),
      );
      out.number(accepted);
      if (clock) {
        out.number(clock[0]);
        out.number(clock[1]);
      }
      if (shown.field.overlay) {
        if (!this.#overlay) {
          this.#video = undefined;
          this.#retry = [];
          this.#origins = undefined;
          for (const region of this.#sent) region.fill(0);
        }
        this.#writeMemory(shown);
      }
      this.#overlay = !!shown.field.overlay;
      if (
        packet.change ||
        packet.scene ||
        packet.audio ||
        packet.score ||
        packet.stage !== undefined ||
        packet.secondFade !== undefined
      )
        out.text(JSON.stringify(packet));
      this.#extras = key;
      this.#stage = shown.field.stage;
      this.#field = facts;
      return out.bytes;
    }
    if (this.#field) {
      // Native chips were cleared for the local world. Rebuild them even
      // when the game returns to the very same page and drawing number.
      this.#stage = undefined;
      this.#field = undefined;
      this.#overlay = false;
      this.#video = undefined;
      this.#retry = [];
      this.#drawingNumber = -1;
      this.#drawing = new Uint32Array();
      this.#bindings = EMPTY_BINDINGS;
      this.#guests = [];
      this.#movie = this.#extras = "";
      this.#selection = undefined;
      this.#fieldWindow = undefined;
      for (const region of this.#sent) region.fill(0);
    }
    this.#writeMemory(shown);
    if (drawingNumber === this.#drawingNumber) out.number(0);
    else {
      if (drawing.length > MAX_DRAWING) throw Error("Oversized drawing");
      const copy = drawing.slice();
      writeDrawing(out, copy, this.#drawing);
      this.#drawingNumber = drawingNumber;
      this.#drawing = copy;
    }

    const guests = shown.guests ?? [];
    if (guests.length > MAX_GUESTS) throw new Error("Too many field actors");
    out.number(guests.length);
    for (const [i, guest] of guests.entries()) writeModel(out, guest, this.#guests[i]);
    this.#guests = guests;

    const extras: Extras = {};
    const [sceneText, movieText] = [JSON.stringify(scene), JSON.stringify(movie)];
    if (sceneText !== this.#extras) extras.scene = scene;
    // A moving arrow should not resend every map name or party member.
    if (shown.fieldWindow) {
      const { arrow, input, ...contents } = shown.fieldWindow;
      const fieldWindow = JSON.stringify(contents);
      const selection = JSON.stringify([arrow, input]);
      if (fieldWindow !== this.#fieldWindow) extras.fieldWindow = shown.fieldWindow;
      else if (selection !== this.#selection)
        extras.selection = { ...(arrow && { arrow }), ...(input && { input }) };
      this.#fieldWindow = fieldWindow;
      this.#selection = selection;
    } else if (this.#fieldWindow) {
      extras.fieldWindow = null;
      this.#fieldWindow = undefined;
      this.#selection = undefined;
    }
    if (movieText !== this.#movie) extras.movie = movie && this.#art.movies.cue(movie);
    if (audio.length) extras.audio = audio;
    this.#extras = sceneText;
    this.#movie = movieText;
    if (Object.keys(extras).length) out.text(JSON.stringify(extras));
    return out.bytes;
  }
  #writeMemory(shown: Shown) {
    const { memory, video } = shown;
    const out = this.#out;
    let missed = false;
    // A restore, another reader or a failed upload
    // invalidates this shortcut. Compare against our own baseline in full.
    const covers = shown.covers ?? [];
    const key = covers.map((c) => [c.at, c.size]).join();
    const tracked = key === this.#covered && video && video === this.#video && video.reader === this.#reader;
    this.#covered = key;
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
          if (
            !covers.some((c) => at >= c.at && at < c.at + c.size) &&
            paintAt(this.#origins, at) !== paintAt(current, at)
          )
            repaint.push(at);
        repaint.sort((a, b) => a - b);
      }
      this.#origins = current;
    }
    let cursor = 0;
    REGIONS.forEach(([address, length], region) => {
      const size = shown.field ? overlayBytes.get(address) : length;
      if (!size) return;
      while ((repaint[cursor] ?? Infinity) < address) cursor++;
      const named = (repaint[cursor] ?? Infinity) < address + size;
      if (tracked && !named && address >= 0x06000000 && address < 0x07000000) {
        let page = address >>> 16;
        const stop = (address + size + 65535) >>> 16;
        while (page < stop && video.pages[page] === 0) page++;
        if (page === stop) return;
      }
      const raw = new Uint32Array(memory.buffer, memory.byteOffset + address, size / 4);
      let now = raw;
      for (const c of covers) {
        if (c.at < address || c.at >= address + size) continue;
        if (now === raw) now = raw.slice();
        const from = (c.at - address) / 4,
          end = from + c.size / 4;
        if (c.objects) {
          // Keep the affine coefficients in the unused fourth halves.
          for (let i = from; i < end; i += 2) {
            now[i] = 512;
            now[i + 1] = (now[i + 1] ?? 0) & 0xffff0000;
          }
        } else new Uint16Array(now.buffer, now.byteOffset, now.length * 2).fill(0, from * 2, end * 2);
      }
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
    if (!shown.field && sets !== this.#bindings) {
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
  }
}

function readDrawing(from: Reader, size: number, old: Uint32Array) {
  return size === 1 ? readPose(from, old) : apply(old, readChanges(from, size - DRAWING_COUNT_OFFSET));
}

/** What a client learns from a message. */
type Actor = Pick<Ghost, "drawing"> & { textures: Textures };
export type DisplayGhost = Actor & Drawing;
export type Update = {
  field?: FieldFrame;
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
  fieldWindow?: FieldWindow;
  movie: Movie | null;
  sound: SoundMessage[];
};

/** The client's side: one for each connection. Every message must go through it, in order. */
export class Decoder {
  readonly #art: ArtReader;
  readonly #resources: ModelResources;
  #models: Drawing["models"] = new Map();
  #drawing: Uint32Array = new Uint32Array(0);
  readonly #reader: TextureReader;
  #textures: Textures = [];
  #guests: DisplayGhost[] = [];
  #fieldWindow: FieldWindow | undefined;
  #scene: Scene = { screen: "field", map: "", place: 0 };
  #movie: MovieCue | null = null;
  readonly #playback = new Playback();
  #startsAfresh = false;
  #held = false;
  #field: Field | undefined;
  #stage: SceneStage | undefined;

  constructor(art: ArtReader) {
    this.#art = art;
    this.#resources = new ModelResources(art);
    this.#reader = new TextureReader(art);
  }

  decode(message: Uint8Array): Update {
    const update = this.tick(message);
    if ("hold" in update) throw Error("Expected a picture");
    return update;
  }

  tick(message: Uint8Array): Update | Hold {
    const from = new Reader(message);
    const frame = from.number();
    const input = from.number();
    let first = from.number();
    if (first === HOLD) {
      const audio: AudioCue[] = from.isDone ? [] : JSON.parse(from.text());
      if (!frame || !from.isDone || !Array.isArray(audio)) throw Error("Invalid hold");
      this.#held = true;
      return { hold: true, frame, input, sound: this.#playback.read(audio, frame) };
    }
    if (this.#held !== (first === RESUME)) throw Error("Missing resume");
    if (this.#held) {
      this.#held = false;
      first = from.number();
    }
    if (first === FIELD) {
      const flags = from.number(),
        accepted = from.number();
      const step = !!(flags & 1),
        hud = !!(flags & 2),
        locked = !!(flags & 4),
        map = !!(flags & 8);
      const language = (flags >> 4) & 7,
        fade = ((flags & (CLOCK - 1)) >>> 7) - 16;
      const clock = flags & CLOCK ? [from.number(), from.number()] : undefined;
      const overlay = !!(flags & OVERLAY);
      const memory: Update["memory"] = [];
      if (overlay) this.#readMemory(from, from.number(), memory, true);
      const packet: FieldPacket = from.isDone ? {} : JSON.parse(from.text());
      const { change, scene, audio, score, stage, secondFade, ...extra } = packet;
      if (
        !from.isDone ||
        !frame ||
        flags >= 2 * OVERLAY ||
        (clock && change !== undefined) ||
        Object.keys(extra).length ||
        accepted > frame ||
        language < 1 ||
        language > 5 ||
        Math.abs(fade) > 16 ||
        (secondFade !== undefined && (!Number.isInteger(secondFade) || Math.abs(secondFade) > 16)) ||
        (score !== undefined && !validScore(score)) ||
        (audio !== undefined && !Array.isArray(audio))
      )
        throw Error("Invalid field frame");
      const delta = clock ?? change;
      const facts = delta === undefined ? this.#field : applyField(delta, this.#field);
      if (!facts || (!this.#field && !scene)) throw Error("Missing field start");
      const current = scene ?? this.#scene;
      checkFieldScene(current, facts);
      const sound = this.#playback.read(audio ?? [], frame);
      let schedule = score;
      this.#stage = applyStage(this.#stage, stage, (e) => {
        if (score?.attach) return;
        schedule ??= {};
        schedule.effects ??= [];
        schedule.effects.push(e);
      });
      this.#field = facts;
      this.#scene = current;
      return {
        field: {
          facts,
          step,
          language,
          fade,
          ...(secondFade !== undefined && { secondFade }),
          hud,
          map,
          accepted,
          locked,
          ...(this.#stage && { stage: this.#stage }),
          ...(schedule && { score: schedule }),
          ...(overlay && { overlay: true }),
        },
        frame,
        input,
        memory,
        drawing: new Uint32Array(),
        models: new Map(),
        textures: [],
        ghosts: [],
        guests: [],
        scene: current,
        movie: null,
        sound,
      };
    }
    if (this.#field) {
      this.#stage = undefined;
      this.#field = undefined;
      this.#startsAfresh = true;
      this.#models = new Map();
      this.#fieldWindow = undefined;
      this.#movie = null;
    }
    const memory: Update["memory"] = [];
    if (this.#startsAfresh) {
      this.#drawing = new Uint32Array();
      this.#textures = this.#guests = [];
      for (const [address, size] of REGIONS) memory.push({ address, data: new Uint8Array(size) });
    }
    this.#startsAfresh = !frame;
    this.#readMemory(from, first, memory);
    const size = from.number();
    if (size) {
      const raw = readDrawing(from, size, this.#drawing);
      validateDrawing(raw);
      this.#models = this.#resources.resolve(raw);
      this.#drawing = raw;
    }
    const known = this.#guests;
    this.#guests = this.#actors(from, known).map((model, i) => {
      const old = known[i];
      return old && model === old ? old : this.#display(model);
    });
    const extras: Extras = from.isDone ? {} : JSON.parse(from.text());
    if ("sound" in extras || (extras.movie && ("frame" in extras.movie || "subtitle" in extras.movie)))
      throw Error("Unexpected legacy media");
    if (extras.scene) {
      if (extras.scene.dialogue !== undefined && !validDialogue(extras.scene.dialogue))
        throw Error("Invalid dialogue");
      const caption = extras.scene.caption;
      if (
        caption !== undefined &&
        (!validDialogue(caption) || caption.prompt || caption.ahead.length || extras.scene.dialogue)
      )
        throw Error("Invalid caption");
      if (
        extras.scene.mapDetail !== undefined &&
        (!validMapDetail(extras.scene.mapDetail) || extras.scene.skillPanel)
      )
        throw Error("Invalid map detail");
      if (
        extras.scene.recordStats !== undefined &&
        (!validRecordStats(extras.scene.recordStats) || extras.scene.skillPanel || extras.scene.mapDetail)
      )
        throw Error("Invalid record stats");
      if (extras.scene.skillPanel !== undefined && !validSkillPanel(extras.scene.skillPanel))
        throw Error("Invalid skill panel");
      if (extras.scene.skillQuestion !== undefined && !validSkillQuestion(extras.scene.skillQuestion))
        throw Error("Invalid skill question");
      const ready = extras.scene.readyStory;
      if (
        ready !== undefined &&
        (!validStory(ready) || extras.scene.screen !== "field" || caption || extras.scene.dialogue)
      )
        throw Error("Invalid field summary");
      const story = extras.scene.story;
      if (
        story !== undefined &&
        (!validStory(story) || extras.scene.screen !== "pages" || caption || extras.scene.dialogue)
      )
        throw Error("Invalid story summary");
      this.#scene = extras.scene;
    }
    if (extras.selection !== undefined) {
      if (!this.#fieldWindow || extras.fieldWindow !== undefined || !extras.selection)
        throw Error("Unexpected selection");
      const { arrow, input } = extras.selection;
      const next = { ...this.#fieldWindow };
      delete next.arrow;
      delete next.input;
      if (arrow) next.arrow = arrow;
      if (input) next.input = input;
      if (!validFieldWindow(next)) throw Error("Invalid selection");
      this.#fieldWindow = next;
    }
    if (extras.fieldWindow !== undefined) {
      if (extras.fieldWindow !== null && !validFieldWindow(extras.fieldWindow))
        throw Error("Invalid field window");
      this.#fieldWindow = extras.fieldWindow ?? undefined;
    }
    if (
      this.#fieldWindow &&
      (("records" in this.#fieldWindow
        ? this.#scene.screen !== "pages"
        : "maps" in this.#fieldWindow
          ? this.#scene.screen !== "pages" && this.#scene.screen !== "field"
          : !this.#scene.fieldMenu) ||
        (this.#scene.list && this.#fieldWindow.input) ||
        this.#scene.story ||
        (!("records" in this.#fieldWindow || "skills" in this.#fieldWindow || "maps" in this.#fieldWindow) &&
          (this.#scene.dialogue || this.#scene.caption)))
    )
      throw Error("Unexpected field window");
    if (extras.movie !== undefined) this.#movie = extras.movie;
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
    return {
      frame,
      input,
      memory,
      drawing: this.#drawing,
      models: this.#models,
      textures: this.#textures,
      ghosts: [],
      guests: this.#guests,
      scene,
      ...(this.#fieldWindow && { fieldWindow: this.#fieldWindow }),
      movie: this.#movie && this.#art.movies.resolve(this.#movie, frame),
      sound: this.#playback.read(extras.audio ?? [], frame),
    };
  }

  #readMemory(from: Reader, first: number, memory: Update["memory"], overlay = false) {
    let previousEnd = 0;
    for (let region = first; region; region = from.number()) {
      if (!overlay && region === TEXTURE_SETS) {
        this.#textures = this.#reader.read(from, this.#textures, true);
        continue;
      }
      const bounds = REGIONS[region - 1];
      if (!bounds) throw new Error("Invalid display region");
      const [start, length] = bounds;
      const size = overlay ? overlayBytes.get(start) : length;
      if (!size) throw Error("Invalid field overlay");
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
  }

  #actors(from: Reader, previous: readonly Actor[]) {
    const count = from.number();
    if (count > MAX_GUESTS) throw Error("Too many field actors");
    return Array.from({ length: count }, (_, i) => this.#model(from, previous[i]));
  }

  #model(from: Reader, old?: Actor): Actor {
    const size = from.number();
    const previous = old?.drawing ?? new Uint32Array();
    const drawing = size ? readDrawing(from, size, previous) : previous;
    const textures = this.#reader.read(from, old?.textures);
    if (old && !size && textures === old.textures) return old;
    return { drawing, textures };
  }

  #display(model: Actor): DisplayGhost {
    const { drawing } = model;
    validateDrawing(drawing);
    return { ...model, models: this.#resources.resolve(drawing) };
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

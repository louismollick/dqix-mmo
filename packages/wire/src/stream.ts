/**
 * What a game shows, as messages that each say only what changed since the
 * last one. The encoder (server) and the decoder (client) both remember what
 * was sent, so a new client starts with a new pair, and pictures can be left
 * out while a connection is slow.
 *
 *   message: number of the frame, number of the last input the game has seen
 *            [region + 1][word][words][art or register/sprite data], then 0
 *            1 and the 3D commands and lists that changed, or 0
 *            Ghost count, then each Hero’s drawing changes, meshes and textures
 *            the Extras that changed, as JSON; or nothing
 */
import type { SoundMessage } from "@dqix/sound/messages";
import type { ArtIndex, ArtReader } from "./art.ts";
import { Reader, Writer } from "./bytes.ts";
import { type Ghost, PALETTES, type ProjectedGhost } from "./ghost.ts";
import type { MovieCue } from "./movies.ts";
import { COMMAND_WORDS, DRAW_FROM_MEMORY, type Movie, type Picture, REGIONS, type Scene } from "./picture.ts";

// Only the fixed display controls and sprite attributes carry direct words.
// All palette, tile and texture memory (including Ghosts) needs art references.
const isArt = (address: number) => address >= 0x05000000 && address < 0x07000000;

/** Memory is compared in pieces of so many words. */
const PIECE = 8;
/** 3D command lists that weren't drawn for this many pictures are forgotten, on both sides. */
const KEPT = 600;

type Extras = {
  // Guests enter one at a time. Null retains a model at the same slot.
  guestModels?: (string | null)[];
  scene?: Scene;
  movie?: MovieCue | null;
  sound?: SoundMessage[];
};

/** What the game shows now. The memory is the game's own, whole. */
export type Shown = {
  /** Counts the game's frames, 60 a second. */
  frame: number;
  origins?: Picture["origins"];
  guestModels?: Picture["guestModels"];
  memory: Uint8Array;
  /** The 3D commands, and a number that changes with every new 3D picture. */
  drawing: Uint32Array;
  drawingNumber: number;
  scene: Scene;
  movie: Movie | null;
};

/** The command lists by address, each with the picture that last drew it. */
class Lists {
  readonly #lists = new Map<number, { bytes: Uint8Array<ArrayBuffer>; drawn: number }>();
  #now = 0;

  get(address: number) {
    return this.#lists.get(address)?.bytes;
  }

  set(address: number, bytes: Uint8Array<ArrayBuffer>) {
    this.#lists.set(address, { bytes, drawn: this.#now });
  }

  /** Call once for each picture, with the addresses that it draws. */
  use(addresses: Iterable<number>) {
    this.#now++;
    for (const address of addresses) {
      const list = this.#lists.get(address);
      if (list) list.drawn = this.#now;
    }
    for (const [address, { drawn }] of this.#lists) if (drawn < this.#now - KEPT) this.#lists.delete(address);
  }

  all(): Map<number, Uint8Array> {
    return new Map([...this.#lists].map(([address, { bytes }]) => [address, bytes]));
  }
}

/** The lists that commands draw: [address, length]. */
function* drawn(drawing: Uint32Array): Generator<[number, number]> {
  if (drawing.length > 0x20000) throw new Error("Oversized drawing");
  for (let i = 0; i < drawing.length; ) {
    const header = drawing[i++] ?? 0;
    const op = header & 255;
    const count = header >>> 8;
    if (count !== (op === DRAW_FROM_MEMORY ? 2 : COMMAND_WORDS[op]) || i + count > drawing.length)
      throw new Error("Invalid drawing command");
    if (op === DRAW_FROM_MEMORY) yield [drawing[i] ?? 0, drawing[i + 1] ?? 0];
    i += count;
  }
}

/** A field Ghost is a delta. An inn guest uses the same model format, captured
 * just once before the temporary NPC model and its textures are released. */
export function writeModel(
  out: Writer,
  art: ArtIndex,
  { drawing, lists, textures, source }: ProjectedGhost,
  old?: Ghost,
) {
  for (const [id, size] of drawn(drawing)) {
    if (!size || lists.get(id)?.length !== size) throw new Error("Invalid Ghost mesh");
  }
  if (old && drawing.length === old.drawing.length && next(drawing, old.drawing, 0) === drawing.length)
    out.number(0);
  else {
    const changes = compare(old?.drawing ?? new Uint32Array(), drawing);
    out.number(changes.length);
    out.data(inPlanes(changes));
  }
  assets(out, art, lists, old?.lists, true);
  assets(out, art, textures, old?.textures, false, source);
}

/** [key + 1][words][art]. Zero words remove a mesh or texture. Zero key ends the changes. */
function assets(
  out: Writer,
  art: ArtIndex,
  now: Map<number, Uint8Array>,
  old: Map<number, Uint8Array> | undefined,
  mesh: boolean,
  source?: ProjectedGhost["source"],
) {
  for (const [id, bytes] of now) {
    const words = asWords(bytes);
    const before = old?.get(id);
    if (before?.length === bytes.length && next(words, asWords(before), 0) === words.length) continue;
    out.number(id + 1);
    out.number(words.length);
    const address = source?.addresses.get(id);
    if (mesh) art.meshes.write(out, words);
    else if (source && address !== undefined) art.upload(out, words, address, source.origins);
    else art.write(out, words);
  }
  if (old)
    for (const id of old.keys()) {
      if (now.has(id)) continue;
      out.number(id + 1);
      out.number(0);
    }
  out.number(0);
}

/** The server's side: one for each client. */
export class Encoder {
  readonly #art: ArtIndex;
  readonly #out = new Writer();
  readonly #sent = REGIONS.map(([, size]) => new Uint32Array(size / 4));
  readonly #lists = new Lists();
  #drawing = new Uint32Array(0);
  #drawingNumber = -1;
  #ghosts: readonly Ghost[] = [];
  #guestModels: readonly string[] | undefined;
  #extras = "";
  #movie = "";

  constructor(art: ArtIndex) {
    this.#art = art;
  }

  /** A guest returned to an earlier drawing counter. Keep the client's delta history. */
  invalidateDrawing() {
    this.#drawingNumber = -1;
  }

  /** A reconnect can start with one silent field view for the menu background.
   * It primes the same delta stream as the live frames, which start at 1. */
  background(picture: Picture) {
    return this.encode({ ...picture, frame: 0, drawingNumber: -2 }, [], 0);
  }

  /** The next message. It is only valid until the one after it is made.
   * Ghosts are immutable snapshots. Keep their order stable for smaller deltas. */
  encode(
    shown: Shown | (Picture & { frame: 0; drawingNumber: -2 }),
    sound: SoundMessage[],
    input: number,
    ghosts: readonly ProjectedGhost[] = [],
  ) {
    const { memory, drawing, drawingNumber, scene, movie } = shown;
    const out = this.#out;
    out.clear();
    out.number(shown.frame);
    out.number(input);
    REGIONS.forEach(([address, size], region) => {
      const bytes = Array.isArray(memory) ? memory[region] : memory;
      if (!bytes) throw new Error("Missing display region");
      const now = new Uint32Array(
        bytes.buffer,
        bytes.byteOffset + (Array.isArray(memory) ? 0 : address),
        size / 4,
      );
      const sent = this.#sent[region] as Uint32Array;
      for (let from = next(now, sent, 0); from < now.length; ) {
        let end = Math.min(from + PIECE, now.length);
        let to = next(now, sent, end);
        while (to < now.length && to - end <= PIECE) {
          end = Math.min(to + PIECE, now.length);
          to = next(now, sent, end);
        }
        out.number(region + 1);
        out.number(from);
        out.number(end - from);
        const chunk = now.subarray(from, end);
        if (isArt(address)) this.#art.upload(out, chunk, address + from * 4, shown.origins ?? []);
        else out.data(new Uint8Array(chunk.buffer, chunk.byteOffset, chunk.byteLength));
        sent.set(now.subarray(from, end), from);
        from = to;
      }
    });
    out.number(0);

    if (drawingNumber === this.#drawingNumber) out.number(0);
    else {
      this.#drawingNumber = drawingNumber;
      out.number(1);
      this.#encodeLists("lists" in shown ? shown.lists : shown.memory, drawing);
      const changes = compare(this.#drawing, drawing);
      out.number(changes.length);
      out.data(inPlanes(changes));
      this.#drawing = drawing.slice();
    }

    out.number(ghosts.length);
    ghosts.forEach((ghost, i) => {
      writeModel(out, this.#art, ghost, this.#ghosts[i]);
    });
    this.#ghosts = ghosts;

    const extras: Extras = {};
    if (shown.guestModels !== this.#guestModels) {
      if (shown.guestModels?.length || this.#guestModels?.length)
        extras.guestModels = (shown.guestModels ?? []).map((packet, i) =>
          packet === this.#guestModels?.[i] ? null : packet,
        );
      this.#guestModels = shown.guestModels;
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

  /** The lists that are new or not what they were: [address][words][art], then 0. */
  #encodeLists(memory: Uint8Array | Picture["lists"], drawing: Uint32Array) {
    const seen = new Set<number>();
    for (const [address, length] of drawn(drawing)) {
      if (address < 0x02000000 || !length || length % 4 || address + length > 0x02400000)
        throw new Error("Invalid drawing address");
      if (seen.has(address)) continue;
      seen.add(address);
      // Some lists don't start at a word.
      const bytes = memory instanceof Map ? memory.get(address) : memory.subarray(address, address + length);
      if (!bytes || bytes.byteLength !== length) throw new Error("Invalid drawing list");
      const now =
        bytes.byteOffset % 4
          ? new Uint32Array(bytes.slice(0, length).buffer)
          : new Uint32Array(bytes.buffer, bytes.byteOffset, length / 4);
      const sent = this.#lists.get(address);
      if (sent?.length === length && next(now, new Uint32Array(sent.buffer), 0) === now.length) continue;
      this.#out.number(address);
      this.#out.number(now.length);
      this.#art.meshes.write(this.#out, now);
      this.#lists.set(address, new Uint8Array(now.slice().buffer));
    }
    this.#out.number(0);
    this.#lists.use(seen);
  }
}

/** What a client learns from a message. */
export type Update = {
  frame: number;
  /** The number of the last input the game had seen. */
  input: number;
  ghosts: Ghost[];
  guests: Ghost[];
  memory: { address: number; data: Uint8Array<ArrayBuffer> }[];
  /** The same array as before while the game has no new 3D picture. */
  drawing: Uint32Array;
  lists: Map<number, Uint8Array>;
  scene: Scene;
  movie: Movie | null;
  sound: SoundMessage[];
};

/** The client's side: one for each connection. Every message must go through it, in order. */
export class Decoder {
  readonly #art: ArtReader;
  readonly #lists = new Lists();
  #drawing = new Uint32Array(0);
  #ghosts: Ghost[] = [];
  #guests: Ghost[] = [];
  #scene: Scene = { overlays: [], map: "", place: 0 };
  #movie: Movie | null = null;

  constructor(art: ArtReader) {
    this.#art = art;
  }

  decode(message: Uint8Array): Update {
    const from = new Reader(message);
    const frame = from.number();
    const input = from.number();
    const memory: Update["memory"] = [];
    let previousEnd = 0;
    for (let region = from.number(); region; region = from.number()) {
      const bounds = REGIONS[region - 1];
      if (!bounds) throw new Error("Invalid display region");
      const [start, size] = bounds;
      const address = start + from.number() * 4;
      const bytes = from.number() * 4;
      // The encoder visits changed runs once, in ascending address order.
      if (!bytes || address < previousEnd || address + bytes > start + size)
        throw new Error("Invalid display span");
      previousEnd = address + bytes;
      memory.push({
        address,
        data: isArt(start) ? this.#art.read(from, bytes, address) : Uint8Array.from(from.data(bytes)),
      });
    }
    if (from.number()) {
      for (let address = from.number(); address; address = from.number())
        this.#lists.set(address, this.#art.mesh(from, from.number() * 4));
      const changes = from.data(from.number() * 4);
      this.#drawing = apply(this.#drawing, fromPlanes(changes));
      this.#lists.use(new Set([...drawn(this.#drawing)].map(([address]) => address)));
    }
    this.#ghosts = Array.from({ length: from.number() }, (_, i) => this.#model(from, this.#ghosts[i]));
    const extras: Extras = from.isDone ? {} : JSON.parse(from.text());
    if (extras.guestModels) this.#guests = this.readGuests(extras.guestModels, this.#guests);
    if (extras.scene) this.#scene = extras.scene;
    if (extras.movie !== undefined) this.#movie = extras.movie && this.#art.movies.resolve(extras.movie);
    return {
      frame,
      input,
      memory,
      drawing: this.#drawing,
      lists: this.#lists.all(),
      ghosts: this.#ghosts,
      guests: this.#guests,
      scene: this.#scene,
      movie: this.#movie,
      sound: extras.sound ?? [],
    };
  }

  /** A packed picture has all guests. Live changes can retain individual slots. */
  readGuests(packets: readonly (string | null)[], previous: readonly Ghost[] = []) {
    if (!Array.isArray(packets) || packets.length > 30) throw new Error("Invalid inn guest list");
    return packets.map((packet, i) => {
      const old = previous[i];
      if (packet === null && old) return old;
      if (typeof packet !== "string") throw new Error("Missing inn guest model");
      const reader = new Reader(Uint8Array.from(atob(packet), (c) => c.charCodeAt(0)));
      const model = this.#model(reader);
      if (!reader.isDone) throw new Error("Invalid inn guest model");
      return model;
    });
  }

  #model(from: Reader, old?: Ghost): Ghost {
    const size = from.number();
    const previous = old?.drawing ?? new Uint32Array();
    const drawing = size ? apply(previous, fromPlanes(from.data(size * 4))) : previous;
    const lists = this.#assets(from, old?.lists, true);
    const textures = this.#assets(from, old?.textures, false);
    if (old && !size && lists === old.lists && textures === old.textures) return old;
    for (const [id, bytes] of drawn(drawing))
      if (!bytes || lists.get(id)?.length !== bytes) throw new Error("Missing model mesh");
    return { drawing, lists, textures };
  }

  // Older pictures may still be waiting to be drawn. Never edit their maps.
  #assets(from: Reader, old: Map<number, Uint8Array> | undefined, mesh: boolean) {
    let key = from.number();
    if (!key && old) return old;
    const assets = new Map(old);
    for (; key; key = from.number()) {
      const words = from.number();
      if (!mesh) {
        const offset = key - 1;
        const end = offset < PALETTES ? PALETTES : PALETTES + 6 * 0x4000;
        if (offset >= end || offset + words * 4 > end) throw new Error("Invalid Ghost texture span");
      }
      if (words)
        assets.set(key - 1, mesh ? this.#art.mesh(from, words * 4) : this.#art.read(from, words * 4));
      else assets.delete(key - 1);
    }
    return assets;
  }
}

function asWords(bytes: Uint8Array) {
  if (!bytes.length || bytes.length % 4) throw new Error("Invalid Ghost asset");
  return bytes.byteOffset % 4
    ? new Uint32Array(bytes.slice().buffer)
    : new Uint32Array(bytes.buffer, bytes.byteOffset, bytes.length / 4);
}

/** The first piece from `at` on that is different, or the end. */
function next(now: Uint32Array, sent: Uint32Array, at: number): number {
  let i = at;
  // Skip large unchanged spans of video memory with a native byte comparison.
  // Stop on the first changed block and locate the first changed word as usual.
  const block = 4096;
  if (typeof Buffer !== "undefined" && now.length - i >= block && now[i] === sent[i]) {
    while (i + block <= now.length) {
      const current = new Uint8Array(now.buffer, now.byteOffset + 4 * i, 4 * block);
      const previous = new Uint8Array(sent.buffer, sent.byteOffset + 4 * i, 4 * block);
      if (Buffer.compare(current, previous)) break;
      i += block;
    }
  }
  while (i < now.length && now[i] === sent[i]) i++;
  return i < now.length ? Math.max(at, i - (i % PIECE)) : now.length;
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
  let out = new Uint32Array(old.length + changes.length);
  let length = 0;
  let at = 0;
  for (let i = 0; i < changes.length; ) {
    const head = changes[i] ?? 0;
    if (head >= SKIP) {
      const start = at;
      for (let left = head & 0xffff; left > 0; left--) at += lengthAt(old, at);
      if (head >= SAME) {
        out = fit(out, length, at - start);
        out.set(old.subarray(start, at), length);
        length += at - start;
      }
      i++;
      continue;
    }
    const size = lengthAt(changes, i);
    const isAlike = at < old.length && old[at] === head;
    out = fit(out, length, size);
    out[length++] = head;
    for (let k = 1; k < size; k++) out[length++] = (changes[i + k] ?? 0) + (isAlike ? (old[at + k] ?? 0) : 0);
    if (isAlike) at += size;
    i += size;
  }
  return out.slice(0, length);
}

function fit(list: Uint32Array<ArrayBuffer>, length: number, more: number): Uint32Array<ArrayBuffer> {
  if (length + more <= list.length) return list;
  const bigger = new Uint32Array(Math.max(list.length * 2, length + more));
  bigger.set(list);
  return bigger;
}

/** All words' lowest bytes first, then the next: the connection packs that better. */
function inPlanes(words: Uint32Array): Uint8Array {
  const out = new Uint8Array(words.length * 4);
  for (let i = 0; i < words.length; i++) {
    const word = words[i] ?? 0;
    for (let plane = 0; plane < 4; plane++) out[plane * words.length + i] = word >>> (plane * 8);
  }
  return out;
}

function fromPlanes(bytes: Uint8Array): Uint32Array {
  const out = new Uint32Array(bytes.length / 4);
  for (let i = 0; i < out.length; i++)
    for (let plane = 0; plane < 4; plane++)
      out[i] = ((out[i] ?? 0) | ((bytes[plane * out.length + i] ?? 0) << (plane * 8))) >>> 0;
  return out;
}

/**
 * What the server tells the client about sound: the commands the game gives
 * the DS's sound processor, with files of the ROM where the game has memory
 * addresses. The client runs the sequences and the 16 channels itself, so a
 * whole song is one message. The server runs the same driver without its
 * sound, to know when something has ended and what a late client has to hear.
 */
import type { DriverState } from "./driver.ts";

/** The game's three sound archives, data/sound/<name>.sdat. */
export type ArchiveName = "bgm" | "se_btl" | "se_norm";

/** Lists of players, channels and tracks are bit masks. Values are as the DS has them: volumes to 127, fades in tenths of a decibel, pitches in 1/64 semitones. */
export type SoundMessage =
  /** A player starts a sequence. `sequence` and `bank` are file numbers in the archive; `offset` picks one of a file of many. */
  | { type: "start"; player: number; archive: ArchiveName; sequence: number; offset: number; bank: number }
  /** Loads a sequence and holds it at its start, until "startPrepared". */
  | { type: "prepare"; player: number; archive: ArchiveName; sequence: number; offset: number; bank: number }
  | { type: "startPrepared"; player: number }
  | { type: "stop"; player: number }
  | { type: "pause"; player: number; paused: boolean }
  /** A player's loudness (the game sends one per frame while it fades) and how hard its notes are to push aside. */
  | { type: "player"; player: number; parameter: "fade" | "priority"; value: number }
  | { type: "trackPitch"; player: number; tracks: number; pitch: number }
  /** The only channels these tracks may use. */
  | { type: "trackChannels"; player: number; tracks: number; channels: number }
  /** Takes channels away from the sequences (for a stream), and gives them back. */
  | { type: "lock"; channels: number }
  | { type: "unlock"; channels: number }
  /** A channel starts one side of a recording: `stream` is its file number, `at` the first sample to play. */
  | {
      type: "stream";
      channel: number;
      archive: ArchiveName;
      stream: number;
      side: 0 | 1;
      at: number;
      timer: number;
      volume: number;
      shift: number;
      pan: number;
    }
  | { type: "stopChannels"; channels: number }
  | { type: "channelVolume"; channels: number; volume: number; shift: number }
  | { type: "channelPan"; channels: number; pan: number }
  | { type: "masterVolume"; volume: number }
  /** A file leaves the game's memory: what still plays from it stops. */
  | { type: "unload"; archive: ArchiveName; file: number }
  /** Everything that sounds right now: for a client that joins late. */
  | { type: "state"; state: DriverState };

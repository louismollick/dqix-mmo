import type { Rom } from "@dqix/rom/rom";
import { cursor } from "@dqix/sound/cues";
import type { SoundMessage } from "@dqix/sound/messages";
import { type Impact, type Score, ScorePlayer } from "@dqix/sound/score";
import type { MenuRequest } from "@dqix/wire/menu";
import { FRAME_MS, type MenuAnswer } from "@dqix/wire/messages";
import type { SceneStage } from "@dqix/wire/stage";
import type { GameFont } from "../render/fonts.ts";
import { DialoguePlayer } from "./dialogue.ts";
import { BrowserMenu } from "./field-menu.ts";

// The worker and headless playback use the same local input and frame clock.
// Until a room supplies a score the original server owns the sound players.
export class GameSound {
  readonly #score;
  constructor(
    private rom: Rom,
    private play: (messages: SoundMessage[]) => void,
  ) {
    this.#score = new ScorePlayer(rom);
  }
  leaveCreation(score?: Score) {
    if (score) this.play([{ type: "stop", player: 0 }]);
  }
  frame(now: number, score?: Score, stage?: SceneStage) {
    const tick = Math.floor(now / FRAME_MS);
    const messages = score ? this.#score.read(score, tick, stage) : this.#score.advance(tick);
    if (messages.length) this.play(messages);
  }
  impact(effect: Impact) {
    if (this.#score.active) this.play(this.#score.impact(effect));
  }
  cursor(offset: number, battle = false) {
    this.play(this.#score.active ? this.#score.effect(offset, battle, true) : cursor(offset, battle));
  }
  menu(font: GameFont, speech: GameFont, send: (m: MenuRequest) => void) {
    return new BrowserMenu(
      this.rom,
      font,
      (request) => {
        if (request.action.kind === "openMenu" && this.#score.active) this.play(this.#score.effect(1));
        send(request);
      },
      (offset) => this.cursor(offset),
      speech,
    );
  }
  dialogue(
    speech: GameFont,
    answers: MenuAnswer[],
    save: (actions: MenuAnswer[]) => void,
    send: (action: MenuAnswer) => void,
  ) {
    return new DialoguePlayer(
      this.rom.file("data/pack_lv5/fi_me.bin"),
      speech,
      answers,
      save,
      send,
      (messages) => this.play(this.#score.active ? this.#score.effect(1) : messages),
      (typing) => {
        if (this.#score.active) this.play(this.#score.voice(typing));
      },
      (id) => {
        if (this.#score.active) this.play(this.#score.effect(id));
      },
    );
  }
}

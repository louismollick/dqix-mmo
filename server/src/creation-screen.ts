import { type CreationScreen, choices } from "@dqix/wire/messages";
import { Encoder } from "@dqix/wire/stream";
import { select } from "@dqix/wire/textures";
import type { Console, Program } from "./console.ts";
import { Creation, fields } from "./creation.ts";
import { shownBy } from "./picture.ts";

type Sheet = Omit<CreationScreen, "revision" | "type">;
const cache = new WeakMap<Program, Map<number, Promise<Sheet>>>();

// Use the original layout, translated labels, cursor art and model resources.
// A page starts with a full picture followed by deltas for its other choices.
// As in play, the pictures contain references into the player's own ROM.
export function creationScreen(source: Console) {
  const program = source.models.program;
  const language = source.view.getUint32(source.game.gInput.value + 28, true);
  const languages = cache.get(program) ?? new Map<number, Promise<Sheet>>();
  cache.set(program, languages);
  let sheet = languages.get(language);
  if (!sheet) {
    sheet = sample(source.copy());
    languages.set(language, sheet);
    sheet.catch(() => languages.delete(language));
  }
  return sheet;
}

async function sample(c: Console): Promise<Sheet> {
  const menu = new Creation(c);
  const pause = () => new Promise<void>((resolve) => setImmediate(resolve));
  menu.press(0, 70);
  const music: Sheet["music"] = [{ type: "state", state: structuredClone(c.sound.state.driver) }];
  const start = c.state();
  const sound = (buttons: number) => {
    const messages: Sheet["cursor"] = [];
    for (let i = 0; i < 5; i++) {
      c.frame({ buttons: i < 2 ? buttons : 0 });
      messages.push(...c.sound.messages);
    }
    return messages;
  };
  const cursor = sound(128);
  menu.press(0, 18);
  const confirm = sound(1);
  const pages: Sheet["pages"] = [];
  for (const gender of [0, 1]) {
    c.restore(start);
    if (gender) menu.pick(gender);
    const initial = menu.appearance;
    const steps: Sheet["pages"][number]["steps"] = [];
    const styles: Sheet["pages"][number]["hair"] = [];
    // The game double buffers the model. Sample interchangeable face and
    // hair parts from the same texture slots as this gender's body.
    const shown = () => menu.word(menu.menu + 0x7f8);
    const bank = shown();
    const page = () => {
      const encoder = new Encoder(c.models.program.art);
      const pictures: string[] = [];
      steps.push({ grid: menu.grid, pictures });
      return () => {
        const packet = encoder.encode(shownBy(c, pictures.length + 1), [], 0);
        pictures.push(Buffer.from(packet).toString("base64"));
      };
    };
    for (const field of fields) {
      const capture = page();
      if (field === "gender") capture();
      else
        for (let i = 0; i < choices[field]; i++) {
          await pause();
          menu.pick(i);
          if ((field === "hair" || field === "face" || field === "hairColour") && shown() !== bank) {
            menu.pick((i + 1) % choices[field]);
            menu.pick((i + 2) % choices[field]);
            menu.pick(i);
          }
          if (menu.appearance[field] !== i) throw Error("Unexpected creation choice");
          capture();
        }
      // A colour can change both hair texture and palette. Record only
      // those ROM references, without multiplying the number of pictures.
      if (field === "hair") {
        const saved = c.state();
        for (let hair = 0; hair < choices.hair; hair++) {
          await pause();
          menu.pick(hair);
          menu.press(1, 16);
          const row = [];
          for (let colour = 0; colour < choices.hairColour; colour++) {
            menu.pick(colour);
            const first = shown() > menu.word(menu.menu + 0x7fc);
            const at = first ? 538912 : 539968;
            const palette = select(c.textures.bindings(), at, at + 32)[0];
            const address = first ? 63488 : 103424;
            const image = select(c.textures.bindings(), address, address + 2048).at(-1);
            if (!palette || !image) throw Error("Missing hair texture");
            row.push({ palette, image });
          }
          styles.push(row);
          menu.press(2, 16);
        }
        c.restore(saved);
      }
      if (field !== "gender") menu.pick(initial[field]);
      if (field === "face" && shown() !== bank) {
        menu.pick(1);
        menu.pick(2);
        menu.pick(0);
      }
      menu.press(1, 68);
    }
    const keyboard = page();
    for (const x of [28, 28, 52, 76]) {
      if (steps.at(-1)?.pictures.length) menu.press(0, 10, { x, y: x === 28 ? 100 : 140 });
      keyboard();
    }
    menu.press(0, 10, { x: 28, y: 140 });
    menu.press(0, 8, { x: 38, y: 70 });
    menu.press(8, 20);
    const question = page();
    question();
    menu.press(128, 12);
    question();
    pages.push({ initial, steps, hair: styles });
  }
  const language = c.view.getUint32(c.game.gInput.value + 28, true);
  const namesMember = [2, 1, 3, 0, 4][language - 1] ?? 2;
  return {
    pages,
    namesMember,
    keys: menu.keys(),
    limit: menu.word(menu.keyboard + 12),
    cursor,
    confirm,
    music,
  };
}

import { type CreationScreen, choices } from "@dqix/wire/messages";
import { Encoder } from "@dqix/wire/stream";
import { select } from "@dqix/wire/textures";
import { Console, type Program } from "./console.ts";
import { Creation, fields, prepareCreation, slices } from "./creation.ts";
import { boot } from "./game.ts";
import { shownBy } from "./picture.ts";

type Sheet = Omit<CreationScreen, "revision" | "type">;
// Start one language at a time. An early visitor waits for their own
// promise without starting a second copy of the scene.
export function creationScreens(program: Program) {
  const sheets = new Map<number, Promise<Sheet>>();
  let stopped = false;
  prepareCreation(program);
  const c = new Console(program, { bootTime: 0 });
  const initial = c.state();
  let previous = Promise.resolve();
  for (const language of [1, 2, 3, 4, 5] as const) {
    const sheet = previous.then(async () => {
      const pause = slices(() => !stopped);
      await pause(true);
      if (language !== 1) c.restore(initial);
      c.view.setUint32(c.game.gInput.value + 28, language, true);
      await boot(c, pause);
      return creationScreen(c, pause);
    });
    sheets.set(language, sheet);
    previous = sheet.then(
      () => {},
      (e: unknown) => {
        if (!stopped) console.error("Could not prepare creation screen", language, e);
      },
    );
  }
  return {
    get(source: Console) {
      const language = source.view.getUint32(source.game.gInput.value + 28, true);
      const sheet = sheets.get(language);
      if (!sheet) throw Error("Unknown creation language");
      return sheet;
    },
    stop() {
      stopped = true;
    },
  };
}

// A page starts with a full picture followed by deltas for its other choices.
// As in play, the pictures contain references into the player's own ROM.
async function creationScreen(c: Console, pause: ReturnType<typeof slices>): Promise<Sheet> {
  const menu = new Creation(c, pause);
  await menu.press(0, 70);
  const music: Sheet["music"] = [{ type: "state", state: structuredClone(c.sound.state.driver) }];
  await pause(true);
  const start = c.state();
  const sound = async (buttons: number) => {
    const messages: Sheet["cursor"] = [];
    for (let i = 0; i < 5; i++) {
      await pause();
      c.frame({ buttons: i < 2 ? buttons : 0 });
      messages.push(...c.sound.messages);
    }
    return messages;
  };
  const cursor = await sound(128);
  await menu.press(0, 18);
  const confirm = await sound(1);
  const pages: Sheet["pages"] = [];
  for (const gender of [0, 1]) {
    await pause(true);
    c.restore(start);
    if (gender) await menu.pick(gender);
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
      return async () => {
        await pause();
        const packet = encoder.encode(shownBy(c, pictures.length + 1), [], 0);
        pictures.push(Buffer.from(packet).toString("base64"));
      };
    };
    for (const field of fields) {
      const capture = page();
      if (field === "gender") await capture();
      else
        for (let i = 0; i < choices[field]; i++) {
          await menu.pick(i);
          if ((field === "hair" || field === "face" || field === "hairColour") && shown() !== bank) {
            await menu.pick((i + 1) % choices[field]);
            await menu.pick((i + 2) % choices[field]);
            await menu.pick(i);
          }
          if (menu.appearance[field] !== i) throw Error("Unexpected creation choice");
          await capture();
        }
      // A colour can change both hair texture and palette. Record only
      // those ROM references, without multiplying the number of pictures.
      if (field === "hair") {
        await pause(true);
        const saved = c.state();
        for (let hair = 0; hair < choices.hair; hair++) {
          await menu.pick(hair);
          await menu.press(1, 16);
          const row = [];
          for (let colour = 0; colour < choices.hairColour; colour++) {
            await menu.pick(colour);
            const first = shown() > menu.word(menu.menu + 0x7fc);
            const at = first ? 538912 : 539968;
            const palette = select(c.textures.bindings(), at, at + 32)[0];
            const address = first ? 63488 : 103424;
            const image = select(c.textures.bindings(), address, address + 2048).at(-1);
            if (!palette || !image) throw Error("Missing hair texture");
            row.push({ palette, image });
          }
          styles.push(row);
          await menu.press(2, 16);
        }
        await pause(true);
        c.restore(saved);
      }
      if (field !== "gender") await menu.pick(initial[field]);
      if (field === "face" && shown() !== bank) {
        await menu.pick(1);
        await menu.pick(2);
        await menu.pick(0);
      }
      await menu.press(1, 68);
    }
    const keyboard = page();
    for (const x of [28, 28, 52, 76]) {
      if (steps.at(-1)?.pictures.length) await menu.press(0, 10, { x, y: x === 28 ? 100 : 140 });
      await keyboard();
    }
    await menu.press(0, 10, { x: 28, y: 140 });
    await menu.press(0, 8, { x: 38, y: 70 });
    await menu.press(8, 20);
    const question = page();
    await question();
    await menu.press(128, 12);
    await question();
    pages.push({ initial, steps, hair: styles });
  }
  const language = c.view.getUint32(c.game.gInput.value + 28, true);
  const namesMember = [2, 1, 3, 0, 4][language - 1] ?? 2;
  return {
    pages,
    namesMember,
    keys: menu.keys(),
    keyboards: menu.keyboards(),
    limit: menu.word(menu.keyboard + 12),
    cursor,
    confirm,
    music,
  };
}

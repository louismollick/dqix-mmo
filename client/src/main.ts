/** For trying the game out: pick the ROM and play. `?save=name` starts from one of the server's save files. */
import { play } from "./game/play.ts";

const [canvas, input, output] = [
  document.querySelector("canvas"),
  document.querySelector("input"),
  document.querySelector("output"),
];
if (!canvas || !input || !output) throw new Error("a broken page");

const KEYS: Record<string, number> = {
  KeyX: 1,
  KeyZ: 2,
  ShiftLeft: 4,
  Enter: 8,
  ArrowRight: 16,
  ArrowLeft: 32,
  ArrowUp: 64,
  ArrowDown: 128,
  KeyW: 256,
  KeyQ: 512,
  KeyS: 1024,
  KeyA: 2048,
};

input.onchange = () => {
  const rom = input.files?.[0];
  if (!rom) return;
  input.hidden = true;
  const address = `${location.origin.replace("http", "ws")}/game${location.search}`;
  const game = play(canvas, rom, address, (message) => {
    output.textContent = JSON.stringify(message);
  });
  let buttons = 0;
  const press = (event: KeyboardEvent) => {
    const button = KEYS[event.code];
    if (!button || event.repeat) return;
    event.preventDefault();
    game.listen();
    buttons = event.type === "keydown" ? buttons | button : buttons & ~button;
    game.input(buttons);
  };
  addEventListener("keydown", press);
  addEventListener("keyup", press);
};

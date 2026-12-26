import { BUTTONS } from "../src/console.ts";
import { boss, doubleUp } from "./boss-route.ts";

const { down, left, right, up } = BUTTONS;

// All three rematches keep progress at 141. Each victory must register
// a second defeat of the returning monster in the exported save.
boss("Goreham-Hogg in the Realm of the Mighty", {
  frame: 1222327,
  // The Hero starts at 1 HP. Include the recorded healing before the approach.
  walk: 2240,
  map: 4409,
  monster: 269,
  previousDefeats: 1,
  command: doubleUp,
  after: 4409,
  progress: 141,
});

boss("Hootingham-Gore in the Realm of the Mighty", {
  frame: 1232411,
  walk: 500,
  map: 4414,
  monster: 270,
  previousDefeats: 1,
  command: doubleUp,
  after: 4414,
  progress: 141,
});

boss("Goresby-Purrvis in the Realm of the Mighty", {
  frame: 1239508,
  delay: 4,
  walk: 0,
  approach({ hold }) {
    // Step clear of the return exit before heading south to the next floor.
    hold(24, left);
    hold(44, down);
    hold(25, right | down);
    hold(50, down);
    hold(144);
    hold(106, up);
  },
  map: 4422,
  monster: 271,
  previousDefeats: 1,
  command: doubleUp,
  after: 4422,
  progress: 141,
});

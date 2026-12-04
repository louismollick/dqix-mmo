import { expect, test } from "vitest";
import { bootEnv, consoleEnv, visitConsoleBoot } from "./boot";

const START = {
  rtc: 1_800_000_000,
  utcOffset: 3600,
  wideSide: 43,
  dqvcWeek: 854,
  delay: 4,
  players: [{ language: 1 as const }, { language: 2 as const }],
};

test("every console of a Visit boots with the room's clock, side, week and delay, in its own player's language", () => {
  expect(bootEnv(visitConsoleBoot(START, 0))).toEqual({
    DQIX_RTC: "1800000000",
    DQIX_UTC_OFFSET: "3600",
    DQIX_WIDE_CULL: "43",
    DQIX_DQVC_WEEK: "854",
    DQIX_LANGUAGE: "1",
    DQIX_DELAY: "4",
  });
  expect(bootEnv(visitConsoleBoot(START, 1))).toEqual({
    ...bootEnv(visitConsoleBoot(START, 0)),
    DQIX_LANGUAGE: "2",
  });
});

test("a host's own settings can't change a boot setting", () => {
  const env = consoleEnv(visitConsoleBoot(START, 1), {
    DQIX_RTC: "1",
    DQIX_LANGUAGE: "1",
    DQIX_INPUT: "600:A",
  });
  expect(env.DQIX_RTC).toBe("1800000000");
  expect(env.DQIX_LANGUAGE).toBe("2");
  expect(env.DQIX_INPUT).toBe("600:A");
});

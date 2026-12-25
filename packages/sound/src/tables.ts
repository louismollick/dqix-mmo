/** The number tables of the DS's sound driver, worked out from what they mean. */

/** Loudness of a volume of 0 to 127 in tenths of a decibel, where volumes are squared (notes, tracks). */
export const SQUARE_DECIBELS = Int16Array.from({ length: 128 }, (_, volume) =>
  volume === 0 ? -32768 : Math.max(-722, Math.round(400 * Math.log10(volume / 127))),
);

/** The same where they aren't squared: the game's own volume settings. */
export const DECIBELS = Int16Array.from({ length: 128 }, (_, volume) =>
  volume === 0 ? -32768 : Math.round(200 * Math.log10(volume / 127)),
);

/** Quieter than this is silence, in tenths of a decibel. */
export const SILENCE = -723;

/** A channel divides its volume of 0 to 127 by 1 << shift: quieter sounds keep their precision. */
export function shiftOf(decibels: number): number {
  return decibels < -240 ? 4 : decibels < -120 ? 2 : decibels < -60 ? 1 : 0;
}

/** Channel volumes from SILENCE to 0. */
export const CHANNEL_VOLUME = Uint8Array.from({ length: 724 }, (_, i) => {
  const decibels = i + SILENCE;
  if (decibels === SILENCE) return 0;
  const volume = Math.round(128 * (1 << shiftOf(decibels)) * 10 ** (decibels / 200));
  return Math.min(Math.max(volume, 1), decibels === 0 || decibels < -240 ? 127 : 126);
});

/** 2 ** (i / 768) as a fraction of 65536, less one: an octave in 1/64 semitones. */
const PITCH = Uint16Array.from({ length: 768 }, (_, i) => Math.round((2 ** (i / 768) - 1) * 65536));

/** How many of the channel clock's ticks a sample lasts, when a sound with this timer is played `pitch` higher. */
export function timerAt(timer: number, pitch: number): number {
  const octave = Math.floor(-pitch / 768);
  const result = Math.floor((PITCH[-pitch - octave * 768]! + 65536) * timer * 2 ** (octave - 16));
  return Math.min(Math.max(result, 0x10), 0xffff);
}

const QUARTER_SINE = Int8Array.from({ length: 33 }, (_, i) => Math.round(127 * Math.sin((i * Math.PI) / 64)));

/** A sine of 128 steps, from -127 to 127. */
export function sine(step: number): number {
  if (step < 32) return QUARTER_SINE[step]!;
  if (step < 64) return QUARTER_SINE[64 - step]!;
  if (step < 96) return -QUARTER_SINE[step - 64]!;
  return -QUARTER_SINE[128 - step]!;
}

const FAST_ATTACKS = [0, 1, 5, 14, 26, 38, 51, 63, 73, 84, 92, 100, 109, 116, 123, 127, 132, 137, 143];

/** What is left of the silence after a step of an attack, in 1/256. */
export function attackRate(attack: number): number {
  return attack < 109 ? 255 - attack : FAST_ATTACKS[127 - attack]!;
}

/** How much a step of a decay or a release takes away, in 1/128 of a tenth of a decibel. */
export function decayRate(decay: number): number {
  if (decay === 127) return 0xffff;
  if (decay === 126) return 0x3c00;
  return decay < 50 ? decay * 2 + 1 : Math.floor(0x1e00 / (126 - decay));
}

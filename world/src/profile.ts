import { greetingKeys } from "@dqix/rom/greeting";
import { type Rom, view } from "@dqix/rom/rom";
import { string } from "@dqix/rom/strings";
import { type Profile, type ProfileOffer, validEdit } from "@dqix/wire/profile";
import { chooseTitle, earned, readAccolades } from "./collection.ts";
import type { Hero } from "./hero.ts";

export function profile(h: Hero): ProfileOffer | undefined {
  const i = h.order.indexOf(0);
  if (i < 0) return;
  const m = h.party(i),
    d = view(h.profile);
  const a = d.getUint32(0, true),
    b = d.getUint32(4, true);
  const greeting: number[] = [];
  for (const id of h.profile.subarray(8, 65)) {
    if (!id) break;
    greeting.push(id);
  }
  const flags = earned(h),
    titles: number[] = [];
  for (let id = 1; id < flags.bytes.length * 8; id++) if (flags.has(id)) titles.push(id);
  const vocation = 700 + 50 * m.sex + (h.story.chapter === 1 ? 13 : m.vocation);
  const birthday = { year: a & 4095, month: (a >>> 12) & 15, day: (a >>> 16) & 31, shown: !!(a >>> 31) };
  return {
    female: !!m.sex,
    vocation,
    titles,
    current: {
      location: (b >>> 9) & 1023,
      style: (a >>> 21) & 15,
      title: h.title || vocation,
      greeting,
      birthday: validEdit({ birthday }) ? birthday : { year: 2000, month: 1, day: 1, shown: false },
    },
  };
}

// The word list contains literal and pattern matches, anchored separately
// at the start or end of each word. Consecutive words can form one rule.
function greetingCheck(rom: Rom) {
  const keys = greetingKeys(rom);
  const bytes = rom.file("data/bin/tv.nat"),
    v = view(bytes),
    n = v.getUint16(0, true) & 4095;
  const rules = Array.from({ length: n }, (_, i) => {
    const row = 4 + i * 32;
    return Array.from({ length: v.getUint8(row + 30) }, (_, j) => {
      const mode = v.getUint8(row + 25 + j),
        pattern = string(bytes, 4 + n * 32 + v.getUint32(row + 4 * j, true));
      const body =
        mode >= 4 ? pattern.replaceAll("$", "\\$") : pattern.replace(/[.*+?^${}()|[\]\\]/g, "\\$&");
      const anchor = mode & 3;
      return new RegExp(
        (anchor === 0 || anchor === 3 ? "^" : "") + body + (anchor === 0 || anchor === 2 ? "$" : ""),
        "i",
      );
    });
  });
  return (ids: number[]) => {
    if (!ids.every((id) => keys.has(id))) return false;
    const lines = [];
    for (let i = 0; i < ids.length; i += 19)
      lines.push(
        ids
          .slice(i, i + 19)
          .map((id) => keys.get(id)?.replace(/^<.([a-z])>$/i, "$1"))
          .join(""),
      );
    const phrases = lines
      .join(" ")
      .split(/[^a-z0-9 $@&/'-]+/i)
      .map((s) => s.trim().split(/ +/));
    return !rules.some((rule) =>
      phrases.some((words) => words.some((_, i) => rule.every((re, j) => re.test(words[i + j] ?? "")))),
    );
  };
}
export function profileEditor(rom: Rom) {
  const titles = readAccolades(rom);
  let accepts: ReturnType<typeof greetingCheck> | undefined;
  return (h: Hero, changes: Partial<Profile>, tick: number) => {
    const offer = profile(h);
    if (!offer || !validEdit(changes) || !Object.keys(changes).length) return false;
    const { location, birthday, title, style, greeting } = changes;
    const d = view(h.profile);
    let a = d.getUint32(0, true),
      b = d.getUint32(4, true);
    if (location !== undefined) {
      if (
        !(
          location <= 17 ||
          (location >= 200 && location <= 207) ||
          location === 300 ||
          (location >= 310 && location <= 501)
        )
      )
        return false;
      b = (b & ~(1023 << 9)) | (location << 9);
    }
    if (birthday) {
      const today = new Date(tick),
        { year, month, day, shown } = birthday;
      const age =
        today.getUTCFullYear() -
        year -
        Number(month * 100 + day > (today.getUTCMonth() + 1) * 100 + today.getUTCDate());
      if (!(age >= 0 && age <= 130)) return false;
      a = (a & ~0x801fffff) | year | (month << 12) | (day << 16) | (1 << 28) | (+shown << 31);
      b = (b & ~511) | age;
    }
    if (style !== undefined) a = (a & ~(15 << 21)) | (style << 21) | (1 << 27);
    if (greeting) {
      accepts ??= greetingCheck(rom);
      if (!accepts(greeting)) return false;
    }
    if (title !== undefined) {
      const first = offer.female ? 900 : 800;
      if (
        title !== offer.vocation &&
        !(title >= first && title < first + 59) &&
        chooseTitle(h, titles, title).kind === "refused"
      )
        return false;
      a = (a & ~(1 << 30)) | (1 << 29) | (Number(title === offer.vocation) << 30);
      b = (b & ~(2047 << 19)) | (title << 19);
    }
    d.setUint32(0, a | (1 << 26), true);
    d.setUint32(4, b, true);
    if (greeting) {
      h.profile.fill(0, 8);
      h.profile.set(greeting, 8);
    }
    return true;
  };
}

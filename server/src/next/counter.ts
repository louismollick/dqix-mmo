import { view } from "@dqix/rom/rom";
import { labels, string, strings } from "@dqix/rom/strings";
import { namedArchive } from "@dqix/rom/unfold";
import type { FieldAction } from "@dqix/wire/room";
import type { Pot } from "@dqix/world/alchemy";
import { Hero, readName } from "@dqix/world/hero";
import { records, required } from "@dqix/world/records";
import type { Seat } from "@dqix/world/room";
import { bookRoom, churchOffer, divination, readInn, teller } from "@dqix/world/services";
import type { Scene } from "@dqix/world/story";
import { localized } from "@dqix/world/tables";
import { abbeyAction, abbeyOffer, revocationUnlocked, vocations } from "@dqix/world/vocations";
import { alchemyCounter } from "./alchemy-counter.ts";
import type { World } from "./load.ts";
import { partyCounter } from "./party-counter.ts";

// Selection and confirmation only live on the attachment. No change to a
// Hero takes place until the room accepts the final action.
export type Receipt = FieldAction | { kind: "mixed"; mix: NonNullable<Pot["pending"]> };
export type Next = FieldAction | { kind: "creator"; job: number } | (() => Window);
export type Window = {
  text: string;
  options?: { id: string; label: string; next: Next }[];
  cancel?: Next;
  advance?: Next;
};
const leave: FieldAction = { kind: "close" };
const row = (id: string, label: string, next: Next) => ({ id, label, next });

// The inn appends its generic greeting after the NPC's question. The menu
// opens at the first <ADD>, before the generic line can be shown.
function innQuestion(
  { places }: World,
  h: Hero,
  { npc, key, offset }: NonNullable<Extract<Scene, { type: "service" }>["counter"]>,
  language: number,
) {
  const name = required(places.list.maps.get(h.map)).toUpperCase();
  const file = namedArchive(places.rom.file(places.dialogue(name, h.story.chapter)));
  const stem = String(npc).padStart(3, "0");
  const code = required(["en", "fr", "de", "it", "es"][language - 1]);
  const bytes = required(file(`${stem}_${code}.bin`));
  if (language !== 1) {
    // The scene saves an English byte offset. Translations share record
    // order, but their string pools have different offsets.
    const source = view(required(file(`${stem}_en.bin`)));
    // Different talk groups can share an English string but translate it differently.
    const { row } = required(
      Array.from(records(source)).find(
        ({ args }) =>
          source.getUint32(4, true) + required(args.at(-1)) === offset &&
          Math.trunc(required(args.at(-2)) / 80) === Math.trunc(key / 80),
      ),
    );
    const target = view(bytes);
    const translated = required(Array.from(records(target))[row - 1]);
    offset = target.getUint32(4, true) + required(translated.args.at(-1));
  }
  return required(string(bytes, offset).split("<INN=")[0]);
}

export function counter(
  world: World,
  h: Hero,
  scene: Extract<Scene, { type: "service" }>,
  wait: Seat["serviceWait"],
  language: number,
  label: (id: number) => string,
  receipt: Receipt | undefined,
): Window {
  if (scene.name === "alchemy")
    return alchemyCounter(world, h, language, wait && "mix" in wait ? wait.mix : undefined, receipt);
  if (scene.name === "party") return partyCounter(world.places.rom, language, h);
  const members = Array.from(h.order).flatMap((id, i) => {
    const m = h.party(i);
    return m.npcKind ? [] : [{ id, name: readName(m.nameGlyphs) ?? "", job: m.vocation, sex: m.sex }];
  });
  const table = (stem: string) => strings(localized(world.places.rom, `data/${stem}`, language, "nat"));
  function personalize(line: string, member: number, value: number) {
    const target = required(members.find((m) => m.id === member));
    return line
      .replace(
        /<IF_TARGET_M>(.*?)<IF_TARGET_F>(.*?)<IF_TARGET_N>.*?<ENDIF_TARGET_MFN>/gs,
        target.sex ? "$2" : "$1",
      )
      .replace(
        /<IF_SING(_FR)? val_1>(.*?)<ELSE_NOT_SING(?:_FR)?>(.*?)<ENDIF_SING(?:_FR)?>/gs,
        (_, fr, singular, plural) => (value === 1 || (fr && !value) ? singular : plural),
      )
      .replaceAll("<TARGET>", () => target.name)
      .replaceAll("<val_1>", String(value));
  }
  function confirm(text: string, action: Next, back: Next): Window {
    return { text, options: [row("yes", label(27), action), row("no", label(28), back)], cancel: back };
  }
  function select(text: string, back: Next, choose: (m: (typeof members)[number]) => Window): Window {
    if (members.length === 1) return choose(required(members[0]));
    return {
      text,
      options: members.map((m) => row(`member-${m.id}`, m.name, () => choose(m))),
      cancel: back,
    };
  }
  const argument = scene.args[0] ?? 0;
  if (scene.name === "church") {
    const stem = `scenario/str_ch${Math.max(0, argument - 1)}`;
    const text = table(world.places.rom.paths.has(`data/${stem}.gp2`) ? stem : "scenario/str_ch0");
    if (wait && "treatment" in wait) {
      const { kind, member } = wait.treatment;
      return { text: personalize(text(required(churchOffer(h, kind, null).messages[0]) + 1), member, 0) };
    }
    if (receipt?.kind === "save") return { text: `${text(1011)}<PAGE>${text(1090)}`, advance: leave };
    const exit = () => ({ text: text(1090), advance: leave });
    const again = () => home(1070);
    const prayer = (treatment: Extract<FieldAction, { kind: "prayer" }>["treatment"]) => () => {
      const first = required(churchOffer(h, treatment, null).messages[0]);
      return select(
        text(first),
        () => ({ text: text(1060), advance: again }),
        ({ id }) => {
          const { messages, request } = churchOffer(h, treatment, id);
          const prompt = personalize(text(required(messages[1])), id, request?.fee ?? 0);
          if (!request) return { text: prompt, advance: again };
          return confirm(
            prompt,
            request.fee > h.gold
              ? () => ({ text: text(1063), advance: again })
              : { kind: "prayer", member: id, treatment },
            () => ({ text: text(1062), advance: again }),
          );
        },
      );
    };
    function fortune(): Window {
      const { events, messages } = divination(h, world.battle.hero);
      const lines = events.map(({ member, job, remaining }, i) =>
        personalize(text(required(messages[i + 1])), member, remaining ?? 0).replaceAll("<str_2>", () =>
          text(30 + job),
        ),
      );
      return { text: [text(1020), ...lines].join("<PAGE>"), advance: again };
    }
    function home(key = 1000): Window {
      return {
        text: text(key),
        options: [
          row("save", text(0), () =>
            confirm(text(1010), { kind: "save" }, () => ({ text: text(1012), advance: exit })),
          ),
          row("divination", text(1), fortune),
          row("resurrect", text(2), prayer("resurrect")),
          row("purify", text(3), prayer("purify")),
          row("uncurse", text(4), prayer("uncurse")),
          row("leave", text(5), exit),
        ],
        cancel: exit,
      };
    }
    return receipt?.kind === "prayer" ? again() : home();
  }
  if (scene.name === "inn" || scene.name === "reception") {
    const { variant, pricePerGuest } = readInn(
      world.places.rom,
      scene.name === "reception" ? "reception" : argument,
      language,
    );
    const name = `scenario/str_in${variant}`;
    const text = table(world.places.rom.paths.has(`data/${name}.gp2`) ? name : "scenario/str_in0");
    if (wait && "until" in wait) return { text: text(1010) };
    if (receipt?.kind === "stay") return { text: text(1011), advance: leave };
    const { greeting } = bookRoom(h, world.places.cycle, pricePerGuest, "leave");
    const question =
      scene.name === "inn" && scene.counter
        ? innQuestion(world, h, scene.counter, language)
        : text(greeting.key);
    // Some standalone daytime prompts have just one number, always the cost.
    const priceOnly = !scene.counter && greeting.key === 1000 && !question.includes("<val_2>");
    const exit = () => ({ text: text(1090), advance: leave });
    const stay = (until: "day" | "night"): Next => {
      const offer = bookRoom(h, world.places.cycle, pricePerGuest, until);
      if (offer.kind === "sleep") return { kind: "stay", until };
      return () => ({ text: text(offer.key ?? 1090), advance: leave });
    };
    const options = [row("day", text(0), stay("day"))];
    if (greeting.key === 1000) options.push(row("night", text(1), stay("night")));
    options.push(row("leave", text(2), exit));
    return {
      text: question
        .replace(
          /<IF_SING val_1>(.*?)<ELSE_NOT_SING>(.*?)<ENDIF_SING>/gs,
          greeting.guests === 1 ? "$1" : "$2",
        )
        .replaceAll("<val_1>", String(priceOnly ? greeting.price : greeting.guests))
        .replaceAll("<val_2>", String(greeting.price)),
      options,
      cancel: exit,
    };
  }
  if (scene.name === "bank") {
    const text = table("bin/menu/str_bank");
    function lines(events: ReturnType<typeof teller>) {
      return events
        .flatMap((e) =>
          e.kind === "message"
            ? [text(e.key).replaceAll("<val_1>", e.value === "hero" ? "<HERO>" : String(e.value ?? 0))]
            : [],
        )
        .join(" ");
    }
    if (receipt?.kind === "deposit" || receipt?.kind === "withdraw")
      return { text: lines(teller(h, { kind: "receipt", transfer: receipt })), advance: leave };
    const exit = () => ({ text: lines(teller(h, { kind: "leave" })), advance: leave });
    const cancel = () => ({ text: lines(teller(h, { kind: "cancel" })), advance: leave });
    function transfer(kind: "deposit" | "withdraw") {
      const offer = teller(h, { kind: "choose", transfer: kind }),
        limit = offer.find((e) => e.kind === "amount");
      if (!limit) return { text: lines(offer), advance: leave };
      const max = limit.maximum;
      function amount(value: number): Window {
        // The original picker allows larger deposits than the bank can hold.
        // Show its refusal page and leave the actual funds for the room to update.
        const action = { kind, amount: value };
        const preview = teller({ gold: h.gold, bank: h.bank }, action);
        const confirm = preview.some((e) => e.kind === "refused")
          ? () => ({ text: lines(preview), advance: leave })
          : action;
        const options = [row("confirm", label(27), confirm)];
        if (value < max)
          options.push(
            row("increase", "+1000", () => amount(value + 1000)),
            row("maximum", String(max), () => amount(max)),
          );
        if (value > 1000) options.push(row("decrease", "-1000", () => amount(value - 1000)));
        options.push(row("back", label(28), cancel));
        return { text: `${text(kind === "deposit" ? 0 : 1)}  ${value} G`, options, cancel };
      }
      return { text: lines(offer), advance: () => amount(1000) };
    }
    function home(): Window {
      return {
        text: lines(teller(h, { kind: "greet" })),
        options: [
          row("deposit", text(0), () => transfer("deposit")),
          row("withdraw", text(1), () => transfer("withdraw")),
          row("leave", text(2), exit),
        ],
        cancel: exit,
      };
    }
    return home();
  }
  if (scene.name === "abbey") {
    const text = table("bin/menu/str_dam");
    const jobs = vocations(h, world.abbey);
    const options = labels(localized(world.places.rom, "data/bin/menu/bm_dama", language));
    const [opening, farewell] = abbeyOffer(h, world.abbey, null).messages;
    function speech(key: number, id: number, job: number) {
      const vocation = text(35 + job);
      return personalize(text(key), id, 0)
        .replace(
          /<IF_VOWEL_(?:FR_)?VOCATION>(.*?)<ELSE_CONSONANT_(?:FR_)?VOCATION>(.*?)<ENDIF_VOWEL_(?:FR_)?VOCATION>/gs,
          /^(?:<.?)?[aeiou]/i.test(vocation) ? "$1" : "$2",
        )
        .replace(/<str_[23]>/g, () => vocation);
    }
    function previous(a: Extract<FieldAction, { kind: "change" | "revocate" }>, pending: boolean): Window {
      const job = a.kind === "change" ? a.job : h.party(h.order.indexOf(a.member)).vocation;
      if (pending) return { text: speech(a.kind === "change" ? 12 : 21, a.member, job) };
      return {
        text: (a.kind === "change" ? [13] : [22, 25]).map((k) => speech(k, a.member, job)).join("<PAGE>"),
        advance: home,
      };
    }
    if (wait && "request" in wait) return previous(wait.request, true);
    if (receipt?.kind === "change" || receipt?.kind === "revocate") return previous(receipt, false);
    function choose(kind: "change" | "revocate") {
      return select(text(kind === "change" ? 6 : 15), home, ({ id, name, job }) => {
        const index = h.order.indexOf(id);
        const m = h.party(index);
        function offer(next: number): Window {
          const a =
            kind === "change" ? ({ kind, member: id, job: next } as const) : ({ kind, member: id } as const);
          const { messages, selection, retry } = abbeyOffer(h, world.abbey, a);
          if (!selection)
            return {
              text: speech(retry ? 48 : required(messages.at(-1)), id, next),
              advance: retry ? () => list(0) : home,
            };
          // Use the ordinary room calculation on a private copy. Equipment
          // and stats stay untouched until the ceremony in the live room.
          const draft = Hero.read(h.seal());
          abbeyAction(
            draft,
            world.battle.hero,
            world.abbey,
            a.kind === "change" ? { ...a, portable: false } : a,
          );
          const after = draft.party(index),
            stats = table("bin/menu/str_tm");
          const level = table("bin/menu/str_eq")(600);
          const preview = [
            `${name}  ${options(next - 1)}  ${level} ${after.levels[next]}`,
            `${stats(4350)} ${m.stat("maxHp")} <r_arrow> ${after.stat("maxHp")}`,
            `${stats(4351)} ${m.stat("maxMp")} <r_arrow> ${after.stat("maxMp")}`,
          ].join("\n");
          const prompt = speech(required(messages.at(-1)), id, next);
          return confirm(`${preview}<PAGE>${prompt}`, selection, () => ({
            text: speech(kind === "change" ? 11 : 20, id, next),
            advance: home,
          }));
        }
        function list(start: number): Window {
          const entries = jobs
            .slice(start, start + 4)
            .map((n) => row(`job-${n}`, `${options(n - 1)}  ${m.levels[n]}`, () => offer(n)));
          if (start) entries.push(row("previous", "<l_arrow>", () => list(start - 4)));
          if (start + 4 < jobs.length) entries.push(row("next", "<r_arrow>", () => list(start + 4)));
          return { text: speech(9, id, job), options: entries, cancel: home };
        }
        return kind === "change" ? list(0) : offer(job);
      });
    }
    function home(): Window {
      const exit = () => ({ text: text(required(farewell)), advance: leave });
      const entries = [row("change", options(14), () => choose("change"))];
      if (revocationUnlocked(h)) entries.push(row("revocate", options(15), () => choose("revocate")));
      // The abbey labels only include a level prefix here. Reuse the bank’s exit.
      entries.push(row("leave", table("bin/menu/str_bank")(2), exit));
      return { text: text(required(opening)), options: entries, cancel: exit };
    }
    return home();
  }
  return { text: scene.name, advance: leave };
}

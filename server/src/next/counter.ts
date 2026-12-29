import { strings } from "@dqix/rom/strings";
import type { FieldAction } from "@dqix/wire/room";
import { type Hero, readName } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import type { Seat } from "@dqix/world/room";
import { bookRoom, churchOffer, divination, readInn, teller } from "@dqix/world/services";
import type { Scene } from "@dqix/world/story";
import { localized } from "@dqix/world/tables";
import { abbeyOffer, revocationUnlocked, vocations } from "@dqix/world/vocations";
import type { World } from "./load.ts";

// Selection and confirmation only live on the attachment. No change to a
// Hero takes place until the room accepts the final action.
export type Next = FieldAction | (() => Window);
export type Window = {
  text: string;
  options?: { id: string; label: string; next: Next }[];
  cancel?: Next;
  advance?: Next;
};
const leave: FieldAction = { kind: "close" };
const row = (id: string, label: string, next: Next) => ({ id, label, next });

export function counter(
  world: World,
  h: Hero,
  scene: Extract<Scene, { type: "service" }>,
  wait: Seat["serviceWait"],
  language: number,
  label: (id: number) => string,
  saved: boolean,
): Window {
  const members = Array.from(h.order).flatMap((id, i) => {
    const m = h.party(i);
    return m.npcKind ? [] : [{ id, name: readName(m.nameGlyphs) ?? "", job: m.vocation }];
  });
  const table = (stem: string) => strings(localized(world.places.rom, `data/${stem}`, language, "nat"));
  function confirm(text: string, action: FieldAction, back: Next): Window {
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
  if (wait) {
    if ("mix" in wait && wait.mix.phase === "confirm")
      return confirm("Save?", { kind: "confirmMix" }, { kind: "cancelMix" });
    return { text: "..." };
  }
  const argument = scene.args[0] ?? 0;
  if (scene.name === "church") {
    const stem = `scenario/str_ch${Math.max(0, argument - 1)}`;
    const text = table(world.places.rom.paths.has(`data/${stem}.gp2`) ? stem : "scenario/str_ch0");
    if (saved) return { text: `${text(1011)}<PAGE>${text(1090)}`, advance: leave };
    const exit = () => ({ text: text(1090), advance: leave });
    const prayer = (treatment: Extract<FieldAction, { kind: "prayer" }>["treatment"]) => () => {
      const first = required(churchOffer(h, treatment, null).messages[0]);
      return select(text(first), home, ({ id, name }) => {
        const { messages, request } = churchOffer(h, treatment, id);
        const prompt = text(required(messages[1]))
          .replaceAll("<TARGET>", () => name)
          .replaceAll("<val_1>", String(request?.fee ?? 0));
        return request
          ? confirm(prompt, { kind: "prayer", member: id, treatment }, home)
          : { text: prompt, advance: home };
      });
    };
    function fortune(): Window {
      const { events, messages } = divination(h, world.battle.hero);
      const lines = events.map(({ member, job, remaining }, i) =>
        text(required(messages[i + 1]))
          .replaceAll("<TARGET>", () => required(members.find((m) => m.id === member)).name)
          .replaceAll("<str_2>", () => text(30 + job))
          .replaceAll("<val_1>", String(remaining ?? 0)),
      );
      return { text: [text(1020), ...lines].join("<PAGE>"), advance: home };
    }
    function home(): Window {
      return {
        text: text(1000),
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
    return home();
  }
  if (scene.name === "inn" || scene.name === "reception") {
    const { variant, pricePerGuest } = readInn(
      world.places.rom,
      scene.name === "reception" ? "reception" : argument,
      language,
    );
    const name = `scenario/str_in${variant}`;
    const text = table(world.places.rom.paths.has(`data/${name}.gp2`) ? name : "scenario/str_in0");
    const { greeting } = bookRoom(h, world.places.cycle, pricePerGuest, "leave");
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
      text: text(greeting.key)
        .replaceAll("<val_1>", String(greeting.guests))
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
    const exit = () => ({ text: lines(teller(h, { kind: "leave" })), advance: leave });
    function transfer(kind: "deposit" | "withdraw") {
      const offer = teller(h, { kind: "choose", transfer: kind }),
        limit = offer.find((e) => e.kind === "amount");
      if (!limit) return { text: lines(offer), advance: home };
      const max = limit.maximum;
      function amount(value: number): Window {
        const options = [row("confirm", label(27), { kind, amount: value })];
        if (value < max)
          options.push(
            row("increase", "+1000", () => amount(value + 1000)),
            row("maximum", String(max), () => amount(max)),
          );
        if (value > 1000) options.push(row("decrease", "-1000", () => amount(value - 1000)));
        options.push(row("back", label(28), home));
        return { text: `${text(kind === "deposit" ? 0 : 1)}  ${value} G`, options, cancel: home };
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
    const opening = required(abbeyOffer(h, world.abbey, null).messages[0]);
    function choose(kind: "change" | "revocate") {
      return select(text(kind === "change" ? 6 : 15), home, ({ id, name, job }) => {
        function offer(next: number): Window {
          const a =
            kind === "change" ? ({ kind, member: id, job: next } as const) : ({ kind, member: id } as const);
          const { messages, selection } = abbeyOffer(h, world.abbey, a);
          const prompt = text(required(messages.at(-1)))
            .replaceAll("<TARGET>", () => name)
            .replaceAll("<str_2>", () => text(35 + next));
          return selection ? confirm(prompt, selection, home) : { text: prompt, advance: home };
        }
        function list(start: number): Window {
          const options = jobs
            .slice(start, start + 4)
            .map((n) => row(`job-${n}`, text(35 + n), () => offer(n)));
          if (start) options.push(row("previous", "<", () => list(start - 4)));
          if (start + 4 < jobs.length) options.push(row("next", ">", () => list(start + 4)));
          return { text: name, options, cancel: home };
        }
        return kind === "change" ? list(0) : offer(job);
      });
    }
    function home(): Window {
      const options = [row("change", "Change vocation", () => choose("change"))];
      if (revocationUnlocked(h)) options.push(row("revocate", "Revocate", () => choose("revocate")));
      options.push(row("leave", "Leave", leave));
      return { text: text(opening), options, cancel: leave };
    }
    return home();
  }
  return { text: scene.name, advance: leave };
}

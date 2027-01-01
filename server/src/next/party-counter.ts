import type { Rom } from "@dqix/rom/rom";
import { labels, strings } from "@dqix/rom/strings";
import type { FieldAction } from "@dqix/wire/room";
import { type Hero, readName } from "@dqix/world/hero";
import { roster } from "@dqix/world/party";
import { required } from "@dqix/world/records";
import { localized } from "@dqix/world/tables";
import type { Next, Window } from "./counter.ts";

export function partyCounter(rom: Rom, language: number, h: Hero): Window {
  const text = strings(localized(rom, "data/bin/menu/str_lui", language, "nat"));
  const label = labels(localized(rom, "data/bin/menu/bm_lui", language));
  const job = labels(localized(rom, "data/bin/menu/bm_dama", language));
  const lineup = strings(localized(rom, "data/bin/menu/str_btl", language, "nat"))(30012);
  const { waiting, active } = roster(h);
  const reserve = waiting.filter((m) => !((m.record[0] ?? 0) & 128));
  const removable = reserve.filter((m) => !m.preset && !((m.record[0] ?? 0) & 64));
  const members = active.filter(({ id, member }) => id !== 0 && !member.npcKind);
  const room = waiting.length < 8 + h.extraStandbySlots;
  const leave: FieldAction = { kind: "close" };
  const row = (id: string, label: string, next: Next) => ({ id, label, next });
  const back = row("back", label(41), home);

  function confirm(name: string, action: Next, back: Next): Window {
    return { text: name, options: [row("yes", label(30), action), row("no", label(31), back)], cancel: back };
  }
  function cancelDismiss(): Window {
    return { ...home(), text: `${text(28)}<PAGE>${text(2)}` };
  }
  function list(kind: "call" | "dismiss", start = 0): Window {
    const people = kind === "call" ? reserve : removable;
    const page = () => list(kind, start);
    const options = people.slice(start, start + 4).map((m) => {
      const id = m.standbyId,
        name = required(readName(m.nameGlyphs) ?? undefined);
      const action = { kind, standby: id };
      return row(`standby-${id}`, name, () =>
        kind === "dismiss"
          ? confirm(
              text(25).replaceAll("<TARGET>", () => name),
              action,
              cancelDismiss,
            )
          : confirm(name, action, page),
      );
    });
    if (start) options.push(row("previous", "<l_arrow>", () => list(kind, start - 4)));
    if (start + 4 < people.length) options.push(row("next", "<r_arrow>", () => list(kind, start + 4)));
    if (options.length === 1) options.push(back);
    return { text: text(kind === "call" ? 76 : 24), options, cancel: home };
  }

  function order(first?: number): Window {
    const options = active.map(({ id, member }) => {
      const name = required(readName(member.nameGlyphs) ?? undefined);
      return row(`member-${id}`, name, () => {
        if (first === undefined) return order(id);
        const ids = active.map((m) => (m.id === id ? first : m.id === first ? id : m.id));
        const names = ids.map((i) => readName(h.party(h.order.indexOf(i)).nameGlyphs));
        return confirm(names.join("  "), { kind: "order", ids }, home);
      });
    });
    return {
      text: first === undefined ? lineup : (options[h.order.indexOf(first)]?.label ?? lineup),
      options,
      cancel: home,
    };
  }
  function home(): Window {
    const options = [];
    if (reserve.length && active.length < 4) options.push(row("call", label(2), () => list("call")));
    if (room && members.length)
      options.push(
        row("standby", label(3), () => ({
          text: text(7),
          options: [
            ...members.map(({ member, id }) =>
              row(`member-${id}`, required(readName(member.nameGlyphs) ?? undefined), {
                kind: "standBy",
                member: id,
              }),
            ),
            back,
          ],
          cancel: home,
        })),
      );
    if (room && waiting.length + active.length < 13)
      options.push(
        row("recruit", label(5), () => ({
          text: label(17),
          options: [1, 2, 3, 4, 5, 6].map((n) => row(`job-${n}`, job(n - 1), { kind: "creator", job: n })),
          cancel: home,
        })),
      );
    if (removable.length)
      options.push(row("dismiss", label(6), () => confirm(text(29), () => list("dismiss"), cancelDismiss)));
    if (active.length > 1 && active.every(({ member }) => !member.npcKind))
      options.push(row("order", lineup, () => order()));
    options.push(row("leave", label(41), leave));
    return options.length === 1
      ? { text: text(1), advance: leave }
      : { text: text(0), options, cancel: leave };
  }
  return home();
}

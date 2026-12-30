import type { BattleEvent } from "@dqix/wire/battle-events";
import type { RewardAction } from "@dqix/wire/room";
import { fightFor, fightView, previewRewards } from "@dqix/world/fights";
import { Hero } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import type { Room, Seat } from "@dqix/world/room";
import { baseStats } from "@dqix/world/stats";
import type { World } from "./load.ts";
import { rewardMessages } from "./reward-messages.ts";
import { SkillSelection } from "./skills.ts";

const attributes = [
  "strength",
  "agility",
  "resilience",
  "deftness",
  "charm",
  "magicalMending",
  "magicalMight",
  "maxHp",
  "maxMp",
] as const;
type Page = BattleEvent[] | SkillSelection;

// The room retains the pending members on reconnect. A viewer can reread
// the awards, but can never reopen an allocation already accepted there.
export class Rewards {
  #pages: Page[] = [];
  #skills: SkillSelection | undefined;
  #events: { after: number; event: BattleEvent }[] = [];
  constructor(
    world: World,
    room: Room,
    private viewer: Seat,
    language: number,
  ) {
    const fight = required(fightFor(room, viewer.hero)),
      seat = fight.heroes.indexOf(viewer.hero),
      previous = Hero.read(viewer.slot);
    const { hero, events, payout } = required(
      previewRewards(room, required(world.room.field.combat ?? undefined), fight).result.participants[seat],
    );
    const recipient = (id: number) =>
      required(fight.battle.party.members.find((m) => m.seat === seat && (viewer.home || m.id === id))).id;
    const pending = required(fight.rewards?.skills[seat]);
    for (const e of events) {
      if (e.kind === "experience")
        this.emit({ kind: "award", recipient: recipient(e.member), reward: "xp", amount: e.xp });
      if (e.kind !== "level") continue;
      const person = hero.party(hero.order.indexOf(e.member));
      const before = baseStats(previous.party(previous.order.indexOf(e.member)), world.battle.hero);
      const after = baseStats(person, world.battle.hero);
      const id = recipient(e.member);
      const page: BattleEvent[] = [
        {
          kind: "award",
          recipient: id,
          reward: "level",
          amount: e.level,
          attributes: attributes.map((k) => ({ before: before[k], after: after[k] })),
        },
      ];
      if (e.points) page.push({ kind: "award", recipient: id, reward: "skill", amount: e.points });
      this.#pages.push(page);
      if (pending.includes(e.member)) this.#pages.push(new SkillSelection(world, person, e.member, language));
    }
    if (!payout.gold && !payout.items.length) return;
    const messages = rewardMessages(world, language, room, fight, seat);
    if (payout.gold) {
      this.#pages.push([
        { kind: "award", recipient: -1, reward: "gold", amount: payout.gold },
        messages.gold(payout.gold),
      ]);
    }
    for (const drop of payout.items) {
      const [first, ...later] = messages.item(drop);
      this.#pages.push([
        { kind: "award", recipient: -1, reward: "item", amount: 1, item: drop.item, monster: drop.monster },
        required(first),
      ]);
      for (const page of later) this.#pages.push([page]);
    }
    // The client omits the XP panel when all amounts are zero.
    if (!events.some((e) => e.kind === "experience" && e.xp)) this.show(required(this.#pages.shift()));
  }

  private emit(event: BattleEvent, after = 0) {
    this.#events.push({ event, after });
  }
  press(edge: number): RewardAction | undefined {
    if (this.#skills) {
      const choice = this.#skills.press(edge);
      if (!choice) this.emit(this.#skills.menu());
      return choice;
    }
    if (!(edge & 0x603)) return;
    const page = this.#pages.shift();
    if (!page) return { kind: "defer" };
    this.show(page);
  }

  private show(page: Page) {
    this.emit({ kind: "resultsClosed" });
    if (page instanceof SkillSelection) {
      this.#skills = page;
      this.emit({ kind: "skillStart" });
      this.emit(page.menu("panel"), 30);
      this.emit(page.menu("icon"), 4);
      this.emit(page.menu(), 28);
    } else {
      for (const [i, event] of page.entries()) {
        this.emit(event, i ? 0 : 1);
        if (event.kind === "message") {
          // The reward panel types two glyphs per two ticks after opening.
          const glyphs = event.text.replace(/.\xff/gs, "").match(/<[^<>]+>|./g)?.length ?? 0;
          this.emit({ kind: "awaitAdvance" }, 6 + 2 * Math.ceil(glyphs / 2));
        }
      }
    }
  }

  drain(room: Room) {
    // All choices at the same prompt share a revision until settlement.
    // End the fade only when the room has advanced past this member.
    const fight = required(fightFor(room, this.viewer.hero));
    const view = fightView(fight, fight.heroes.indexOf(this.viewer.hero));
    if (this.#skills && view.skillMember !== this.#skills.member) {
      this.#skills = undefined;
      this.emit({ kind: "skillEnd" });
      this.emit({ kind: "resultsClosed" }, 28);
    }
    return this.#events.splice(0);
  }
}

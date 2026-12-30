import type {
  Allocation,
  ColourChoice,
  MapList,
  PartyTricks,
  RecordsMenu,
  SkillPoints,
  Volume,
} from "@dqix/wire/facts";
import { type Menu, type MenuPages, type NativeChoice, type PageAction, trickSlots } from "@dqix/wire/menu";
import type { MenuWindows } from "../render/menu-windows.ts";
import type { Panel } from "../render/panel.ts";
import type { Point } from "./field-menu.ts";
import { MapMenu } from "./map-menu.ts";
import { wrap } from "./menu-choice.ts";
import type { MenuData } from "./menu-data.ts";
import { ProfileMenu } from "./profile.ts";
import { RecordList } from "./record-list.ts";

type Page =
  | { profile: ProfileMenu; arrow?: never }
  | RecordsMenu
  | MapList
  | Allocation
  | ColourChoice
  | PartyTricks
  | SkillPoints
  | Volume;

// Navigation and tentative points belong to the viewer. Every actual change
// uses the menu revision and goes through the same receipt as equipment.
export class Settings {
  page: Page | undefined;
  #maps: MapMenu | undefined;
  #records: RecordList | undefined;
  #phase = 1;
  animate(now: number) {
    if (!this.page || !("arrow" in this.page) || !this.page.arrow) return false;
    const phase = Math.floor(now / 100) % 8;
    if (phase === this.#phase) return false;
    this.#phase = phase;
    return true;
  }
  #row = 0;
  #member = 0;
  #skill = 0;
  #confirm: { spend: boolean; selected: number } | undefined;
  #touched = -1;
  constructor(
    private windows: MenuWindows,
    private language: number,
    private data: MenuData,
    private other: Panel,
    private send: (a: PageAction) => void,
  ) {}
  open(choice: NativeChoice, menu: Menu, facts: MenuPages) {
    const language = this.language;
    this.#member = this.#row = 0;
    this.#confirm = undefined;
    this.#touched = -1;
    if (choice.kind === "nativePage" && choice.page === "records" && facts.records) {
      this.page = {
        language,
        records: facts.records.entries.slice(0, 6),
        highlight: 0,
        above: false,
        below: facts.records.entries.length > 6,
      };
    } else if (choice.kind === "nativePage" && choice.page === "maps" && facts.maps) {
      this.#maps = new MapMenu(this.windows, language, facts.maps, this.data, (a) => this.#close(a));
      this.page = this.#maps.page;
    } else if (choice.kind === "nativeColour") {
      const m = menu.members.find((m) => m.id === choice.member);
      if (!m) return false;
      this.#member = m.id;
      this.page = { language, colour: m.appearance.colour, frame: m.appearance.colour };
    } else if (choice.kind === "nativePage" && choice.page === "skills") {
      this.#members(menu, facts);
    } else if (choice.kind === "nativePage" && choice.page === "tricks") {
      this.page = { language, tricks: facts.tricks };
    } else if (choice.kind === "nativePage" && choice.page === "profile" && facts.profile) {
      this.page = {
        profile: new ProfileMenu(this.windows.rom, language, facts.profile, (changes) =>
          this.#close(changes ? { kind: "setProfile", changes } : undefined),
        ),
      };
    } else if (choice.kind === "nativePage" && choice.page === "volume") {
      this.page = { language, music: facts.music, effects: facts.effects };
    } else return false;
    return true;
  }
  #members(menu: Menu, facts: MenuPages) {
    const members = facts.allocations.flatMap(({ member, allocation }) => {
      const m = menu.members.find((m) => m.id === member);
      return m ? [{ name: m.name, hp: m.hp, hpMax: m.hpMax, points: allocation.remaining }] : [];
    });
    this.#touched = -1;
    this.#row = this.#member;
    this.page = { language: this.language, members, selected: this.#row };
  }
  #close(action?: PageAction) {
    this.#maps = undefined;
    this.page = undefined;
    if (action) this.send(action);
  }
  press(menu: Menu, facts: MenuPages, key: number, point?: Point) {
    const v = this.page;
    if (!v) return;
    if ("profile" in v) return v.profile.press(key, point);
    if ("maps" in v) return this.#maps?.press(key, point);
    let ok = !!(key & 0x601);
    const back = !!(key & 2),
      dx = key & 16 ? 1 : key & 32 ? -1 : 0,
      dy = key & 128 ? 1 : key & 64 ? -1 : 0;
    if ("records" in v) {
      if (this.#records) {
        if (this.#records.press(key, point)) {
          this.#records = undefined;
          delete v.inactive;
        }
        return;
      }
      const ids = facts.records?.entries;
      if (back || !ids) return this.#close();
      let start = ids.indexOf(v.records[0] ?? -1);
      const touch = point && point.x < 154 ? Math.floor((point.y - 8) / 16) : -1;
      if (touch >= 0 && touch < v.records.length) {
        ok = touch === this.#touched;
        this.#row = this.#touched = touch;
      } else if (dy) {
        this.#touched = -1;
        const index = wrap(start + v.highlight + dy, ids.length);
        start = Math.min(index, Math.max(start, index - 5));
        this.#row = index - start;
      }
      v.highlight = this.#row;
      v.records = ids.slice(start, start + 6);
      v.above = start > 0;
      v.below = start + 6 < ids.length;
      const kind = v.records[this.#row];
      if (ok && kind !== undefined && facts.records) {
        this.#touched = -1;
        v.inactive = true;
        this.#records = new RecordList(this.windows, this.other, this.data, facts.records, kind);
      }
      return;
    }
    if (this.#confirm && "skills" in v) {
      const q = this.#confirm;
      if (point && point.x >= 200 && point.y >= 152) {
        q.selected = Number(point.y >= 172);
        ok = true;
      }
      if (dy) q.selected = 1 - q.selected;
      if (back || ok) {
        this.#confirm = undefined;
        const draft = facts.allocations[this.#member];
        if (ok && !q.selected && draft) {
          const choices = v.skills.flatMap((s) => (s.added ? [{ tree: s.id, points: s.added }] : []));
          if (q.spend && choices.length) this.#close({ kind: "allocate", member: draft.member, choices });
          else this.#members(menu, facts);
        }
      }
      return;
    }
    if ("colour" in v) {
      if (back) return this.#close();
      if (point) {
        const x = Math.floor((point.x - 40) / 32),
          y = Math.floor((point.y - 32) / 32);
        if (x < 0 || x >= 4 || y < 0 || y >= 4) return;
        const c = y * 4 + x;
        ok = this.#touched === c;
        v.colour = this.#touched = c;
      } else {
        this.#touched = -1;
        v.colour = wrap((v.colour >> 2) + dy, 4) * 4 + wrap((v.colour & 3) + dx, 4);
      }
      v.frame = v.colour;
      if (ok) this.#close({ kind: "setColour", member: this.#member, colour: v.colour });
      return;
    }
    const rows = this.windows.art.rows(v);
    if (point) {
      const row = rows.findIndex(
        ({ x, y }) =>
          point.y >= y &&
          point.y < y + 16 &&
          point.x >= x &&
          (!("tricks" in v && v.choices) || point.x < x + 104),
      );
      if (row < 0) return;
      this.#row = row;
      ok = this.#touched === row;
      this.#touched = row;
    } else if (key) this.#touched = -1;
    if ("tricks" in v && v.choices) {
      if (back) {
        this.#row = v.pinned ?? 0;
        this.#touched = -1;
        delete v.pinned;
        delete v.choices;
      } else if (ok) {
        const trick = v.choices.ids[this.#row] ?? -1,
          slot = trickSlots[v.pinned ?? -1];
        if (trick >= 0 && slot !== undefined) this.#close({ kind: "assignTrick", slot, trick });
      } else if (dx && (this.#row % 2 === 1) === (dx === 1)) {
        v.choices.page = 1 - v.choices.page;
        v.choices.ids = facts.available.slice(v.choices.page * 16, v.choices.page * 16 + 16);
        this.#row ^= 1;
      } else this.#row = wrap(this.#row + dy * 2 + dx, 16);
      return;
    }
    this.#row = wrap(this.#row + dy, rows.length);
    if ("skills" in v) {
      v.selected = this.#row;
      const row = v.skills[v.selected];
      if (row) this.#skill = v.selected;
      if (back && !row?.added) this.#confirm = { spend: false, selected: 0 };
      else if (ok && !row) this.#confirm = { spend: true, selected: 0 };
      else if (row && (back || dx < 0) && row.added) {
        row.added--;
        v.remaining++;
      } else if (row && (ok || dx > 0) && v.remaining && row.points + row.added < 100) {
        row.added++;
        v.remaining--;
      } else if (ok && !v.remaining) this.#row = v.selected = v.skills.length;
    } else if ("music" in v) {
      const field = this.#row === 0 ? "music" : "effects";
      if (back || (ok && this.#row === 2))
        return this.#close({ kind: "setVolume", music: v.music, effects: v.effects });
      if (this.#row < 2) {
        if (point && point.x >= 132 && point.x < 212) v[field] = 1 + Math.floor((point.x - 132) / 16);
        else v[field] = Math.min(5, Math.max(1, v[field] + dx));
      }
    } else if (back) return this.#close();
    else if ("members" in v) {
      v.selected = this.#row;
      const entry = facts.allocations[v.selected];
      if (ok && entry?.allocation.remaining) {
        this.#touched = -1;
        this.#member = v.selected;
        this.#skill = this.#row = 0;
        this.page = structuredClone(entry.allocation);
      }
    } else if (ok) {
      if (this.#row === 7) return this.#close();
      this.#touched = -1;
      v.pinned = this.#row;
      this.#row = 0;
      v.choices = { page: 0, ids: facts.available.slice(0, 16) };
    }
  }
  draw(p: Panel, menu: Menu, facts: MenuPages) {
    const v = this.page;
    if (!v) return;
    if ("profile" in v) {
      v.profile.draw(p);
      return;
    }
    if ("maps" in v) {
      return this.#maps?.draw(p, this.#phase);
    }
    if (!("colour" in v)) {
      if (this.#confirm || this.#records) delete v.arrow;
      else v.arrow = { row: this.#row, phase: this.#phase };
      if (this.#touched >= 0) v.touched = this.#touched;
      else delete v.touched;
    }
    if ("records" in v) {
      this.windows.overlay(p, v);
      if (this.#records) return this.#records.draw(p);
      return facts.records && this.windows.recordStats(facts.records.stats);
    }
    if ("skills" in v) p.clear();
    if (!("skills" in v)) {
      this.windows.overlay(p, v);
      return;
    }
    const entry = facts.allocations[this.#member];
    const m = menu.members.find((m) => m.id === entry?.member),
      s = v.skills[this.#skill];
    if (!entry || !m || !s) return;
    this.windows.overlay(p, v, m.vocation);
    if (this.#confirm) {
      const label = this.windows.art.skillMessages(this.language);
      p.window(2, 120, 252, 70);
      p.wrap(12, 130, 226, 2, label(this.#confirm.spend ? 1001 : 1000));
      p.window(200, 152, 54, 38);
      p.text(212, 159, label(10));
      p.text(212, 175, label(11));
      p.cursor(196, 161 + 16 * this.#confirm.selected);
    }
    const icon = entry.icons[this.#skill] ?? -1;
    return this.windows.skill(
      { language: this.language, member: m.id, skill: s.id, points: s.points, ...(icon >= 0 && { icon }) },
      m.appearance.colour,
    );
  }
}

import type { Console, Input } from "./console.ts";

const RECORD = 0x74;
const GAME_STATE = 0x020f33d8;
const WIRELESS_PLAYERS = 0x020fefec + 0x100d;

export class Party {
  readonly #players = new Map<number, Console>();
  readonly #home = new Map<Console, Uint8Array>();
  readonly #records = new Uint8Array(4 * RECORD);
  #mask = 1;
  #lastGuest = 0;

  constructor(host: Console) {
    if (host.receiveParty) throw new Error("already in a party");
    this.#connect(0, host);
  }

  #connect(slot: number, player: Console) {
    this.#players.set(slot, player);
    player.receiveParty = (to) => {
      player.memory.set(this.#records, to);
      return this.#mask;
    };
  }

  join(guest: Console) {
    if (this.#lastGuest) throw new Error("party has ended");
    if (guest.receiveParty) throw new Error("already in a party");
    if (!guest.game.party_ready(0)) throw new Error("guest is not ready");
    const joining = [1, 2, 3].find(
      (slot) =>
        !this.#players.has(slot) && [...this.#players.values()].every((c) => c.game.party_ready(slot)),
    );
    if (!joining) throw new Error("need a free field and Hero slot");
    this.#home.set(guest, guest.state());
    this.#mask |= 1 << joining;
    const name = guest.game.party_join(joining, this.#mask, joining);
    for (const [slot, player] of this.#players) {
      const to = player.game.party_join(slot, this.#mask, joining);
      player.memory.set(guest.memory.subarray(name, name + 12), to);
    }
    this.#connect(joining, guest);
    return joining;
  }

  // Explicit departure only. After the last guest, keep calling frame
  // until the host's receiveParty clears and it can run solo again.
  leave(slot: number) {
    const guest = this.#players.get(slot);
    const home = guest && this.#home.get(guest);
    if (!guest || !home) throw new Error("no guest in this slot");
    this.#mask &= ~(1 << slot);
    this.#players.delete(slot);
    if (this.#players.size === 1) this.#lastGuest = slot;
    this.#records.fill(0, slot * RECORD, (slot + 1) * RECORD);
    this.#home.delete(guest);
    delete guest.receiveParty;
    const at = guest.game.party_progress();
    const progress = at && guest.memory.slice(at, at + guest.game.party_progress_size());
    guest.restore(home);
    if (progress) {
      guest.memory.set(progress, at);
      guest.game.party_return();
    }
  }

  // Freeze all outgoing records before any player runs. Each has a 16-byte
  // movement header and five 20-byte packets.
  frame(inputs: readonly Input[]) {
    for (const [slot, player] of this.#players) {
      const start = player.game.party_record();
      this.#records.set(player.memory.subarray(start, start + RECORD), slot * RECORD);
    }
    for (const [slot, player] of this.#players) player.frame(inputs[slot] ?? { buttons: 0 });

    const host = this.#players.get(0);
    if (!host || !this.#lastGuest) return;
    if (host.game.party_ready(0)) {
      delete host.receiveParty;
      this.#players.delete(0);
    } else if (host.memory[WIRELESS_PLAYERS] === 1 && host.game.party_ready(this.#lastGuest)) {
      // Removing guests leaves hosting active, which blocks Quick Save.
      // Ask the field loop (ov017_021941fc) to run EndLocalWirelessSession
      // once the game has removed everyone and finished any queued work.
      const resources = host.view.getUint32(GAME_STATE, true);
      host.memory[resources + 0x42e1] = 1;
    }
  }
}

import type { Console, Input } from "./console.ts";

const RECORD = 0x74;

export class Party {
  readonly players: Console[];
  readonly #records = new Uint8Array(4 * RECORD);

  constructor(host: Console) {
    this.players = [host];
  }

  join(guest: Console) {
    const joining = this.players.length;
    if (joining >= 4 || this.players.includes(guest)) throw new Error("invalid guest");
    if (guest.receiveParty || ![...this.players, guest].every((c) => c.game.party_ready(joining)))
      throw new Error("need a free field and Hero slot");
    this.players.push(guest);
    const mask = (1 << this.players.length) - 1;
    const name = guest.game.party_join(joining, mask, joining);
    for (const [slot, player] of this.players.entries()) {
      player.receiveParty = (to) => {
        player.memory.set(this.#records, to);
        return mask;
      };
      if (player !== guest) {
        const to = player.game.party_join(slot, mask, joining);
        player.memory.set(guest.memory.subarray(name, name + 12), to);
      }
    }
  }

  // Freeze all outgoing records before any player runs. Each has a 16-byte
  // movement header and five 20-byte packets.
  frame(inputs: readonly Input[]) {
    for (const [slot, player] of this.players.entries()) {
      const start = player.game.party_record();
      this.#records.set(player.memory.subarray(start, start + RECORD), slot * RECORD);
    }
    for (const [slot, player] of this.players.entries()) player.frame(inputs[slot] ?? { buttons: 0 });
  }
}

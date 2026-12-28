import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { companion, follow, followClimb } from "../../src/field/follow.ts";
import { program, ready, state } from "../kit/reference.ts";

const saves = process.env.DQIX_PARTY_SAVES;
test.skipIf(!saves || !process.env.DQIX_ROM)(
  "the follower trail wraps and resumes with living and fallen pairs",
  () => {
    if (!saves) throw Error("Missing party save");
    const c = ready(program(), readFileSync(join(saves, "p1.sav")));
    for (let i = 0; i < 60; i++) c.frame({ buttons: 0 });
    const g = c.game as typeof c.game & {
      FollowPartyMember_020391ac(p: number): void;
      ResetFollowTrail_02039d24(p: number): void;
      _ZNK9GameState12GetTickCountEv(state: number): number;
      _ZNK8Object3D17GetInheritedAlphaEv(object: number): number;
    };
    const { view: v, memory: m } = c,
      w = (p: number) => v.getInt32(p, true),
      h = (p: number) => v.getInt16(p, true);
    const a = w(state + 8),
      b = w(state + 20);
    expect(m[b + 0x1c8]).toBe(0);
    for (const dead of [false, true]) {
      g.ResetFollowTrail_02039d24(b);
      for (const member of [a, b]) v.setUint32(w(member + 0x130), Number(dead), true);
      v.setInt16(b + 0xb4, 393, true);
      v.setInt16(b + 0xae, 0, true);
      const leader = { x: 0, y: 0, z: 0, yaw: 0, target: 0, speed: 0, moving: false };
      let member = companion(leader);
      for (let i = 0; i < 1000; i++) {
        leader.moving = i >= 3 && i % 160 < 140;
        if (leader.moving) {
          leader.x += Math.round(735 * Math.sin(i / 50));
          leader.z += Math.round(735 * Math.cos(i / 50));
        }
        const { pose } = member;
        pose.x += Math.round((leader.x - pose.x) * 0.1);
        pose.z += Math.round((leader.z - pose.z) * 0.1);
        for (const [object, pos] of [
          [a, leader],
          [b, pose],
        ] as const) {
          v.setInt32(object + 68, pos.x, true);
          v.setInt32(object + 76, pos.z, true);
        }
        m[a + 0xc0] = Number(leader.moving);
        m[a + 0xbe] = Number(leader.moving);
        g.FollowPartyMember_020391ac(b);
        follow(member, leader, dead);
        const expected = new Uint8Array(128),
          points = new Int32Array(expected.buffer);
        for (const [j, p] of member.trail.entries()) points.set([p.x, p.z], 2 * j);
        expect(m.subarray(b + 0x1d0, b + 0x250)).toEqual(expected);
        expect(
          [member.newest, member.next, member.limit, pose.target, Number(pose.moving)],
          `step ${i} dead ${dead}`,
        ).toEqual([
          v.getUint8(b + 0x1cb),
          v.getUint8(b + 0x1cc),
          h(b + 0xb4),
          h(b + 0xae),
          v.getUint8(b + 0xbe),
        ]);
        if (i % 57 === 0) member = JSON.parse(JSON.stringify(member));
      }
      const ticks = g._ZNK9GameState12GetTickCountEv(state);
      m[a + 0x26c] = 1;
      for (let tick = 0; tick < 40; tick++) {
        const phase = tick < 5 ? "mount" : tick < 30 ? "climb" : tick < 35 ? "over" : "walk";
        m[a + 0x26d] = { mount: 1, climb: 2, over: 4, walk: 5 }[phase];
        leader.y += 245;
        v.setInt32(a + 72, leader.y, true);
        const { pose } = member;
        pose.x = leader.x;
        pose.z = leader.z - 4095 - (tick % 3);
        v.setInt32(b + 68, pose.x, true);
        v.setInt32(b + 72, pose.y, true);
        v.setInt32(b + 76, pose.z, true);
        g.FollowPartyMember_020391ac(b);
        followClimb(member, leader, phase, ticks);
        expect([
          pose.x,
          pose.y,
          pose.z,
          pose.target,
          +pose.moving,
          member.limit,
          member.fade,
          member.alpha,
          member.newest,
          member.next,
          +!!member.trail.length,
        ]).toEqual([
          w(b + 68),
          w(b + 72),
          w(b + 76),
          h(b + 0xae),
          v.getUint8(b + 0xbe),
          h(b + 0xb4),
          w(b + 0x268),
          g._ZNK8Object3D17GetInheritedAlphaEv(b),
          v.getUint8(b + 0x1cb),
          v.getUint8(b + 0x1cc),
          v.getUint8(b + 0x1cd),
        ]);
        member = JSON.parse(JSON.stringify(member));
      }
      m[a + 0x26c] = 0;
    }
  },
  30000,
);

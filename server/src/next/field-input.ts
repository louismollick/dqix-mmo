import { choices as appearance } from "@dqix/wire/messages";
import type { FieldAction } from "@dqix/wire/room";
import { validCharacter } from "../input.ts";

function numberIn(x: unknown, max: number): x is number {
  return typeof x === "number" && Number.isInteger(x) && x >= 0 && x < max;
}
export function fieldAction(value: object): FieldAction | undefined {
  const {
    kind,
    stage,
    owner,
    slot,
    stop,
    index,
    choice,
    until,
    amount,
    treatment,
    member,
  }: Record<string, unknown> = {
    ...value,
  };
  const n = Object.keys(value).length;
  if (
    n === 3 &&
    kind === "recruit" &&
    "job" in value &&
    numberIn(value.job, 7) &&
    value.job > 0 &&
    "candidate" in value &&
    value.candidate &&
    typeof value.candidate === "object" &&
    Object.keys(value.candidate).length === Object.keys(appearance).length + 1 &&
    validCharacter(value.candidate)
  )
    return { kind, job: value.job, candidate: value.candidate };
  if (
    n === 2 &&
    kind === "skip" &&
    (stage === "before" || stage === "after" || stage === "offering" || stage === "descent")
  )
    return { kind, stage };
  if (n === 2 && kind === "gesture" && (slot === null || numberIn(slot, 4))) return { kind, slot };
  if (n === 2 && kind === "station" && numberIn(stop, 256)) return { kind, stop };
  if (
    n === 3 &&
    kind === "give" &&
    (owner === "bag" || numberIn(owner, 4)) &&
    numberIn(slot, owner === "bag" ? 152 : 8)
  )
    return { kind, owner, slot };
  if (n === 1 && (kind === "close" || kind === "stop" || kind === "save")) return { kind };
  if (
    n === 2 &&
    kind === "reply" &&
    (choice === "continue" ||
      choice === "yes" ||
      choice === "no" ||
      choice === "accept" ||
      choice === "decline")
  )
    return { kind, choice };
  if (n === 2 && kind === "stay" && (until === "day" || until === "night")) return { kind, until };
  if (
    n === 2 &&
    (kind === "deposit" || kind === "withdraw") &&
    typeof amount === "number" &&
    Number.isSafeInteger(amount)
  )
    return { kind, amount };
  if (
    n === 3 &&
    kind === "prayer" &&
    (treatment === "resurrect" || treatment === "purify" || treatment === "uncurse") &&
    typeof member === "number" &&
    Number.isInteger(member) &&
    member >= 0 &&
    member < 4
  )
    return { kind, treatment, member };
  if (n === 1 && (kind === "up" || kind === "examine" || kind === "enterMap")) return { kind };
  if (
    n === 2 &&
    (kind === "followMap" || kind === "replaceMap" || kind === "chest") &&
    typeof index === "number" &&
    Number.isInteger(index) &&
    index >= (kind === "replaceMap" ? -1 : 0) &&
    index < 99
  )
    return { kind, index };

  if (n === 2 && kind === "revocate" && numberIn(member, 4)) return { kind, member };
  if (n === 3 && kind === "change" && numberIn(member, 4) && "job" in value && numberIn(value.job, 13))
    return { kind, member, job: value.job };
  const { recipe, count, ingredients }: Record<string, unknown> = { ...value };
  if (n === 1 && (kind === "confirmMix" || kind === "cancelMix")) return { kind };
  if (n === 3 && kind === "recipe" && numberIn(recipe, 65536) && numberIn(count, 10))
    return { kind, recipe, count };
  if (
    n === 2 &&
    kind === "manual" &&
    Array.isArray(ingredients) &&
    ingredients.length <= 3 &&
    ingredients.every(
      (c) =>
        c &&
        typeof c === "object" &&
        Object.keys(c).length === 2 &&
        numberIn(c.item, 32768) &&
        numberIn(c.count, 10),
    )
  )
    return { kind, ingredients };
  const { id, ids, standby, choices }: Record<string, unknown> = { ...value };
  if (
    n === 2 &&
    kind === "order" &&
    Array.isArray(ids) &&
    ids.length <= 4 &&
    ids.every((i) => numberIn(i, 4))
  )
    return { kind, ids };
  if (n === 2 && kind === "zoom" && (id === null || numberIn(id, 65536))) return { kind, id };
  if (n === 2 && kind === "standBy" && numberIn(member, 4)) return { kind, member };
  if (n === 2 && (kind === "dismiss" || kind === "call") && numberIn(standby, 256)) return { kind, standby };
  if (
    n === 3 &&
    kind === "allocate" &&
    numberIn(member, 4) &&
    Array.isArray(choices) &&
    choices.length <= 5 &&
    choices.every(
      (c) =>
        c &&
        typeof c === "object" &&
        Object.keys(c).length === 2 &&
        numberIn(c.tree, 256) &&
        numberIn(c.points, 101),
    )
  )
    return { kind, member, choices };
}

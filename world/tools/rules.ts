import { spawnSync } from "node:child_process";
import { readFileSync, writeFileSync } from "node:fs";
import { join } from "node:path";
import { compile, prepareObjects } from "../../game/tools/build.ts";
import { readConfig } from "../../game/tools/config.ts";
import { writeDsObject } from "../../game/tools/wasmobj.ts";
import { sources } from "./sources.ts";

process.env.JOBS ??= "2";
process.env.BINARYEN_CORES ??= "2";
const out = join(import.meta.dir, "../build");
const objects = await compile(sources, out);
const modules = readConfig().filter((m) => ["main", "ov000", "ov024"].includes(m.name));
const { funcs, usedData, dataDefs } = prepareObjects(objects, modules, out);
const symbols = new Map<string, number>();
const callbacks = new Map<string, number>();
const slots: number[] = [];
const functions: { name: string; sig: string }[] = [];
// Keep data aliasing within each original module, but pack the three disjoint
// regions together. Only the AI and effect dispatch tables contain callbacks.
const relocate = (a: number) =>
  a >= 0x21d0000
    ? a - 0x21d0000 + 0x80000
    : a >= 0x2150000
      ? a - 0x2150000 + 0x60000
      : a - 0x20e0000 + 0x20000;
for (const m of modules) {
  for (const s of m.symbols)
    if (usedData.has(s.name) && s.kind !== "function") symbols.set(s.name, relocate(s.addr));
  for (const p of m.pointers) {
    if (
      p.isCall ||
      !((p.from >= 0x20f10b0 && p.from < 0x20f10f0) || (p.from >= 0x21ff000 && p.from < 0x2200100))
    )
      continue;
    const target = m.symbols.find((s) => s.kind === "function" && s.addr === (p.to & ~1));
    if (!target) continue;
    const f = funcs.get(target.name);
    if (!f) throw Error(target.name);
    let index = callbacks.get(target.name);
    if (index === undefined) {
      index = functions.push({ name: target.name, sig: f.sig }) - 1;
      callbacks.set(target.name, index);
    }
    slots.push(relocate(p.from), index);
  }
}
for (const name of usedData) {
  const a = name.match(/^data_(?:ov\d+_)?([0-9a-f]{8})$/)?.[1];
  if (a && !symbols.has(name)) symbols.set(name, relocate(Number.parseInt(a, 16)));
}
// The standalone turn has no suspended players or host. The latter must
// never be dereferenced (left uninitialized for the probe).
symbols.set("suspendedHeroes", 0xb0200);
symbols.set("gHost", 0xb0300);
for (const n of usedData) if (!symbols.has(n) && !dataDefs.has(n)) throw Error(`Missing data ${n}`);
const tables = join(out, "tables.o");
writeFileSync(
  tables,
  writeDsObject({
    base: 0x20000,
    size: 0xa0000,
    symbols: Array.from(symbols, ([name, addr]) => ({ name, addr })),
    functions,
  }),
);
const file = join(out, "rules.wasm");
const entry = [
  "_Z23CalculatePhysicalDamageiiP6Random",
  "_Z19GetAttackBaseDamagePiiiS_S_",
  "__wasm_call_ctors",
  "CalculatePartyMemberStats_02083e28",
  "ds_functions",
  "ProcessCombatTurn",
  "EndBattleRound_ov000_0215e6e8",
  "ResetBattleActions_ov000_0215d090",
  "GetActionTables_020797dc",
  "_ZN9GameState11GetInstanceEv",
  "_Z12SeedRandom32P6Randomjj",
  "InitModifiableCombatStats_020891cc",
  "FindMonsterData_0206f4f0",
  "FindMonsterBattleData_02070fd0",
  "func_ov000_0215d414",
  "func_ov000_0215ed8c",
  "_Z11GetBTRandomv",
  "_Z10NextRandomP6Random",
];
function run(tool: string, args: string[]) {
  const r = spawnSync(join(process.env.LLVM_BIN ?? "", tool), args, { encoding: "utf8" });
  if (r.error || r.status !== 0) throw r.error ?? Error(r.stderr);
  if (r.stderr) console.warn(r.stderr);
}
run("wasm-ld", [
  "--no-entry",
  "--allow-undefined",
  "--stack-first",
  "-z",
  "stack-size=65536",
  "--initial-memory=1572864",
  ...entry.map((name) => `--export=${name}`),
  tables,
  join(out, "adapters.o"),
  ...objects.values(),
  "-o",
  file,
]);
run("wasm-opt", [
  file,
  "-g",
  "--enable-bulk-memory",
  "--enable-sign-ext",
  "--enable-nontrapping-float-to-int",
  "--enable-mutable-globals",
  "--fpcast-emu",
  "-o",
  file,
]);
const code = new WebAssembly.Module(readFileSync(file));
const allowed = new Set([
  "_ZN10StringListC1Ev",
  "_ZN13SafeAllocator21ResetAllocatorPointerEv",
  "_ZN14AllocatorUnion4FreeEPv",
  "_ZN8Object3D10InitializeEv",
  "_ZN8Object3D10EnableFlagEi",
  "_ZN8Object3D9SetRadiusEi",
  "_ZN8Object3D9SetHeightEi",
  "_ZN10AlphaTween5ResetEv",
  "LoadItemContextItemTable_0207d6dc",
  "_ZNK13SafeAllocator18GetSignedAllocatorEv",
  "_ZN13SafeAllocator7DestroyEv",
  "GetPanelItem_ov000_02171b9c",
  "_ZN13SafeAllocator8AllocateEj",
  "_ZN13SafeAllocator4FreeEPv",
  "GetBattleScene_ov000_02160130",
  "GetBattleUI_ov000_02160f08",
  "SetPartyMemberPanelMP_ov000_02176150",
  "SetMotion_02033b88",
  "_ZN8Object3D10SetField06Et",
  "_ZN8Object3D10MakeHiddenEv",
  "_ZNK8Object3D9GetHeightEv",
  "_ZNK8Object3D9GetRadiusEv",
  "FindEnemyModel_ov000_02162d88",
  "ResetItemContext_0207cbe8",
  "SendPartyMemberEquippedItems_ov017_021c3fb4",
  "FindPartyMemberPanel_ov024_021f69b4",
  "CountPanelAbilities_ov000_021719c0",
  "UpdatePanelUsableAbilities_ov000_0217c32c",
  "func_ov000_0217c4e8",
  "GetPanelAbility_ov000_0217199c",
  "CountPanelSpells_ov000_02171698",
  "GetPanelSpell_ov000_02171674",
  "CountPanelItems_ov000_02171bc0",
  "host_map_row",
  "host_copy",
]);
for (const { module, name } of WebAssembly.Module.imports(code))
  if (module !== "env" || !allowed.has(name)) throw Error(`Unexpected rules import ${module}.${name}`);
writeFileSync(join(out, "rules.json"), JSON.stringify(slots));

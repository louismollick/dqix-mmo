export const entry = [
  "PickBattleEncounterMonsters_0209afd4",
  "func_0209b448",
  "RollFleeSuccess_ov000_0215f7a8",
  "func_ov000_0215fb54",
  // Export explicitly to keep wasm-ld from running UI constructors on entry.
  "__wasm_call_ctors",
  // Keep the original symbol names for the comparison kit's draw callers.
  "_Z23CalculatePhysicalDamageiiP6Random",
  "_Z19GetAttackBaseDamagePiiiS_S_",
  "CalculatePartyMemberStats_02083e28",
  "_Z19ApplyCombatantBuffsii",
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
] as const;

// Relocate the three read-only regions without changing offsets between aliases.
// The second column is the first source address, the last is its scratch address.
export const regions = [
  ["main", 0x20e0000, 0x20f2e60, 0x20000],
  ["ov000", 0x2182000, 0x2184220, 0x92000],
  ["ov024", 0x21fe000, 0x2200140, 0xae000],
] as const;

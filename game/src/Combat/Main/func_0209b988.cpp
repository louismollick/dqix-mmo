#include <globaldefs.h>

struct Struct_0209ad40 { unsigned int monsterIdCountsAndKindWeights_0_; unsigned short eventBattleIdAndChance_4_; };
struct Struct_0209b988 { unsigned int monsterIdCountsAndKindWeights_0_; unsigned short eventBattleIdAndChance_4_; unsigned short unknown_6_; };
struct Struct_0209ad40_2 { unsigned int unknown_0_; struct Struct_0209b988 fieldMonsters_4_[9]; };

// USA: SetBattleEncounterFieldMonster_0209b988
extern "C" ARM void SetBattleEncounterFieldMonster_0209b988(struct Struct_0209ad40_2 *groups, int groupIndex, int entryIndex, struct Struct_0209ad40 *entry) {
    groups[groupIndex].fieldMonsters_4_[entryIndex].monsterIdCountsAndKindWeights_0_ = entry->monsterIdCountsAndKindWeights_0_;
    groups[groupIndex].fieldMonsters_4_[entryIndex].eventBattleIdAndChance_4_ = entry->eventBattleIdAndChance_4_;
}

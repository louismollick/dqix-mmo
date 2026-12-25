#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8 { int unknown_0_; int unknown_4_; };

struct Struct_0209ad40;
struct Struct_0209ad40_2;
extern "C" void SetBattleEncounterFieldMonster_0209b988(struct Struct_0209ad40_2 *groups, int groupIndex, int entryIndex,
                       struct Struct_0209ad40 *entry);

struct Struct_0209ad40_3;
extern "C" struct Struct_0209ad40_3* GetBattleEncounterGroupByIndex_0209b9c0(struct Struct_0209ad40_3* groups, int index);

struct Struct_0209ad40_4 {
    unsigned int monsterIdCountsAndKindWeights_0_;
    struct {
        unsigned short unknown_0_0_ : 8;
        unsigned short unknown_1_0_ : 8;
    } eventBattleIdAndChance_4_;
};

extern void* gBattleEncounterScriptContext_02109bac;

// USA: RunAddBattleEncounterFieldMonsterCommand_0209ad40
extern "C" ARM int RunAddBattleEncounterFieldMonsterCommand_0209ad40(struct Struct_0201c1c8* params) {
    char* context = (char*)gBattleEncounterScriptContext_02109bac;
    if (*(int*)(context + 0x8) == 0) return 1;

    char* battleEncounterGroups = *(char**)(context + 0x0);
    int groupIndex = *(int*)(battleEncounterGroups + 0x1c8);
    int entryIndex = *(int*)(battleEncounterGroups + 0x1cc);

    struct Struct_0209ad40_4 entry;
    entry.monsterIdCountsAndKindWeights_0_ = (unsigned int)((Script::Parameter*)params)->ToInt();
    int eventBattleIdAndChance = ((Script::Parameter*)&params[1])->ToInt();

    entry.eventBattleIdAndChance_4_.unknown_0_0_ = (unsigned char)eventBattleIdAndChance;
    entry.eventBattleIdAndChance_4_.unknown_1_0_ = (unsigned char)(eventBattleIdAndChance >> 8);

    battleEncounterGroups = *(char**)((char*)gBattleEncounterScriptContext_02109bac + 0x0);
    SetBattleEncounterFieldMonster_0209b988((struct Struct_0209ad40_2*)battleEncounterGroups, groupIndex, entryIndex, (struct Struct_0209ad40*)&entry);

    *(int*)(*(char**)((char*)gBattleEncounterScriptContext_02109bac + 0x0) + 0x1cc) = entryIndex + 1;

    battleEncounterGroups = *(char**)((char*)gBattleEncounterScriptContext_02109bac + 0x0);
    struct Struct_0209ad40_3* group = GetBattleEncounterGroupByIndex_0209b9c0((struct Struct_0209ad40_3*)battleEncounterGroups, groupIndex);
    if (group != 0) {
        unsigned char* fieldMonsterCount = (unsigned char*)group + 2;
        *fieldMonsterCount = *fieldMonsterCount + 1;
    }
    return 1;
}

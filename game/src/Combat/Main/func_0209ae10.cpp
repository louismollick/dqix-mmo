#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8 { int unknown_0_; int unknown_4_; };

struct Struct_0209ad40_3;
extern "C" Struct_0209ad40_3* GetBattleEncounterGroupByIndex_0209b9c0(Struct_0209ad40_3* groups, int index);

struct Struct_0209ae10;
extern "C" void SetBattleEncounterExtraMonster_0209b9a8(Struct_0209ae10* groups, int groupIndex, int entryIndex, unsigned int* entry);

extern void* gBattleEncounterScriptContext_02109bac;

// USA: RunAddBattleEncounterExtraMonsterCommand_0209ae10
extern "C" ARM int RunAddBattleEncounterExtraMonsterCommand_0209ae10(struct Struct_0201c1c8* params) {
    char* context = (char*)gBattleEncounterScriptContext_02109bac;
    if (*(int*)(context + 0x8) == 0) return 1;

    char* battleEncounterGroups = *(char**)(context + 0x0);
    int groupIndex = *(int*)(battleEncounterGroups + 0x1c8);
    int entryIndex = *(int*)(battleEncounterGroups + 0x1d0);

    unsigned int entry = (unsigned int)((Script::Parameter*)params)->ToInt();

    battleEncounterGroups = *(char**)((char*)gBattleEncounterScriptContext_02109bac + 0x0);
    SetBattleEncounterExtraMonster_0209b9a8((Struct_0209ae10*)battleEncounterGroups, groupIndex, entryIndex, &entry);

    *(int*)(*(char**)(char*)gBattleEncounterScriptContext_02109bac + 0x1d0) = entryIndex + 1;

    battleEncounterGroups = *(char**)((char*)gBattleEncounterScriptContext_02109bac + 0x0);
    struct Struct_0209ad40_3* group = GetBattleEncounterGroupByIndex_0209b9c0((Struct_0209ad40_3*)battleEncounterGroups, groupIndex);
    if (group != 0) {
        unsigned char* extraMonsterCount = (unsigned char*)group + 3;
        *extraMonsterCount = *extraMonsterCount + 1;
    }
    return 1;
}

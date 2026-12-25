#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8;

struct FieldEncounterGroup_02073ec4_3;
struct FieldEncounterGroupList_02073ec4_2;
extern "C" struct FieldEncounterGroup_02073ec4_3* FindFieldEncounterGroup_0209bd94(struct FieldEncounterGroupList_02073ec4_2* groups, int groupId);

struct Struct_0201c1c8_3 {
    unsigned char unknown_0_[0x4c];
};

struct Struct_0209ae9c {
    struct Struct_0201c1c8_3 unknown_0_[6];
    int lastGroupIndex_1c8_;
    int fieldMonsterEntryCount_1cc_;
    int extraMonsterEntryCount_1d0_;
};

struct Struct_0209ae9c_2 {
    struct Struct_0209ae9c* pBattleEncounterGroups_0_;
    struct FieldEncounterGroupList_02073ec4_2* pFieldEncounterGroups_4_;
    int isCollecting_8_;
};
extern struct Struct_0209ae9c_2* gBattleEncounterScriptContext_02109bac;

// USA: RunAddBattleEncounterGroupCommand_0209ae9c
extern "C" ARM int RunAddBattleEncounterGroupCommand_0209ae9c(struct Struct_0201c1c8* params) {
    gBattleEncounterScriptContext_02109bac->isCollecting_8_ = 0;

    int groupId = ((Script::Parameter*)params)->ToInt();
    if (FindFieldEncounterGroup_0209bd94(gBattleEncounterScriptContext_02109bac->pFieldEncounterGroups_4_, groupId) == NULL) {
        return 1;
    }

    struct Struct_0209ae9c* battleEncounterGroups = gBattleEncounterScriptContext_02109bac->pBattleEncounterGroups_0_;
    int groupIndex = ++battleEncounterGroups->lastGroupIndex_1c8_;
    gBattleEncounterScriptContext_02109bac->pBattleEncounterGroups_0_->fieldMonsterEntryCount_1cc_ = 0;
    gBattleEncounterScriptContext_02109bac->pBattleEncounterGroups_0_->extraMonsterEntryCount_1d0_ = 0;
    *(short*)((char*)gBattleEncounterScriptContext_02109bac->pBattleEncounterGroups_0_ + groupIndex * 0x4c) = (short)groupId;
    gBattleEncounterScriptContext_02109bac->isCollecting_8_ = 1;
    return 1;
}

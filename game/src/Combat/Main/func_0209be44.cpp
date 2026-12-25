#include <globaldefs.h>

struct FieldEncounterGroupList_02073ec4_2;
struct Struct_0209ba70 { unsigned short packedMonsterId_0_; short scale_2_; };
struct Struct_0209be44 {
    unsigned short unknown_0_;
    unsigned short monsterEntryCount_2_;
    int unknown_4_;
    struct Struct_0209ba70 monsters_8_[6];
};
extern "C" struct Struct_0209be44* FindFieldEncounterGroup_0209bd94(struct FieldEncounterGroupList_02073ec4_2*, int);

// USA: AppendFieldEncounterMonster_0209be44
extern "C" ARM void AppendFieldEncounterMonster_0209be44(struct FieldEncounterGroupList_02073ec4_2* groups, int groupId, struct Struct_0209ba70* monster) {
    struct Struct_0209be44* group = FindFieldEncounterGroup_0209bd94(groups, groupId);
    struct Struct_0209ba70* monsters;
    struct Struct_0209ba70* slot;
    int monsterEntryCount;
    if (group == NULL) return;
    monsterEntryCount = group->monsterEntryCount_2_;
    monsters = group->monsters_8_;
    group->monsterEntryCount_2_ = monsterEntryCount + 1;
    slot = &monsters[monsterEntryCount];
    slot->packedMonsterId_0_ = monster->packedMonsterId_0_;
    slot->scale_2_ = monster->scale_2_;
}

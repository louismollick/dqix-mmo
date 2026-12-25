#include <globaldefs.h>

struct FieldEncounterGroupList_02073ec4_2;
struct Struct_0209be84_2 {
    unsigned short monsterId_0_0_ : 12;
    unsigned short unknown_1_4_ : 4;
    short scale_2_;
};
struct Struct_0209be84 {
    unsigned short unknown_0_;
    unsigned short monsterEntryCount_2_;
    int unknown_4_;
    struct Struct_0209be84_2 monsters_8_[6];
};
extern "C" struct Struct_0209be84* FindFieldEncounterGroup_0209bd94(struct FieldEncounterGroupList_02073ec4_2*, int);

#pragma optimize_for_size off

// USA: FindFieldEncounterMonster_0209be84
extern "C" ARM struct Struct_0209be84_2* FindFieldEncounterMonster_0209be84(struct FieldEncounterGroupList_02073ec4_2* groups, unsigned int monsterId, int groupId) {
    struct Struct_0209be84* group = FindFieldEncounterGroup_0209bd94(groups, groupId);
    int i;
    if (group != NULL) {
        for (i = 0; i < group->monsterEntryCount_2_; i++) {
            if (group->monsters_8_[i].monsterId_0_0_ == monsterId) {
                return &group->monsters_8_[i];
            }
        }
    }
    return NULL;
}

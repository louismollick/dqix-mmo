#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02032370 func_02031ea8
#endif

struct Struct_0209bd80;
struct Struct_02073ec4;
extern "C" struct Struct_0209bd80* GetFieldEncounterGroupByIndex_0209bd80(struct Struct_02073ec4* groups, int index);

extern "C" int GetFieldEncounterGroupCount_0209bd38(char* groups);


extern "C" int func_02032370(int arg0);

struct FieldEncounterGroupList_02073ec4_2;
struct FieldEncounterGroup_02073ec4_3;
extern "C" struct FieldEncounterGroup_02073ec4_3* FindFieldEncounterGroup_0209bd94(struct FieldEncounterGroupList_02073ec4_2* groups, int groupId);

struct Struct_02073ec4_4 {
    unsigned short groupId_0_;
    unsigned short unknown_2_;
    unsigned int timeOfDayRule_4_0_ : 3;
    unsigned int unknown_4_3_ : 10;
    unsigned int areaMask_5_5_ : 8;
    unsigned int unknown_6_5_ : 11;
    unsigned char unknown_8_[0x20 - 8];
};

// USA: PickFieldEncounterGroup_02073ec4
extern "C" ARM struct FieldEncounterGroup_02073ec4_3* PickFieldEncounterGroup_02073ec4(int areaMask, void* groups) {
    GameState* gameState = GameState::GetInstance();
    int matchingGroupIds[6];
    int groupIds[6];
    int matchingCount = 0;
    int groupCount = 0;
    int i;

    for (i = 0; i < GetFieldEncounterGroupCount_0209bd38((char*)groups); i++) {
        struct Struct_02073ec4_4* group = (struct Struct_02073ec4_4*)GetFieldEncounterGroupByIndex_0209bd80((struct Struct_02073ec4*)groups, i);
        if (!group) continue;

        if (group->timeOfDayRule_4_0_ == 0 && gameState->GetTimeOfDay() == 0) continue;
        if (group->timeOfDayRule_4_0_ == 1 && gameState->GetTimeOfDay() != 0) continue;

        {
            int groupAreaMask = group->areaMask_5_5_;
            int groupId = group->groupId_0_;
            groupIds[groupCount++] = groupId;
            if (groupAreaMask != 0 && (groupAreaMask & areaMask) == 0) continue;
            matchingGroupIds[matchingCount++] = groupId;
        }
    }

    if (matchingCount == 0) {
        int pickedGroupId;
        if (groupCount == 0) return NULL;
        pickedGroupId = groupIds[func_02032370(groupCount)];
        return FindFieldEncounterGroup_0209bd94((struct FieldEncounterGroupList_02073ec4_2*)groups, pickedGroupId);
    } else {
        int pickedMatchingGroupId = matchingGroupIds[func_02032370(matchingCount)];
        return FindFieldEncounterGroup_0209bd94((struct FieldEncounterGroupList_02073ec4_2*)groups, pickedMatchingGroupId);
    }
}

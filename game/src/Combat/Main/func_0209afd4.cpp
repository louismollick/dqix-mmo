#include <globaldefs.h>
#include "Util/Random.h"


struct Struct_0209afd4_3 {
    unsigned int unknown_0_0_ : 12;
    unsigned int minCount_1_4_ : 3;
    unsigned int maxCount_1_7_ : 3;
    unsigned int oneKindWeight_2_2_ : 3;
    unsigned int twoKindsWeight_2_5_ : 3;
    unsigned int threeKindsWeight_3_0_ : 3;
    unsigned int unknown_3_3_ : 5;
    int unknown_4_;
};

struct Struct_0209afd4_4 {
    unsigned int monsterId_0_0_ : 12;
    unsigned int weight_1_4_ : 3;
    unsigned int minCount_1_7_ : 3;
    unsigned int maxCount_2_2_ : 3;
    unsigned int unknown_2_5_ : 11;
};

struct Struct_0209afd4_5 {
    unsigned short groupId_0_;
    unsigned short unknown_2_;
    struct Struct_0209afd4_3 unknown_4_[6];
    struct Struct_0209afd4_4 extraMonsters_34_[6];
};

struct Struct_0209afd4_6;

struct FieldEncounterGroup_02073ec4_3 {
    unsigned short groupId_0_;
    unsigned short unknown_2_;
    unsigned int unknown_4_0_ : 10;
    unsigned int maxMonsterCount_5_2_ : 3;
    unsigned int unknown_5_5_ : 19;
    unsigned char unknown_8_[0x18];
};

struct FieldEncounterGroupList_02073ec4_2 {
    struct FieldEncounterGroup_02073ec4_3 unknown_0_[6];
    int groupCount_c0_;
};

struct Struct_0209afd4 {
#if defined(jpn)
    unsigned char unknown_0_[0x5c];
#else
    unsigned char unknown1_0_[0x60];
#endif
    struct FieldEncounterGroupList_02073ec4_2 fieldEncounterGroups_60_;
};

struct Struct_0209afd4_2 {
    short monsterIds_0_[3];
    short monsterCounts_6_[3];
};

struct Struct_020e8e2c {
    int slotOrders_0_[6][3];
};

extern "C" struct Struct_0209afd4_3* FindBattleEncounterFieldMonster_0209b8d4(struct Struct_0209afd4_6* groups, int monsterId, int groupId, int* outGroupIndex);
extern "C" struct Struct_0209afd4_5* FindBattleEncounterGroup_0209b9e4(struct Struct_0209afd4_5* groups, int groupId);
extern "C" struct FieldEncounterGroup_02073ec4_3* FindFieldEncounterGroup_0209bd94(struct FieldEncounterGroupList_02073ec4_2* groups, int groupId);

extern struct Struct_020e8e2c gEncounterMonsterSlotOrders_020e8e2c;

// USA: PickBattleEncounterMonsters_0209afd4
extern "C" ARM void PickBattleEncounterMonsters_0209afd4(struct Struct_0209afd4_5* battleEncounterGroups, int monsterId, int groupId, int monsterGroupId, struct Struct_0209afd4_2* pickedMonsters, struct Struct_0209afd4* activeZone) {
    struct Random* random;
    struct Struct_0209afd4_3* monsterEntry;
    struct Struct_0209afd4_5* group;
    struct Struct_0209afd4_4* extraMonster;
    struct FieldEncounterGroup_02073ec4_3* fieldGroup;
    int groupIndex;
    int kindCount;
    int roll;
    int weightSum;
    int weightIndex;
    int reweighIndex;
    int pickIndex;
    int repickIndex;
    int maxMonsterCount;
    int excessCount;
    int reduceStep;
    int previousCount;
    int kindIndex;

    random = GetBTRandom();
    pickedMonsters->monsterIds_0_[0] = monsterId;
    groupIndex = 0;
    monsterEntry = FindBattleEncounterFieldMonster_0209b8d4((struct Struct_0209afd4_6*)battleEncounterGroups, monsterId, monsterGroupId, &groupIndex);
    kindCount = 1;
    if ((unsigned short)(short)(monsterId - 0x26) <= 2) {
        pickedMonsters->monsterCounts_6_[0] = 1;
    } else if (monsterEntry == NULL) {
        pickedMonsters->monsterCounts_6_[0] = 1;
    } else {
        pickedMonsters->monsterCounts_6_[0] = NextRandomMax(random, monsterEntry->maxCount_1_7_ - monsterEntry->minCount_1_4_ + 1) + monsterEntry->minCount_1_4_;
        roll = NextRandomMax(random, monsterEntry->oneKindWeight_2_2_ + monsterEntry->twoKindsWeight_2_5_ + monsterEntry->threeKindsWeight_3_0_) + 1;
        if (roll <= monsterEntry->oneKindWeight_2_2_) {
            kindCount = 1;
        } else if (roll <= monsterEntry->oneKindWeight_2_2_ + monsterEntry->twoKindsWeight_2_5_) {
            kindCount = 2;
        } else if (roll <= monsterEntry->oneKindWeight_2_2_ + monsterEntry->twoKindsWeight_2_5_ + monsterEntry->threeKindsWeight_3_0_) {
            kindCount = 3;
        }
        if (kindCount != 1) {
            group = FindBattleEncounterGroup_0209b9e4(battleEncounterGroups, groupId);
            weightSum = 0;
            for (weightIndex = 0; weightIndex < 6; weightIndex++) {
                extraMonster = &group->extraMonsters_34_[weightIndex];
                weightSum += extraMonster->weight_1_4_;
            }
            if (weightSum == 0) {
                kindCount = 1;
            } else {
                roll = NextRandomMax(random, weightSum) + 1;
                weightSum = 0;
                for (pickIndex = 0; pickIndex < 6; pickIndex++) {
                    extraMonster = &group->extraMonsters_34_[pickIndex];
                    weightSum += extraMonster->weight_1_4_;
                    if (roll <= weightSum) {
                        break;
                    }
                }
                pickedMonsters->monsterIds_0_[1] = extraMonster->monsterId_0_0_;
                pickedMonsters->monsterCounts_6_[1] = NextRandomMax(random, extraMonster->maxCount_2_2_ - extraMonster->minCount_1_7_ + 1) + extraMonster->minCount_1_7_;
                if (kindCount != 2) {
                    weightSum = 0;
                    for (reweighIndex = 0; reweighIndex < 6; reweighIndex++) {
                        extraMonster = &group->extraMonsters_34_[reweighIndex];
                        weightSum += extraMonster->weight_1_4_;
                    }
                    roll = NextRandomMax(random, weightSum) + 1;
                    weightSum = 0;
                    for (repickIndex = 0; repickIndex < 6; repickIndex++) {
                        extraMonster = &group->extraMonsters_34_[repickIndex];
                        weightSum += extraMonster->weight_1_4_;
                        if (roll <= weightSum) {
                            break;
                        }
                    }
                    pickedMonsters->monsterIds_0_[2] = extraMonster->monsterId_0_0_;
                    pickedMonsters->monsterCounts_6_[2] = NextRandomMax(random, extraMonster->maxCount_2_2_ - extraMonster->minCount_1_7_ + 1) + extraMonster->minCount_1_7_;
                }
            }
        }
    }

    fieldGroup = FindFieldEncounterGroup_0209bd94(&activeZone->fieldEncounterGroups_60_, groupId);
    if (fieldGroup != NULL) {
        maxMonsterCount = fieldGroup->maxMonsterCount_5_2_;
    } else {
        maxMonsterCount = 5;
    }
    excessCount = pickedMonsters->monsterCounts_6_[0] + pickedMonsters->monsterCounts_6_[1] + pickedMonsters->monsterCounts_6_[2] - maxMonsterCount;
    if (excessCount > 0) {
        reduceStep = excessCount / 3;
        if (reduceStep == 0) {
            reduceStep = 1;
        }
        kindIndex = 0;
        while (excessCount > 0) {
            previousCount = pickedMonsters->monsterCounts_6_[kindIndex];
            pickedMonsters->monsterCounts_6_[kindIndex] -= reduceStep;
            if (pickedMonsters->monsterCounts_6_[kindIndex] < 0) {
                pickedMonsters->monsterCounts_6_[kindIndex] = 0;
            }
            if (kindIndex == 0 && pickedMonsters->monsterCounts_6_[kindIndex] == 0) {
                pickedMonsters->monsterCounts_6_[kindIndex] = 1;
            }
            excessCount -= previousCount - pickedMonsters->monsterCounts_6_[kindIndex];
            kindIndex++;
            if (kindIndex >= 3) {
                kindIndex = 0;
            }
        }
    }

    if (kindCount == 2) {
        if (NextRandomMax(random, 2) != 0) {
            short savedId = pickedMonsters->monsterIds_0_[0];
            short savedCount = pickedMonsters->monsterCounts_6_[0];
            pickedMonsters->monsterIds_0_[0] = pickedMonsters->monsterIds_0_[1];
            pickedMonsters->monsterCounts_6_[0] = pickedMonsters->monsterCounts_6_[1];
            pickedMonsters->monsterIds_0_[1] = savedId;
            pickedMonsters->monsterCounts_6_[1] = savedCount;
        }
    } else if (kindCount == 3) {
        struct Struct_020e8e2c slotOrders = gEncounterMonsterSlotOrders_020e8e2c;
        struct Struct_0209afd4_2 original;
        int orderIndex = NextRandomMax(random, 6);
        original = *pickedMonsters;
        pickedMonsters->monsterIds_0_[slotOrders.slotOrders_0_[orderIndex][0]] = original.monsterIds_0_[0];
        pickedMonsters->monsterCounts_6_[slotOrders.slotOrders_0_[orderIndex][0]] = original.monsterCounts_6_[0];
        pickedMonsters->monsterIds_0_[slotOrders.slotOrders_0_[orderIndex][1]] = original.monsterIds_0_[1];
        pickedMonsters->monsterCounts_6_[slotOrders.slotOrders_0_[orderIndex][1]] = original.monsterCounts_6_[1];
        pickedMonsters->monsterIds_0_[slotOrders.slotOrders_0_[orderIndex][2]] = original.monsterIds_0_[2];
        pickedMonsters->monsterCounts_6_[slotOrders.slotOrders_0_[orderIndex][2]] = original.monsterCounts_6_[2];
    }
}

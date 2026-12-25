#include <globaldefs.h>

struct Struct_0201a300_5;
struct BattleEncounterGroupList_020287b4_2;
struct FieldMonsterList_020287b4_4;

extern "C" ARM void ResetNodeGraph_020280b0(struct Struct_0201a300_5* graph);
extern "C" ARM void ClearZoneMonsterIds_0209bffc(void* monsterIds);
extern "C" ARM void ClearFieldEncounterGroups_0209bc84(void* groups);
extern "C" ARM void ResetBattleEncounterGroups_0209af34(struct BattleEncounterGroupList_020287b4_2* groups);
extern "C" void* ClearMonsterTable_0206efc4(void* monsterTable);
extern "C" ARM void ResetFieldMonsterList_0206ee60(struct FieldMonsterList_020287b4_4* fieldMonsterList);
extern "C" ARM void ClearMonsterBattleDataOverrides_020a8e88(void* overrides);

struct Struct_020287b4 {
    unsigned short slotIndex_0_0_ : 2;
    unsigned short isInUse_0_2_ : 1;
    unsigned short unknown_0_3_ : 1;
    unsigned short unknown_0_4_ : 12;
};

struct ActiveZone_020287b4_3 {
    unsigned short zoneId_0_;
    struct Struct_020287b4 unknown_2_;
    unsigned short openDoorMask_4_;
    unsigned short unknown_6_;
    int unknown_8_;
    unsigned char unknown_c_;
    signed char unknown_d_;
    unsigned short unknown_e_;
    int monsterAllocator_10_;
#if !defined(jpn)
    int unknown_14_;
#endif
    unsigned char nodeGraph_18_[0x2c];
    unsigned short monsterIds_44_;
    unsigned char unknown_46_[0x1a];
    unsigned char fieldEncounterGroups_60_[0xc0];
    unsigned char unknown_120_[4];
    unsigned char battleEncounterGroups_124_[0x1d4];
    unsigned char monsterTable_2f8_[0xc];
    unsigned char fieldMonsterList_304_[5];
    unsigned char unknown_309_[3];
    unsigned char monsterBattleDataOverrides_30c_[0xc];
};

// USA: ResetActiveZones_020287b4
extern "C" ARM void ResetActiveZones_020287b4(struct ActiveZone_020287b4_3* zones) {
    int i;
    struct ActiveZone_020287b4_3* activeZone;

    for (i = 0; i < 4; i++) {
        activeZone = &zones[i];
        activeZone->unknown_2_.isInUse_0_2_ = 0;
        activeZone->unknown_2_.unknown_0_3_ = 0;
        activeZone->unknown_2_.slotIndex_0_0_ = 0;
        zones[i].zoneId_0_ = 0;
        activeZone->monsterAllocator_10_ = 0;
#if !defined(jpn)
        activeZone->unknown_14_ = 0;
#endif
        activeZone->unknown_8_ = 0;
        activeZone->unknown_6_ = 0;
        activeZone->unknown_c_ = 0;
        activeZone->unknown_2_.unknown_0_4_ = 0;
        activeZone->openDoorMask_4_ = 0;
        activeZone->unknown_d_ = -1;
        ResetNodeGraph_020280b0((struct Struct_0201a300_5*)activeZone->nodeGraph_18_);
        ClearZoneMonsterIds_0209bffc((void*)&activeZone->monsterIds_44_);
        ClearFieldEncounterGroups_0209bc84(activeZone->fieldEncounterGroups_60_);
        ResetBattleEncounterGroups_0209af34((struct BattleEncounterGroupList_020287b4_2*)activeZone->battleEncounterGroups_124_);
        ClearMonsterTable_0206efc4(activeZone->monsterTable_2f8_);
        ResetFieldMonsterList_0206ee60((struct FieldMonsterList_020287b4_4*)activeZone->fieldMonsterList_304_);
        ClearMonsterBattleDataOverrides_020a8e88(activeZone->monsterBattleDataOverrides_30c_);
        activeZone->unknown_2_.slotIndex_0_0_ = i;
    }
}

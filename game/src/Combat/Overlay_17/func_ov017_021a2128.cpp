#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct ActiveZone_020fdd44;
struct FieldEncounterGroupList_02073ec4_2;
struct Struct_0206f01c_2;
struct NodeGraph_020283fc;
struct Struct_02072adc;
struct Struct_02033834;
struct Struct_020795e8;
struct Struct_020795e8_2;
struct Struct_02076cc4;
struct Struct_ov017_021a2128_3 { char unknown_0_[0xc]; short radius_c_; short height_e_; };
struct Struct_ov017_021a2128_4 {
    short unknown_0_;
    unsigned short slotIndex_2_0_ : 2;
    unsigned short unknown_2_2_ : 14;
    short unknown_4_;
    unsigned short spawnCount_6_;
#if defined(jpn)
    char unknown_8_[0xc];
#else
    char unknown1_8_[0x10];
#endif
    char nodeGraph_18_[0x48];
    char fieldEncounterGroups_60_[0x298];
    char monsterTable_2f8_[0xc];
    char fieldMonsterList_304_[0xc];
};
struct Struct_ov017_021a2128_5 {
    Object3D obj3D_0_;
    char unknown_ac_[0xc];
    short nodeIndex_b8_;
    char unknown_ba_[0xaa];
    short targetNodeId_164_;
    short unknown_166_;
    short encounterGroupId_168_;
    short id_16a_;
    char unknown_16c_[0x11];
    unsigned char monsterFlags_17d_;
    char unknown_17e_[2];
    Struct_ov017_021a2128_3* pMonsterData_180_;
    void* pFieldMonsterData_184_;
};
#if defined(jpn)
struct Struct_ov017_021a2128 { char unknown_0_[0x2fe0]; int alertMarkSprite_31f0_; };
#else
struct Struct_ov017_021a2128 { char unknown_0_[0x31f0]; int alertMarkSprite_31f0_; };
#endif
extern "C" ActiveZone_020fdd44* GetActiveZones_02027ca4();
extern "C" Struct_ov017_021a2128_4* FindActiveZone_02028bd0(ActiveZone_020fdd44*, int);
extern "C" Struct_ov017_021a2128_3* FindMonsterData_0206f4f0(Struct_0206f01c_2*, int);
extern "C" void* FindFieldMonsterData_0206ef18(void*, int);
extern "C" int FindFreeFieldMonsterObjectIndex_ov017_021a20c0(int, int, int);
extern "C" unsigned short* GetZone3D_02012fe4();
extern "C" int* func_0202ae18();
extern "C" void InitFieldMonster_02076a8c(void*);
extern "C" Struct_02072adc* FindMonsterModelTemplate_ov017_021a2738(void*, int);
extern "C" void CloneMonsterModelTemplate_02072adc(Struct_02072adc*, Struct_02072adc*);
struct Struct_ov017_021a2128_2 { short unknown_0_; short scale_2_; };
extern "C" Struct_ov017_021a2128_2* FindFieldEncounterMonster_0209be84(FieldEncounterGroupList_02073ec4_2*, unsigned int, int);
extern "C" int GetGroundHeight_02018fbc(void*, Vector3fix*);
extern "C" int FindNodeGraphNodeIndex_020283fc(NodeGraph_020283fc*, int);
extern "C" void SetFacingInstantly_02033874(Struct_02033834*, int);
extern "C" void func_020795e8(Struct_020795e8*, Struct_020795e8_2*);
extern "C" void SetFieldMonsterState_02076ccc(void*, int);
extern "C" void func_02076cc4(Struct_02076cc4*, int);
extern "C" int AllocateFieldMonsterId_ov017_021a1944();
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" void func_ov017_021c8f3c(int, int);

// USA: SpawnFieldMonster_ov017_021a2128
extern "C" ARM int SpawnFieldMonster_ov017_021a2128(Struct_ov017_021a2128* gameResources, unsigned short zoneId, int monsterId, int encounterGroupId, const Vector3fix* spawnPosition, int angle, unsigned short nodeId, unsigned char monsterFlags) {
    Struct_ov017_021a2128_4* activeZone = FindActiveZone_02028bd0(GetActiveZones_02027ca4(), zoneId);
    if (!activeZone) return 0;
    Struct_ov017_021a2128_3* monsterData = FindMonsterData_0206f4f0((Struct_0206f01c_2*)activeZone->monsterTable_2f8_, (short)monsterId);
    void* fieldMonsterData = FindFieldMonsterData_0206ef18(activeZone->fieldMonsterList_304_, (short)monsterId);
    if (!monsterData) return 0;
    if (!fieldMonsterData) return 0;
    GameState* gameState = GameState::GetInstance();
    unsigned short* zone = GetZone3D_02012fe4();
    int* wireless = func_0202ae18();
    int objectIndex = FindFreeFieldMonsterObjectIndex_ov017_021a20c0((int)gameResources, activeZone->slotIndex_2_0_, 12);
    if (objectIndex < 0) return 0;
    Struct_ov017_021a2128_5* monster = (Struct_ov017_021a2128_5*)gameState->GetMaybeFieldMonsterByIndex(objectIndex);
    if (!monster) return 0;
    InitFieldMonster_02076a8c(monster);
    Struct_02072adc* modelTemplate = FindMonsterModelTemplate_ov017_021a2738(gameResources, monsterId);
    if (zoneId == *zone && modelTemplate) CloneMonsterModelTemplate_02072adc(modelTemplate, (Struct_02072adc*)monster);
    int scale = 0x1000;
    Struct_ov017_021a2128_2* encounterMonster = FindFieldEncounterMonster_0209be84((FieldEncounterGroupList_02073ec4_2*)activeZone->fieldEncounterGroups_60_, monsterId, encounterGroupId);
    if (encounterMonster) scale = encounterMonster->scale_2_;
    Vector3fix position __attribute__((aligned(4))) = *spawnPosition;
    if (zoneId == *zone) position.y = GetGroundHeight_02018fbc(zone, &position);
    monster->obj3D_0_.unknown_2_ = monsterId;
    monster->obj3D_0_.unknown_4_ = objectIndex;
    monster->obj3D_0_.SetField06(zoneId);
    monster->encounterGroupId_168_ = encounterGroupId;
    monster->pMonsterData_180_ = monsterData;
    monster->pFieldMonsterData_184_ = fieldMonsterData;
    monster->nodeIndex_b8_ = FindNodeGraphNodeIndex_020283fc((NodeGraph_020283fc*)activeZone->nodeGraph_18_, nodeId);
    monster->targetNodeId_164_ = nodeId;
    monster->obj3D_0_.position_ = position;
    SetFacingInstantly_02033874((Struct_02033834*)monster, angle);
    monster->obj3D_0_.SetRadius(monsterData->radius_c_ << 2);
    monster->obj3D_0_.SetHeight(monsterData->height_e_);
    Struct_020795e8_2* appliedFieldMonsterData = (Struct_020795e8_2*)FindFieldMonsterData_0206ef18(activeZone->fieldMonsterList_304_, (short)monsterId);
    if (appliedFieldMonsterData) func_020795e8((Struct_020795e8*)monster, appliedFieldMonsterData);
    int objectScale = (int)(((long long)scale * 0x10a + 0x800) >> 12);
    monster->obj3D_0_.SetScale(objectScale, objectScale, objectScale);
    SetFieldMonsterState_02076ccc(monster, 0);
    func_02076cc4((Struct_02076cc4*)monster, (int)&gameResources->alertMarkSprite_31f0_);
    monster->id_16a_ = AllocateFieldMonsterId_ov017_021a1944();
    monster->monsterFlags_17d_ |= monsterFlags;
    monster->obj3D_0_.MakeVisible();
    ++activeZone->spawnCount_6_;
    if (IsLocalWirelessOn_0202b7d8(wireless)) func_ov017_021c8f3c(objectIndex, -1);
    return objectIndex;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}

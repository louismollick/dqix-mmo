#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

struct Queue_02046b38;
struct QueueNode_02046b38_2;
struct Struct_02072adc;
struct Struct_02033834;
struct Struct_02076cc4;
struct Struct_02010604;
struct Struct_020795e8;
struct Struct_020795e8_2;
struct FieldEncounterGroupList_02073ec4_2 { char unknown_0_[4]; };
struct Struct_0206ef40 {
    unsigned short unknown_0_;
    unsigned short slotIndex_2_0_ : 2;
    unsigned short unknown_2_2_ : 14;
#if defined(jpn)
    char unknown_4_[0x5c - 4];
#else
    char unknown1_4_[0x60 - 4];
#endif
    FieldEncounterGroupList_02073ec4_2 fieldEncounterGroups_60_;
    char unknown_64_[0x304 - 0x64];
    char fieldMonsterList_304_[4];
};
struct Struct_0209be84_2 { unsigned short unknown_0_; short scale_2_; };
struct Struct_ov017_021d46a4_4 {
    unsigned char flags_0_; unsigned char unknown_1_; unsigned short id_2_;
    unsigned short fieldMonsterId_4_; unsigned short zoneId_6_;
    unsigned short monsterIndexInZone_8_0_ : 4; unsigned short unknown_8_4_ : 3; unsigned short encounterGroupId_8_7_ : 9;
    unsigned short monsterId_a_; unsigned char monsterFlags_c_; unsigned char targetObjectIndex_d_;
    unsigned short nodeIndex_e_; unsigned short targetNodeId_10_; char unknown_12_[2];
    short facingAngle_14_; short positionX_16_; short positionY_18_; short positionZ_1a_; unsigned char state_1c_;
};
struct Struct_ov017_021d46a4 {
    Object3D unknown_0_;
    char unknown_ac_[0xb8 - 0xac]; unsigned short nodeIndex_b8_;
    char unknown_ba_[0x164 - 0xba];
    unsigned short targetNodeId_164_; unsigned short targetObjectIndex_166_; unsigned short encounterGroupId_168_; unsigned short id_16a_;
    char unknown_16c_[0x17d - 0x16c]; unsigned char monsterFlags_17d_;
};
struct Struct_ov017_021d46a4_2 { char unknown_0_[0x660]; char alertMarkSprite_660_[4]; };
struct Struct_ov017_021d46a4_3 {
#if defined(jpn)
    char unknown_0_[0x2980]; Struct_ov017_021d46a4_2 sprites_2b90_;
#else
    char unknown1_0_[0x2b90]; Struct_ov017_021d46a4_2 sprites_2b90_;
#endif
    char unknown_31f4_[0x36fc - 0x31f4]; Queue_02046b38* pTaskQueue_36fc_;
    char unknown_3700_[0x3718 - 0x3700]; QueueNode_02046b38_2* pBattleManager_3718_;
};
struct Struct_0208fa8c { unsigned short zoneId_0_; };
extern "C" Struct_0208fa8c* GetZone3D_02012fe4();
extern "C" void* GetActiveZones_02027ca4();
extern "C" Struct_0206ef40* FindCurrentActiveZone_02027cb0();
extern "C" void InitFieldMonster_02076a8c(GameObject*);
extern "C" int IsNodeInQueue_02046b38(Queue_02046b38*, QueueNode_02046b38_2*);
extern "C" Struct_02072adc* FindMonsterModelTemplate_ov017_021a2738(void*, int);
extern "C" void CloneMonsterModelTemplate_02072adc(Struct_02072adc*, Struct_02072adc*);
extern "C" int GetGroundHeight_02018fbc(Struct_0208fa8c*, Vector3i*);
extern "C" Struct_0209be84_2* FindFieldEncounterMonster_0209be84(FieldEncounterGroupList_02073ec4_2*, unsigned int, int);
extern "C" void SetFacingInstantly_02033874(Struct_02033834*, int);
extern "C" void func_02076cc4(Struct_02076cc4*, int);
extern "C" void SetMotion_02033b88(Struct_02010604*, int);
extern "C" void SetFieldMonsterState_02076ccc(void*, int);
extern "C" void PlaceSummonedMonsterBeforeMember_0207964c(GameObject*);
extern "C" Struct_020795e8_2* FindFieldMonsterData_0206ef18(void*, int);
extern "C" void func_020795e8(Struct_020795e8*, Struct_020795e8_2*);

// USA: SpawnFieldMonsterFromPackets_ov017_021d46a4
extern "C" ARM void SpawnFieldMonsterFromPackets_ov017_021d46a4(void*, Struct_ov017_021d46a4_4* pendingFieldMonsterSpawn) {
    if (!(pendingFieldMonsterSpawn->flags_0_ & 1)) return;
    if (!(pendingFieldMonsterSpawn->flags_0_ & 2)) return;
    pendingFieldMonsterSpawn->flags_0_ = 0;
    pendingFieldMonsterSpawn->id_2_ = 0;
    GameState* gameState = GameState::GetInstance();
    Struct_ov017_021d46a4_3* gameResources = (Struct_ov017_021d46a4_3*)GetGameResources();
    Struct_0208fa8c* zone = GetZone3D_02012fe4();
    GetActiveZones_02027ca4();
    Queue_02046b38* taskQueue = gameResources->pTaskQueue_36fc_;
    Struct_0206ef40* activeZone;
    int objectIndex;
    GameObject* monster;
    QueueNode_02046b38_2* battleManager = gameResources->pBattleManager_3718_;
    if (pendingFieldMonsterSpawn->zoneId_6_ != zone->zoneId_0_) return;
    activeZone = FindCurrentActiveZone_02027cb0();
    if (!activeZone) return;
    objectIndex = activeZone->slotIndex_2_0_ * 12 + 0x70 + pendingFieldMonsterSpawn->monsterIndexInZone_8_0_;
    monster = gameState->GetMaybeFieldMonsterByIndex(objectIndex);
    if (!monster) return;
    InitFieldMonster_02076a8c(monster);
    if (!IsNodeInQueue_02046b38(taskQueue, battleManager)) {
        Struct_02072adc* modelTemplate = FindMonsterModelTemplate_ov017_021a2738(gameResources, pendingFieldMonsterSpawn->monsterId_a_);
        if (modelTemplate) CloneMonsterModelTemplate_02072adc(modelTemplate, (Struct_02072adc*)monster);
    }
    Vector3i position;
    position.x = pendingFieldMonsterSpawn->positionX_16_ << 7;
    position.y = pendingFieldMonsterSpawn->positionY_18_ << 7;
    position.z = pendingFieldMonsterSpawn->positionZ_1a_ << 7;
    if (pendingFieldMonsterSpawn->zoneId_6_ == zone->zoneId_0_) position.y = GetGroundHeight_02018fbc(zone, &position);
    int scale = 0x1000;
    Struct_0209be84_2* encounterMonster = FindFieldEncounterMonster_0209be84(&activeZone->fieldEncounterGroups_60_, pendingFieldMonsterSpawn->monsterId_a_, pendingFieldMonsterSpawn->encounterGroupId_8_7_);
    if (encounterMonster) scale = encounterMonster->scale_2_;
    scale = (scale * 266LL + 0x800) >> 12;
    monster->obj3D_.unknown_4_ = objectIndex;
    monster->obj3D_.unknown_2_ = pendingFieldMonsterSpawn->monsterId_a_;
    monster->obj3D_.SetField06(pendingFieldMonsterSpawn->zoneId_6_);
    monster->obj3D_.position_ = position;
    SetFacingInstantly_02033874((Struct_02033834*)monster, pendingFieldMonsterSpawn->facingAngle_14_);
    monster->obj3D_.SetScale(scale, scale, scale);
    Struct_ov017_021d46a4_2* const sprites = &gameResources->sprites_2b90_;
    func_02076cc4((Struct_02076cc4*)monster, (int)sprites->alertMarkSprite_660_);
    Struct_ov017_021d46a4* fieldMonster = (Struct_ov017_021d46a4*)monster;
    fieldMonster->id_16a_ = pendingFieldMonsterSpawn->fieldMonsterId_4_;
    fieldMonster->encounterGroupId_168_ = pendingFieldMonsterSpawn->encounterGroupId_8_7_;
    SetMotion_02033b88((Struct_02010604*)monster, 0);
    fieldMonster->monsterFlags_17d_ |= pendingFieldMonsterSpawn->monsterFlags_c_;
    fieldMonster->nodeIndex_b8_ = pendingFieldMonsterSpawn->nodeIndex_e_;
    fieldMonster->targetNodeId_164_ = pendingFieldMonsterSpawn->targetNodeId_10_;
    fieldMonster->targetObjectIndex_166_ = pendingFieldMonsterSpawn->targetObjectIndex_d_;
    SetFieldMonsterState_02076ccc(monster, pendingFieldMonsterSpawn->state_1c_);
    PlaceSummonedMonsterBeforeMember_0207964c(monster);
    Struct_020795e8_2* fieldMonsterData = FindFieldMonsterData_0206ef18(activeZone->fieldMonsterList_304_, (short)pendingFieldMonsterSpawn->monsterId_a_);
    if (fieldMonsterData) func_020795e8((Struct_020795e8*)monster, fieldMonsterData);
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}

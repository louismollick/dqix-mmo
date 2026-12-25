#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Vector.h"

#if defined(jpn)
#define func_02032370 func_02031ea8
#endif

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif


struct ActiveZone_020fdd44;
struct Struct_0206f01c_2;
struct FieldEncounterGroup_02073ec4_3;
struct Struct_ov017_021a23e4 { char unknown_0_[0xc]; short radius_c_; short unknown_e_; };
struct Struct_ov017_021a23e4_2 {
    short unknown_0_;
    unsigned short slotIndex_2_0_ : 2;
    unsigned short unknown_2_2_ : 14;
    short unknown_4_;
    unsigned short unknown_6_;
    char unknown_8_[0x10];
#if defined(jpn)
    char unknown_18_[0x44];
#else
    char unknown1_18_[0x48];
#endif
    char fieldEncounterGroups_60_[0x298];
    char monsterTable_2f8_[0xc];
    char unknown_304_[0xc];
};
struct Struct_ov017_021a23e4_3 {
    unsigned char moveType_0_;
    unsigned char speedLevel_1_;
    unsigned char detectionMode_2_;
    unsigned char strongTargetReaction_3_;
    unsigned char weakTargetReaction_4_;
    int unknown_8_;
    int unknown_c_;
    int unknown_10_;
};
struct Struct_ov017_021a23e4_4 {
    Object3D unknown_0_;
    char unknown_ac_[0x130 - 0xac];
    int state_130_;
    char unknown_134_[4];
    Struct_ov017_021a23e4_3 behavior_138_;
    char unknown_14c_[0x16a - 0x14c];
    unsigned short id_16a_;
};

extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" int func_ov017_021a26e8(GameResources* arg0, int arg1);
extern "C" void* func_0205ec34(void);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);
extern "C" ActiveZone_020fdd44* GetActiveZones_02027ca4();
extern "C" Struct_ov017_021a23e4_2* FindActiveZone_02028bd0(ActiveZone_020fdd44*, int);
extern "C" FieldEncounterGroup_02073ec4_3* PickFieldEncounterGroup_02073ec4(int areaMask, void* groups);
extern "C" int func_02073fdc(void* arg0);
extern "C" Struct_ov017_021a23e4* FindMonsterData_0206f4f0(Struct_0206f01c_2*, int);
extern "C" int FindFreeFieldMonsterObjectIndex_ov017_021a20c0(int unused, int slotIndex, int objectCount);
extern "C" int func_020795cc(unsigned char* arg0);
extern "C" int func_02032370(int arg0);
extern "C" void InitFieldMonster_02076a8c(void* monster);
extern "C" int SpawnFieldMonster_ov017_021a2128(void* gameResources, int zoneId, int monsterId, int encounterGroupId, const Vector3fix* spawnPosition, int angle, int nodeId, int monsterFlags);

// USA: SummonFieldMonster_ov017_021a23e4
extern "C" ARM int SummonFieldMonster_ov017_021a23e4(GameResources* gameResources, int memberIndex, int encounterMask, int monsterId) {
    GameState* gameState = GameState::GetInstance();
    if (IsLocalWirelessGuest_0202c540(func_0202ae18())) return 0;
    GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
    if (!member) return 0;
    if (encounterMask == 0) encounterMask = func_ov017_021a26e8(gameResources, memberIndex);
    int zoneId = member->obj3D_.GetField06();
    void* flagManager = func_0205ec34();
    if (func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, 0x79a) != 0 &&
        monsterId != 0x26 && monsterId != 0x27 && monsterId != 0x28 &&
        zoneId >= 0x190 && zoneId <= 0x199) {
        return 0;
    }
    Struct_ov017_021a23e4_2* activeZone = FindActiveZone_02028bd0(GetActiveZones_02027ca4(), zoneId);
    if (!activeZone) return 0;
    FieldEncounterGroup_02073ec4_3* encounterGroup = PickFieldEncounterGroup_02073ec4(encounterMask, activeZone->fieldEncounterGroups_60_);
    if (!encounterGroup) return 0;
    if (monsterId < 0) {
        monsterId = func_02073fdc(encounterGroup);
        if (monsterId < 0) return 0;
    }
    Struct_ov017_021a23e4* monsterData = FindMonsterData_0206f4f0((Struct_0206f01c_2*)activeZone->monsterTable_2f8_, (short)monsterId);
    if (!monsterData) return 0;
    int monsterRadius = monsterData->radius_c_ << 2;
    int spawnDistance = member->obj3D_.GetRadius() / 4 + monsterRadius / 2;
    Vector3fix spawnPosition = member->obj3D_.GetPointInFront(spawnDistance);
    Vector3fix memberRotation = member->obj3D_.rotation_;
    int spawnAngle = fix32ReduceAngle0To2Pi(memberRotation.y + 0x3244);
    if (FindFreeFieldMonsterObjectIndex_ov017_021a20c0((int)gameResources, activeZone->slotIndex_2_0_, 12) < 0) {
        int candidateCount = 0;
        int candidateIndices[12];
        for (int i = 0; i < 12; i++) {
            int candidateIndex = i + (activeZone->slotIndex_2_0_ * 12 + 0x70);
            Struct_ov017_021a23e4_4* candidate = (Struct_ov017_021a23e4_4*)gameState->GetMaybeFieldMonsterByIndex(candidateIndex);
            if (candidate == 0 || candidate->state_130_ == 9) continue;
            if (func_020795cc((unsigned char*)candidate) < 0) candidateIndices[candidateCount++] = candidateIndex;
        }
        GameObject* replacedMonster = gameState->GetMaybeFieldMonsterByIndex(candidateIndices[func_02032370(candidateCount)]);
        if (replacedMonster) {
            InitFieldMonster_02076a8c(replacedMonster);
            replacedMonster->obj3D_.MakeHidden();
        }
    }
    int spawnedObjectIndex = SpawnFieldMonster_ov017_021a2128(gameResources, zoneId, monsterId, *(unsigned short*)encounterGroup, &spawnPosition, spawnAngle, 0, (unsigned char)((memberIndex << 4) | 8));
    if (!spawnedObjectIndex) return 0;
    GameObject* spawnedMonster = gameState->GetMaybeFieldMonsterByIndex(spawnedObjectIndex);
    if (!spawnedMonster) return 0;
    Struct_ov017_021a23e4_4* spawnedFieldMonster = (Struct_ov017_021a23e4_4*)spawnedMonster;
    Struct_ov017_021a23e4_3 behavior;
    Struct_ov017_021a23e4_3* behaviorCopy = &behavior;
    Struct_ov017_021a23e4_3* spawnedBehavior = &spawnedFieldMonster->behavior_138_;
    behaviorCopy->moveType_0_ = spawnedBehavior->moveType_0_;
    behaviorCopy->speedLevel_1_ = spawnedBehavior->speedLevel_1_;
    behaviorCopy->detectionMode_2_ = spawnedBehavior->detectionMode_2_;
    behaviorCopy->strongTargetReaction_3_ = spawnedBehavior->strongTargetReaction_3_;
    behaviorCopy->weakTargetReaction_4_ = spawnedBehavior->weakTargetReaction_4_;
    behaviorCopy->unknown_8_ = spawnedBehavior->unknown_8_;
    behaviorCopy->unknown_c_ = spawnedBehavior->unknown_c_;
    behaviorCopy->unknown_10_ = spawnedBehavior->unknown_10_;
    behavior.moveType_0_ = 0;
    behavior.detectionMode_2_ = 0;
    spawnedBehavior->moveType_0_ = behaviorCopy->moveType_0_;
    spawnedBehavior->speedLevel_1_ = behaviorCopy->speedLevel_1_;
    spawnedBehavior->detectionMode_2_ = behaviorCopy->detectionMode_2_;
    spawnedBehavior->strongTargetReaction_3_ = behaviorCopy->strongTargetReaction_3_;
    spawnedBehavior->weakTargetReaction_4_ = behaviorCopy->weakTargetReaction_4_;
    spawnedBehavior->unknown_8_ = behaviorCopy->unknown_8_;
    spawnedBehavior->unknown_c_ = behaviorCopy->unknown_c_;
    spawnedBehavior->unknown_10_ = behaviorCopy->unknown_10_;
    return spawnedFieldMonster->id_16a_;
}

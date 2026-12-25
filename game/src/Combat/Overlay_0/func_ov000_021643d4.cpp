#include <globaldefs.h>
#include "GameState/Field3b0.h"
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "World/ZoneTerrain.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

struct GameResources;
struct Struct_020338d4;
struct Struct_ov009_0218aa28;

struct Struct_ov000_021643d4_8 {
    Vector3i unknown_0_;
    short unknown_c_;
    short unknown_e_;
};

struct Struct_ov000_021643d4_9 {
    char unknown_0_[4];
    unsigned char unknown_4_;
    char unknown_5_[2];
    unsigned short fieldMonsterId_8_;
    int scriptedBattleId_c_;
    char unknown_10_[0x2a - 0x10];
    signed char ownerObjectIndex_2a_;
};

struct Struct_ov000_0215f7a8 {
    unsigned short unknown_0_;
    char unknown_2_[0x44 - 2];
    Vector3i position_44_;
    Vector3i rotation_50_;
#if defined(jpn)
    char unknown_5c_[0x150 - 0x5c];
#else
    char unknown1_5c_[0x15c - 0x5c];
#endif
    int battleStartZoneId_15c_;
    Vector3i battleStartPosition_160_;
    Vector3i battleStartRotation_16c_;
};

struct Struct_ov000_021643d4_10 {
    int allocatorIndex_0_;
    int bufferSize_4_;
    int allocatorType_8_;
};

struct Struct_ov000_02183034 {
#if defined(jpn)
    Struct_ov000_021643d4_10 entries_0_[4];
#else
    Struct_ov000_021643d4_10 entries_0_[5];
#endif
};

struct Struct_ov000_021643d4 {
    unsigned short unknown_0_;
    unsigned short zoneIndex_2_0_ : 2;
    unsigned short unknown_2_2_ : 14;
};

struct Struct_ov000_021643d4_2 {
    char unknown_0_[0xf78];
    unsigned char memberObjectIndices_f78_[4];
    unsigned char memberCount_f7c_;
};

struct Struct_0201c014 {
    int unknown_0_;
    int unknown_4_;
    char unknown_8_[0xb4 - 8];
    unsigned char unknown_b4_;
    unsigned char unknown_b5_;
    signed char unknown_b6_;
    signed char unknown_b7_;
    signed char unknown_b8_;
    char unknown_b9_;
    unsigned short unknown_ba_;
    signed char unknown_bc_;
    signed char& inline_ov000_021643d4() { return unknown_b6_; }
};

static inline Struct_0201c014& inline_ov000_021643d4_2(Zone3D& arg0) {
    return *(Struct_0201c014*)arg0.unk_2664;
}

struct Struct_ov026_021dd3dc {
    char unknown_0_[0x48];
};

struct Struct_ov000_021643d4_3 {
    char unknown_0_[0x68];
    Struct_ov026_021dd3dc unknown_68_;
};

struct Struct_ov000_021643d4_4 {
    char unknown_0_[0x94];
    float dayNightTimer_94_;
    int timeOfDayIndex_98_;
};

struct Struct_01ff91ac_9 {
    char unknown_0_[0x38];
    int unknown_38_;
};

struct Struct_ov000_021643d4_5 {
#if defined(jpn)
    char unknown_0_[0x5000 + 0x4c8];
#else
    char unknown1_0_[0x5000 + 0x728];
#endif
    unsigned char unknown_5728_;
};

struct Struct_ov000_021643d4_6 {
    char unknown_0_[0x14];
};

struct Struct_01ff91ac_10 {
    int unknown_0_[3];
};

struct Struct_ov000_021643d4_7 {
    unsigned int savedMainScreenLayers_0_;
    char unknown_4_[4];
#if defined(jpn)
    char unknown_8_[0x210];
#else
    Struct_ov000_021643d4_6 unknown1_8_[0x21];
#endif
    int pBattle_29c_;
    Struct_ov000_021643d4_9* pBattleSetup_2a0_;
    void* pSavedCamera_2a4_;
#if defined(jpn)
    char unknown_224_[0xb94 - 0x224];
    char battleCamera_c18_[0xd9c - 0xb94];
#else
    char unknown_2a8_[0xc18 - 0x2a8];
    char battleCamera_c18_[0xe20 - 0xc18];
#endif
    int minEyeHeight_e20_;
    unsigned char hasMinEyeHeight_e24_;
#if defined(jpn)
    char unknown_da1_[0x5918 - 0xda1];
#else
    char unknown_e25_[0x5728 - 0xe25];
#endif
    Struct_01ff91ac_10 battleCommands_5728_[4];
#if defined(jpn)
    char unknown_5948_[0x5b00 - 0x5918 - 0x30];
#else
    char unknown_5758_[0x5910 - 0x5728 - 0x30];
#endif
    Struct_ov000_021643d4_8 fieldPositions_5910_[4];
#if defined(jpn)
    char unknown_5b40_[0x79e0 - 0x5b40];
#else
    char unknown_5950_[0x77f0 - 0x5950];
#endif
    int cameraPresetId_77f0_;
};

extern "C" int func_0202ae18(BackgroundLoader*);
extern "C" int FindCurrentActiveZone_02027cb0();
extern "C" Struct_ov000_0215f7a8* FindFieldMonsterById_ov017_021a278c(void*, int);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char*, unsigned char);
extern "C" int IsOnLadder_02039d7c(char*);
struct Struct_02039d84;
extern "C" void StopLadderAction_02039d84(Struct_02039d84*);
extern "C" void SendStopLadderAction_ov017_021d440c(int memberIndex);
extern "C" void ClearPitfallTime_0203409c(unsigned char*);
extern "C" void ClearFadeInOnMove_02039d58(unsigned char*);
extern "C" int GetPartyLeaderObjectIndex_02039888(void*);
void Vector3fixMultiplyScalar(const Vector3i* v, int s, Vector3i* out);
extern "C" void FacePositionInstantly_020338d4(Struct_020338d4*, Struct_ov009_0218aa28*);
extern "C" void SendObjectPosition_ov017_021cee78(int objectIndex, unsigned char isFacingInstant);
extern "C" void SetPartyMemberFieldAbsence_02053ec8(void*, int);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
struct LocalWireless_0202c1a4;
extern "C" int GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4*);
extern "C" void SetFieldMonsterState_02076ccc(void*, int);
extern "C" void InitFieldMonster_02076a8c(Struct_ov000_0215f7a8* monster);
extern "C" void UnloadZone_ov017_0219bf74();
extern "C" void QueueZoneReload_ov017_0219bd1c(int isPrepended, int loadFlags, int isInsertedAfterHead, int isQuestersRestLevelApplied);
extern "C" struct Struct_ov017_0219e384* GetZoneEntry_0200fd0c(GameState*);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" void ClearEffectResourcesAndMonsterModelTemplates_ov017_021a27e8(void* gameResources);
extern "C" void UnloadFieldIcons_ov017_0219b938(int gameResources);
extern "C" int GetNPCManager_0203cf4c();
extern "C" int GetNPCCount_0203e06c(void*);
extern "C" void SetBattleSceneFlags_ov000_02160fa8(void*, int);
struct NPCManager_0203cfb4;
extern "C" void ResetNPCManager_0203cfb4(NPCManager_0203cfb4*);
extern "C" void UnloadFieldObjects_ov017_021a316c(int gameResources);
extern "C" void GetCombatantSlots_ov000_02163524(void*);
extern "C" void func_ov000_0216d2d0(void* arg0);
extern "C" void SetBattleCameraBattle_ov000_0216f700(void* battleCamera, int battle);
struct Struct_0202df68;
extern "C" void SetCameraFieldOfView_0202e9a4(Struct_0202df68*, int);
extern "C" void SetCamera_020100c4(GameState*, int);
extern "C" void ResetZone_020134e0(void* zone);
extern "C" void FreeFieldAllocatorsForBattle_ov017_021a050c(GameResources* gameResources);
extern "C" int GetAllocatorLayout_ov017_0219e008(void*);
extern "C" void func_ov017_021a1114(char*);
extern "C" void CreateLayoutAllocators_ov017_021a07f4(int gameResources);
extern "C" void func_ov017_0219dffc(void*, int);
struct Struct_02053da0;
extern "C" void SetBattleCommand_02053da0(char*, Struct_02053da0*);
extern "C" void func_ov000_02161300(Struct_ov000_021643d4_7* arg0, int arg1);
extern "C" void func_02039894(unsigned char*);
extern "C" int IsLocalWirelessGuest_0202c540(int wireless);
extern "C" void SyncDayTimerWithHost_ov017_0219c774(int zoneMap, int isTimeOfDayChangeAllowed, int arg2);
extern "C" void SendDayTimer_ov017_021cdaa0();
extern "C" void GetBattleRecords_020ac4c0(void*);
struct Struct_020a07e0;
extern "C" void AddBattleCount_020a07e0(Struct_020a07e0*, unsigned int);
struct Struct_020a00d4;
extern "C" void func_020a00d4(Struct_020a00d4*, unsigned int);
extern "C" void SetBattleRecords_020ac494(void*);
extern "C" void SetPartyWipedOut_0201075c(char*, unsigned char);
extern "C" void SendCombatantCells_ov017_021c894c(int fieldMonsterId);
extern "C" void SendCombatantCellPositions_ov017_021c8758(int fieldMonsterId);
extern "C" void SendPartyGold_ov017_021c8654();
extern "C" void SendPartyTacticsAndPositions_ov017_021c847c();
extern "C" void ClearActionLine_02048994();

extern Struct_ov000_02183034 data_ov000_02183034;
extern float data_ov000_021838e8[5];
extern float data_ov000_0218423c[5];

// USA: SwitchFieldToBattle_ov000_021643d4
extern "C" ARM void SwitchFieldToBattle_ov000_021643d4(Struct_ov000_021643d4_7* battleScene) {
    GameState* gameState = GameState::GetInstance();
    int wireless = func_0202ae18(BackgroundLoader::GetInstance());
    GameResources* gameResourcesForAllocators = GetGameResources();
    int gameResources = (int)gameResourcesForAllocators;
    Struct_ov000_021643d4* activeZone = (Struct_ov000_021643d4*)FindCurrentActiveZone_02027cb0();
    Zone3D* zone = GetZone3D_02012fe4();
    Struct_ov000_021643d4_2* party = (Struct_ov000_021643d4_2*)GetParty_02010828(gameState);
    Struct_ov000_0215f7a8* protagonist = (Struct_ov000_0215f7a8*)gameState->GetProtagonist();
    Struct_ov000_0215f7a8* monster = FindFieldMonsterById_ov017_021a278c((void*)gameResources, battleScene->pBattleSetup_2a0_->fieldMonsterId_8_);
    gameState->GetUnknownGameObject();
    Struct_ov000_0215f7a8* owner = (Struct_ov000_0215f7a8*)gameState->GetPartyMemberByIndex(battleScene->pBattleSetup_2a0_->ownerObjectIndex_2a_);
    battleScene->savedMainScreenLayers_0_ = (*(volatile unsigned int*)0x4000000 & 0x1f00) >> 8;
    {
        volatile unsigned int* subDisplayControl = (volatile unsigned int*)0x4001000;
        unsigned int subScreenLayers = (*subDisplayControl & 0x1f00) >> 8;
        *subDisplayControl = (*subDisplayControl & ~0x1f00) | ((subScreenLayers & ~0x10) << 8);
    }
    for (int i = 0; i < 4; i++) {
        if (!IsPartyMemberInBattle_020a35e0((unsigned char*)battleScene->pBattleSetup_2a0_, i)) continue;
        Struct_ov000_0215f7a8* object = (Struct_ov000_0215f7a8*)gameState->GetPartyMemberByIndex(i);
        if (!object) continue;
        if (IsOnLadder_02039d7c((char*)object)) {
            StopLadderAction_02039d84((Struct_02039d84*)object);
            SendStopLadderAction_ov017_021d440c(i);
            if (owner) {
                object->position_44_ = owner->position_44_;
            }
        }
        battleScene->fieldPositions_5910_[i].unknown_0_ = object->position_44_;
        battleScene->fieldPositions_5910_[i].unknown_c_ = object->rotation_50_.y;
        ClearPitfallTime_0203409c((unsigned char*)object);
        ((Object3D*)object)->SetInheritedAlpha(0x1f);
        ClearFadeInOnMove_02039d58((unsigned char*)object);
        if (battleScene->pBattleSetup_2a0_->scriptedBattleId_c_ == 0x1b) {
            Struct_ov000_0215f7a8* leader = (Struct_ov000_0215f7a8*)gameState->GetPartyMemberByIndex(0);
            if (!leader) continue;
            if (**(unsigned int**)((char*)leader + 0x130) & 1) {
                leader = (Struct_ov000_0215f7a8*)gameState->GetPartyMemberByIndex((short)GetPartyLeaderObjectIndex_02039888(leader));
                if (!leader) {
                    leader = (Struct_ov000_0215f7a8*)gameState->GetPartyMemberByIndex(0);
                }
            }
            battleScene->fieldPositions_5910_[i].unknown_0_ = leader->position_44_;
            battleScene->fieldPositions_5910_[i].unknown_c_ = leader->rotation_50_.y;
            object->position_44_ = leader->position_44_;
            object->rotation_50_ = leader->rotation_50_;
        }
    }
    if (monster) {
        Vector3i targetPosition = monster->position_44_;
        for (int i = 0; i < party->memberCount_f7c_; i++) {
            int objectIndex = party->memberObjectIndices_f78_[i];
            Struct_ov000_0215f7a8* object = (Struct_ov000_0215f7a8*)gameState->GetMaybeWanderingMonsterByIndex(objectIndex);
            if (!object) continue;
            if (battleScene->pBattleSetup_2a0_->unknown_4_ == 0) {
                Vector3i position = object->position_44_;
                Vector3i direction, movement;
                Vector3fix_Subtract(&targetPosition, &position, &direction);
                Vector3fix_Normalize(&direction, &direction);
                int distance = Vector3fix_Distance(&targetPosition, &position);
                int radius = ((Object3D*)object)->GetRadius();
                int averageRadius = (radius + ((Object3D*)monster)->GetRadius()) / 2;
                Vector3fixMultiplyScalar(&direction, distance - (averageRadius + 0x1000), &movement);
                position = func_02019210(zone, &position, &movement, ((Object3D*)object)->GetRadius() / 2);
                position.y = GetGroundHeight_02018fbc(zone, &position);
                object->position_44_ = position;
            }
            FacePositionInstantly_020338d4((Struct_020338d4*)object, (Struct_ov009_0218aa28*)&targetPosition);
            SendObjectPosition_ov017_021cee78(objectIndex, 0);
        }
    }
    protagonist->battleStartPosition_160_ = protagonist->position_44_;
    protagonist->battleStartRotation_16c_ = protagonist->rotation_50_;
    protagonist->battleStartZoneId_15c_ = ((Object3D*)protagonist)->GetField06();
    SetPartyMemberFieldAbsence_02053ec8(protagonist, 1);
    if (monster) {
        if (!IsLocalWirelessOn_0202b7d8((int*)wireless) || !GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless)) {
            SetFieldMonsterState_02076ccc(monster, 9);
        } else {
            InitFieldMonster_02076a8c(monster);
            ((Object3D*)monster)->MakeHidden();
        }
    }
    UnloadZone_ov017_0219bf74();
    QueueZoneReload_ov017_0219bd1c(0, 4, 1, 0);
    char* zoneEntry = (char*)GetZoneEntry_0200fd0c(gameState);
    int protagonistObjectIndex = GetProtagonistObjectIndex_020100a8(gameState);
    *(Vector3i*)(zoneEntry + 0x10) = battleScene->fieldPositions_5910_[protagonistObjectIndex].unknown_0_;
    *(short*)(zoneEntry + 0x1c) = battleScene->fieldPositions_5910_[protagonistObjectIndex].unknown_c_;
#if defined(jpn)
    unsigned int zoneId = *(unsigned short*)(*(char**)((char*)gameResources + 0x3000 + 0x508) + 0x600 + 0xc4);
#else
    unsigned int zoneId = *(unsigned short*)(*(char**)((char*)gameResources + 0x3000 + 0x718) + 0x600 + 0xc4);
#endif
    if (zoneId) {
        char* zoneEntry = (char*)GetZoneEntry_0200fd0c(gameState);
        *(unsigned short*)zoneEntry = zoneId;
        zoneEntry[0xa] = 0;
    }
    ClearEffectResourcesAndMonsterModelTemplates_ov017_021a27e8((void*)gameResources);
    UnloadFieldIcons_ov017_0219b938(gameResources);
    for (int i = 0; i < 12; i++) {
        Struct_ov000_0215f7a8* zoneMonster = (Struct_ov000_0215f7a8*)gameState->GetMaybeFieldMonsterByIndex(i + (activeZone->zoneIndex_2_0_ * 12 + 0x70));
        if (zoneMonster) ((Object3D*)zoneMonster)->Destroy();
    }
    int npcManager = GetNPCManager_0203cf4c();
    if (GetNPCCount_0203e06c((void*)npcManager) > 0) {
        SetBattleSceneFlags_ov000_02160fa8(battleScene, 0x1000);
    }
    ResetNPCManager_0203cfb4((NPCManager_0203cfb4*)npcManager);
    UnloadFieldObjects_ov017_021a316c(gameResources);
    SetFlags04((GameResources*)gameResources, 0x80);
    SetFlags04((GameResources*)gameResources, 4);
    SetFlags04((GameResources*)gameResources, 0x10);
    GetCombatantSlots_ov000_02163524(battleScene);
    SetFlags04((GameResources*)gameResources, 2);
    SetFlags00((GameResources*)gameResources, 4);
    SetFlags00((GameResources*)gameResources, 0x20);
    SetFlags04((GameResources*)gameResources, 0x10);
    SetFlags04((GameResources*)gameResources, 0x40);
    SetFlags04((GameResources*)gameResources, 0x80);
    inline_ov000_021643d4_2(*zone).inline_ov000_021643d4() = 0;
    SetFlags08((GameResources*)gameResources, 4);
    func_ov000_0216d2d0(battleScene->battleCamera_c18_);
    SetBattleCameraBattle_ov000_0216f700(battleScene->battleCamera_c18_, battleScene->pBattle_29c_);
    battleScene->minEyeHeight_e20_ = 0x800;
    battleScene->hasMinEyeHeight_e24_ = 1;
    battleScene->pSavedCamera_2a4_ = func_020100bc(gameState);
    if (battleScene->pSavedCamera_2a4_) {
        SetCameraFieldOfView_0202e9a4((Struct_0202df68*)((int)battleScene->pSavedCamera_2a4_), 0xf);
    }
    SetCamera_020100c4(gameState, (int)battleScene->battleCamera_c18_);
#if defined(jpn)
    ResetZone_020134e0((char*)battleScene + 0x244 + 0xc00);
#else
    ResetZone_020134e0((char*)battleScene + 0x2c8 + 0xc00);
#endif
    FreeFieldAllocatorsForBattle_ov017_021a050c(gameResourcesForAllocators);
    if (GetAllocatorLayout_ov017_0219e008((void*)gameResources) == 4) {
        func_ov017_021a1114((char*)gameResources);
        CreateLayoutAllocators_ov017_021a07f4(gameResources);
        func_ov017_0219dffc((void*)gameResources, 1);
    }
    Struct_ov000_02183034 allocatorTable = data_ov000_02183034;
    int bufferSize;
    for (int i = 0; (bufferSize = allocatorTable.entries_0_[i].bufferSize_4_) > 0; i++) {
        int allocatorIndex = allocatorTable.entries_0_[i].allocatorIndex_0_;
        int allocatorType = allocatorTable.entries_0_[i].allocatorType_8_;
        void* bufferStart = gameResourcesForAllocators->allocator_array_38[0].Allocate(bufferSize);
        if (allocatorType == 0) {
#if defined(jpn)
            ((SafeAllocator*)((Struct_ov000_021643d4_6*)((char*)battleScene + 8) + allocatorIndex))->CreateTypeA(bufferStart, bufferSize);
#else
            ((SafeAllocator*)&battleScene->unknown1_8_[allocatorIndex])->CreateTypeA(bufferStart, bufferSize);
#endif
        } else if (allocatorType == 1) {
#if defined(jpn)
            ((SafeAllocator*)((Struct_ov000_021643d4_6*)((char*)battleScene + 8) + allocatorIndex))->CreateTypeB(bufferStart, bufferSize, 4);
#else
            ((SafeAllocator*)&battleScene->unknown1_8_[allocatorIndex])->CreateTypeB(bufferStart, bufferSize, 4);
#endif
        }
    }
    for (int i = 0; i < 4; i++) {
        if (!IsPartyMemberInBattle_020a35e0((unsigned char*)battleScene->pBattleSetup_2a0_, i)) continue;
        Struct_ov000_0215f7a8* partyMember = (Struct_ov000_0215f7a8*)gameState->GetPartyMemberByIndex(i);
        if (!partyMember) continue;
        partyMember->battleStartPosition_160_ = partyMember->position_44_;
        partyMember->battleStartRotation_16c_ = partyMember->rotation_50_;
        partyMember->battleStartZoneId_15c_ = ((Object3D*)partyMember)->GetField06();
        SetBattleCommand_02053da0((char*)partyMember, (Struct_02053da0*)&battleScene->battleCommands_5728_[i]);
        func_ov000_02161300(battleScene, i);
        func_02039894((unsigned char*)partyMember);
        if (partyMember->unknown_0_ & 0x1000) {
            SetPartyMemberFieldAbsence_02053ec8(partyMember, 1);
        }
    }
    if (!IsLocalWirelessOn_0202b7d8((int*)wireless)) {
        SetBattleSceneFlags_ov000_02160fa8(battleScene, 2);
    } else if (GetProtagonistObjectIndex_020100a8(gameState) == battleScene->pBattleSetup_2a0_->ownerObjectIndex_2a_) {
        SetBattleSceneFlags_ov000_02160fa8(battleScene, 2);
    }
    if (IsLocalWirelessGuest_0202c540(wireless)) {
        SyncDayTimerWithHost_ov017_0219c774(0, 1, 0);
    }
    Struct_ov000_021643d4_4* lightingManager = (Struct_ov000_021643d4_4*)LightingManager::GetInstance();
    float dayNightTimer = lightingManager->dayNightTimer_94_;
    if (data_ov000_0218423c[3] - data_ov000_021838e8[4] < dayNightTimer && dayNightTimer < data_ov000_0218423c[3]) {
        lightingManager->dayNightTimer_94_ = data_ov000_0218423c[3];
        lightingManager->timeOfDayIndex_98_ = 1;
    } else if (data_ov000_0218423c[2] - data_ov000_021838e8[4] < dayNightTimer && dayNightTimer < data_ov000_0218423c[2]) {
        lightingManager->dayNightTimer_94_ = data_ov000_0218423c[2];
        lightingManager->timeOfDayIndex_98_ = 2;
    } else if (data_ov000_0218423c[1] - data_ov000_021838e8[4] < dayNightTimer && dayNightTimer < data_ov000_0218423c[1]) {
        lightingManager->dayNightTimer_94_ = data_ov000_0218423c[1];
        lightingManager->timeOfDayIndex_98_ = 3;
    } else if ((data_ov000_0218423c[1] + data_ov000_021838e8[1]) - data_ov000_021838e8[4] < dayNightTimer) {
        lightingManager->dayNightTimer_94_ = data_ov000_0218423c[0];
        lightingManager->timeOfDayIndex_98_ = 0;
    }
    SendDayTimer_ov017_021cdaa0();
    if (battleScene->pBattleSetup_2a0_->scriptedBattleId_c_ == 0x1a) {
        gameState->SetTimeOfDay(TimeOfDay_Evening);
        lightingManager->timeOfDayIndex_98_ = 3;
    }
    ClearFlags00((GameResources*)gameResources, 0x800);
    Struct_ov000_021643d4_3 records;
    GetBattleRecords_020ac4c0(&records);
    AddBattleCount_020a07e0((Struct_020a07e0*)&records, 1);
    func_020a00d4((Struct_020a00d4*)&records.unknown_68_, 1);
    SetBattleRecords_020ac494(&records);
    ((Struct_ov000_021643d4_5*)gameState)->unknown_5728_ = 0;
    SetPartyWipedOut_0201075c((char*)gameState, 0);
    SendCombatantCells_ov017_021c894c(battleScene->pBattleSetup_2a0_->fieldMonsterId_8_);
    SendCombatantCellPositions_ov017_021c8758(battleScene->pBattleSetup_2a0_->fieldMonsterId_8_);
    SendPartyGold_ov017_021c8654();
    SendPartyTacticsAndPositions_ov017_021c847c();
    battleScene->cameraPresetId_77f0_ = -1;
    ClearActionLine_02048994();
    SetBattleSceneFlags_ov000_02160fa8(battleScene, 1);
}

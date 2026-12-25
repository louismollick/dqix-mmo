#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "Combat/SearchEntry.h"
#include "Filesystem/BackgroundLoader.h"
#include "Graphics/LightingManager.h"
#include "Memory/SafeAllocator.h"
#include "Resource/Brightness.h"
#include "Filesystem/FileIO.h"

#if defined(jpn)
#define func_020de848 func_020e01c4
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif


struct LocalWireless_0202c1a4;
struct Struct_02033834;
struct PartyMember_02053f7c_3;
struct ItemData_02083508_2 { char unknown_0_[0x20]; };

extern "C" void* func_0202ae18(void);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void UpdateLocalWirelessPlayerCount_0202c288(void*);
extern "C" void SetPartyLeaderObjectIndex_02039880(unsigned char*, int);
extern "C" int IsLocalWirelessPlayerJoined_0202c1c0(LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4* wireless);
extern "C" void RebuildFieldPartyOrder_ov017_02191108(GameResources*, int, int, int, int);
extern "C" void LinkPartyFollowers_ov017_021907dc(int, int, int, int, int);
extern "C" signed char GetPartyLeaderObjectIndex_02039888(void*);
extern "C" void SetFacingInstantly_02033874(Struct_02033834*, int);
extern "C" void SetFieldItemSpotSetIndex_020120d4(unsigned char*, unsigned char);
extern "C" void* GetPitfallZoneIdAndPosition_020120a0(char* gameState, unsigned int diggerObjectIndex);
extern "C" void func_0201206c(void*, int);
extern "C" void SetPartyMemberBattleId_02053f7c(PartyMember_02053f7c_3*, unsigned short, int);
extern "C" void* func_0205ec34(void);
extern "C" void ClearFlagRange_0206dfe8(void*, int, int);
extern "C" void func_0206e70c(char*);
extern "C" void ApplyStoryRecord_0206df14(unsigned char*);
extern "C" float func_020103e8(GameState*);
extern "C" void func_ov017_0219bcac(unsigned char);
extern "C" unsigned char* GetZoneEntry_0200fd0c(GameState*);
extern "C" void* GetQuestManager_02094d6c();
extern "C" void* func_020965f8();
extern "C" void* InitItemTable_020de824(void*);
extern "C" void func_020de848(void*);
extern "C" void InitItemData_020de1d4(ItemData_02083508_2*);
#if defined(jpn)
extern "C" void* func_020e08f0(int arg0, unsigned int* arg1);
#endif
extern "C" int func_020def44(int, int, int, short);
extern "C" void ResetItemContext_0207cbe8(char*);
extern "C" void RecordObtainedItem_0207cc18(void*, void*);
extern "C" void* GetParty_02010828(GameState*);
struct ItemBag_0207cf30_4;
extern "C" void AddItemToBag_020a095c(ItemBag_0207cf30_4*, int, int);
extern "C" void func_020dbc5c(char*, int);
extern "C" int GetOwnPartyLeaderObjectIndex_020100b0(GameState*);
extern "C" void SendObjectPosition_ov017_021cee78(int, unsigned char);
extern "C" void RebuildPartyOrders_ov017_02191234(GameResources*);

extern const char* data_020f2a18;
extern const char* data_020f2a0c;

struct Struct_ov017_021b0bc0 {
    char unknown_0_[0x1b34];
    int unknown_1b34_;
    int unknown_1b38_;
    int unknown_1b3c_;
    char unknown_1b40_[0x1b48 - 0x1b40];
    int unknown_1b48_;
    char unknown_1b4c_[0x1b61 - 0x1b4c];
    unsigned char unknown_1b61_;
#if defined(jpn)
    char unknown_1b62_[0x1f94 - 0x1b62];
#else
    char unknown1_1b62_[0x1f74 - 0x1b62];
#endif
    unsigned short starflightStop_1f74_;
    unsigned short unknown_1f76_;
};

struct Struct_ov017_021b0bc0_2 {
#if defined(jpn)
    char unknown_0_[0x860];
#else
    char unknown1_0_[0x840];
#endif
    Struct_ov017_021b0bc0 questersRest_840_;
};

static inline Struct_ov017_021b0bc0* inline_ov017_021b0bc0(Struct_ov017_021b0bc0_2* arg0) {
    return &arg0->questersRest_840_;
}

static inline void inline_ov017_021b0bc0_2(Struct_ov017_021b0bc0* arg0, int arg1) { arg0->unknown_1b34_ = arg1; }
static inline void inline_ov017_021b0bc0_3(Struct_ov017_021b0bc0* arg0, int arg1) { arg0->unknown_1b38_ = arg1; }
static inline void inline_ov017_021b0bc0_4(Struct_ov017_021b0bc0* arg0, int arg1) { arg0->unknown_1b3c_ = arg1; }
static inline void inline_ov017_021b0bc0_5(Struct_ov017_021b0bc0* arg0, int arg1) { arg0->unknown_1b48_ = arg1; }
static inline void inline_ov017_021b0bc0_6(Struct_ov017_021b0bc0* arg0, unsigned char arg1) { arg0->unknown_1b61_ = arg1; }

struct Struct_ov017_021b0bc0_3 {
    unsigned char spotSetIndex_0_;
    char unknown_1_[3];
    char spots_4_[0x190];
    char dqvcBlock_194_[0x110];
    char zoneIdAndPositions_2a4_[0x20];
    int unknown_2c4_;
    int guestTotal_2c8_;
    int suiteGuestBits_2cc_;
    unsigned short occupiedSlotCount_2d0_;
    unsigned short questersRestLevel_2d2_;
    unsigned char starflightStop_2d4_;
    unsigned char unknown_2d5_;
    unsigned short battleIds_2d6_[4];
};

struct Struct_ov017_021b0bc0_4 {
    char unknown_0_;
    unsigned char isFinished_1_;
    char unknown_2_[2];
    signed char* pNext_4_;
    char unknown_8_;
    unsigned char joinRole_9_;
    char unknown_a_[2];
    unsigned char joiningPlayerIndex_c_;
#if defined(jpn)
    char unknown_d_[0x214 - 0xd];
#else
    char unknown1_d_[0x284 - 0xd];
#endif
    unsigned char isLeaderControllable_284_;
    char unknown_285_[3];
    Struct_ov017_021b0bc0_3* pWorldState_288_;
};

struct Struct_ov017_021b0bc0_5 {
    SafeAllocator unknown_0_;
    char itemTable_14_[0x18];
    void* unknown_2c_;
    int unknown_30_;
    int unknown_34_;
};

// USA: FinishLocalWirelessJoin_ov017_021b0bc0
// JPN: func_ov017_021b1258
extern "C" ARM void FinishLocalWirelessJoin_ov017_021b0bc0(Struct_ov017_021b0bc0_4* joinTask) {
    char itemTable[0x18];
    ItemData_02083508_2 item;
    short targetFacings[4];
    unsigned int fileSize;

    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    LocalWireless_0202b2f0* wireless = (LocalWireless_0202b2f0*)func_0202ae18();
    Struct_ov017_021b0bc0_2* zone = (Struct_ov017_021b0bc0_2*)GetZone3D_02012fe4();
#if defined(jpn)
    Struct_ov017_021b0bc0* var9 = inline_ov017_021b0bc0(zone);
#endif
    UpdateLocalWirelessPlayerCount_0202c288(wireless);

    int isUpdatePlayerControl = 1;
    if (joinTask->pNext_4_ != NULL && *joinTask->pNext_4_ == 10) {
        isUpdatePlayerControl = 0;
    }
    GameObject* protagonist = gameState->GetPartyMemberByIndex(joinTask->joiningPlayerIndex_c_);
    if (protagonist != NULL) {
        SetPartyLeaderObjectIndex_02039880((unsigned char*)protagonist, protagonist->obj3D_.unknown_4_);
    }
    short* targetFacing = targetFacings;
    for (int i = 0; i < 4; i++, targetFacing++) {
        GameObject* partyMember = gameState->GetPartyMemberByIndex(i);
        if (partyMember != NULL) {
            *targetFacing = *(short*)((char*)partyMember + 0xae);
        }
    }

    for (int i = 0; i < 4; i++) {
        if (IsLocalWirelessPlayerJoined_0202c1c0(wireless, i) == 0) {
            continue;
        }
        if (i == GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless)) {
            if (joinTask->isLeaderControllable_284_ == 0) {
                isUpdatePlayerControl = 0;
            }
            RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, isUpdatePlayerControl, 1, 1);
        } else {
            LinkPartyFollowers_ov017_021907dc((int)gameResources, i, 1, isUpdatePlayerControl, 1);
        }
    }

    if (joinTask->joinRole_9_ == 2) {
        targetFacing = targetFacings;
        for (int i = 0; i < 4; i++, targetFacing++) {
            GameObject* partyMember = gameState->GetPartyMemberByIndex(i);
            if (partyMember == NULL) {
                continue;
            }
            if (i == GetPartyLeaderObjectIndex_02039888(partyMember)) {
                continue;
            }
            if (i != 0 && !(partyMember->obj3D_.unknown_0_ & 0x1000)) {
                continue;
            }
            SetFacingInstantly_02033874((Struct_02033834*)partyMember, *targetFacing);
        }
        ClearFlags00(gameResources, 0x40);

        Struct_ov017_021b0bc0_3* worldState = joinTask->pWorldState_288_;
        SetFieldItemSpotSetIndex_020120d4((unsigned char*)gameState, worldState->spotSetIndex_0_);
#if defined(jpn)
        memcpy((char*)gameState + 0x5a7c, worldState->spots_4_, sizeof(worldState->spots_4_));
        memcpy((char*)gameState + 0x5c0c, worldState->dqvcBlock_194_, sizeof(worldState->dqvcBlock_194_));
#else
        memcpy((char*)gameState + 0x5cdc, worldState->spots_4_, sizeof(worldState->spots_4_));
        memcpy((char*)gameState + 0x5e6c, worldState->dqvcBlock_194_, sizeof(worldState->dqvcBlock_194_));
#endif
        memcpy(GetPitfallZoneIdAndPosition_020120a0((char*)gameState, 0), worldState->zoneIdAndPositions_2a4_, sizeof(worldState->zoneIdAndPositions_2a4_));
        func_0201206c(gameState, worldState->unknown_2c4_);
#if defined(jpn)
        inline_ov017_021b0bc0_2(var9, worldState->guestTotal_2c8_);
        inline_ov017_021b0bc0_5(var9, worldState->suiteGuestBits_2cc_);
        inline_ov017_021b0bc0_3(var9, worldState->occupiedSlotCount_2d0_);
        inline_ov017_021b0bc0_4(var9, (unsigned char)worldState->questersRestLevel_2d2_);
        inline_ov017_021b0bc0_6(var9, 0);
#else
        inline_ov017_021b0bc0_2(inline_ov017_021b0bc0(zone), worldState->guestTotal_2c8_);
        inline_ov017_021b0bc0_5(inline_ov017_021b0bc0(zone), worldState->suiteGuestBits_2cc_);
        inline_ov017_021b0bc0_3(inline_ov017_021b0bc0(zone), worldState->occupiedSlotCount_2d0_);
        inline_ov017_021b0bc0_4(inline_ov017_021b0bc0(zone), (unsigned char)worldState->questersRestLevel_2d2_);
        inline_ov017_021b0bc0_6(inline_ov017_021b0bc0(zone), 0);
#endif
        zone->questersRest_840_.starflightStop_1f74_ = worldState->starflightStop_2d4_;
        zone->questersRest_840_.unknown_1f76_ = worldState->unknown_2d5_;
        for (int i = 0; i < 4; i++) {
            GameObject* partyMember = gameState->GetPartyMemberByIndex(i);
            if (partyMember != NULL) {
                SetPartyMemberBattleId_02053f7c((PartyMember_02053f7c_3*)partyMember, worldState->battleIds_2d6_[i], 1);
            }
        }

        void* flagManager = func_0205ec34();
        ClearFlagRange_0206dfe8(flagManager, 0x38e, 0x3e8);
        ClearFlagRange_0206dfe8(flagManager, 0x79e, 0x2bc);
        func_0206e70c((char*)flagManager);
        ApplyStoryRecord_0206df14((unsigned char*)flagManager);
        gameState->SetDayTimer(func_020103e8(gameState));
        LightingManager* lightingManager = LightingManager::GetInstance();
        lightingManager->dayNightTimer_ = gameState->GetDayTimer();
        lightingManager->timeOfDayIndex_ = gameState->GetTimeOfDay();
        func_ov017_0219bcac(1);
        GetZoneEntry_0200fd0c(gameState)[0xa] = 0;
        GetQuestManager_02094d6c();
        func_020965f8();

        InitItemTable_020de824(itemTable);
        func_020de848(itemTable);
        InitItemData_020de1d4(&item);
        BackgroundLoader::AddLockGlobal();
#if defined(jpn)
        void* fileData = func_020e08f0(8, &fileSize);
#else
        void* fileData = ExtractFileFromGP2((const char*)(data_020f2a18), (const char*)(data_020f2a0c), (unsigned int*)(&fileSize));
#endif
        if (fileData != NULL) {
            func_020def44((int)&item, (int)fileData, fileSize, 0x5612);
        }
        BackgroundLoader::RemoveLockGlobal();
        Struct_ov017_021b0bc0_5 itemContext;
        InitItemTable_020de824(itemContext.itemTable_14_);
        ResetItemContext_0207cbe8((char*)&itemContext);
        ResetItemContext_0207cbe8((char*)&itemContext);
        RecordObtainedItem_0207cc18(&itemContext, &item);
        AddItemToBag_020a095c((ItemBag_0207cf30_4*)GetParty_02010828(gameState), 0x5612, 1);
    } else if (joinTask->joinRole_9_ == 0) {
        func_020dbc5c((char*)gameResources, joinTask->joiningPlayerIndex_c_);
        unsigned char* memberObjectIndices = (unsigned char*)GetParty_02010828(gameState) + 0xf78;
        for (int i = 0; i < 4; i++, memberObjectIndices++) {
            unsigned char memberObjectIndex = *memberObjectIndices;
            if (memberObjectIndex != GetOwnPartyLeaderObjectIndex_020100b0(gameState)) {
                SendObjectPosition_ov017_021cee78(memberObjectIndex, 0);
            }
        }
    }

    RebuildPartyOrders_ov017_02191234(gameResources);
    joinTask->isFinished_1_ = 1;
}

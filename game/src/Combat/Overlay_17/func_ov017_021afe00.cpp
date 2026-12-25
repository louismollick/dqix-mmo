#include <globaldefs.h>
#include "Combat/SearchEntry.h"
#include "GameState/GameState.h"
#include "Resource/Brightness.h"
#include "NitroSDK/Graphics.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct LocalWireless_0202b2f0;
struct LocalWireless_0202c1a4;
struct ZoneFeatures_0201e830;
struct AllocatorUnion;

struct Struct_ov017_021afe00_3 {
#if defined(jpn)
    char unknown_0_[0x1a6];
#else
    char unknown_0_[0x1b2];
#endif
    unsigned short battleId_1b2_;
};

struct Struct_ov017_021afe00_4 {
    unsigned char spotSetIndex_0_;
    char unknown_1_[3];
    char spots_4_[0x190];
    char dqvcBlock_194_[0x110];
    char zoneIdAndPositions_2a4_[0x20];
    unsigned int unknown_2c4_;
    unsigned int guestTotal_2c8_;
    unsigned int suiteGuestBits_2cc_;
    unsigned short occupiedSlotCount_2d0_;
    unsigned short questersRestLevel_2d2_;
    unsigned char starflightStop_2d4_;
    unsigned char unknown_2d5_;
    unsigned short battleIds_2d6_[4];
};

struct Struct_ov017_021afe00_5 {
    char unknown_0_[4];
    signed char* pNext_4_;
    char unknown_8_;
    unsigned char joinRole_9_;
    unsigned char step_a_;
    unsigned char isJoining_b_;
    unsigned char joiningPlayerIndex_c_;
    char unknown_d_[0x1b - 0xd];
    unsigned char playerStates_1b_[0x38 - 0x1b];
    unsigned int savedDisplayFlags_38_;
    int savedBrightness_3c_;
    unsigned short savedClearColor_40_;
    unsigned char isDisplaySaved_42_;
#if defined(jpn)
    char unknown_43_[0x218 - 0x43];
#else
    char unknown_43_[0x288 - 0x43];
#endif
    Struct_ov017_021afe00_4* pWorldState_288_;
};

struct Struct_ov017_021afe00 {
    char unknown_0_[0x1b34];
    unsigned int guestTotal_1b34_;
    unsigned int occupiedSlotCount_1b38_;
    unsigned int questersRestLevel_1b3c_;
    char unknown_1b40_[0x1b48 - 0x1b40];
    unsigned int suiteGuestBits_1b48_;
    char unknown_1b4c_[0x1b62 - 0x1b4c];
    unsigned char hasReceivedGuestRecords_1b62_;
};

struct Struct_ov017_021afe00_2 {
    unsigned char isFollowingMap_0_;
};

extern "C" void* func_0202ae18();
extern "C" void* GetZone3D_02012fe4();
extern "C" void StopGesture_020531f0(void* gameObject);
extern "C" void SendPartyMemberHeldItems_ov017_021cff8c(int memberIndex, int isForced);
extern "C" void SendJoinLeaveProgress_ov017_021d0b30(int progressCode, int joiningPlayerIndex, int joiningPlayerName);

extern "C" int IsLocalWirelessPlayerJoined_0202c1c0(LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4* wireless);
extern "C" unsigned short GetZoneClearColor_0201e830(ZoneFeatures_0201e830* zoneFeatures);
extern "C" void Set3DClearColorAndDepth_020c5588(int color, int alpha, int depth, int polygonId, int isFogEnabled);
extern "C" int IsPerformingGesture_020535c8(signed char* gameObject);
extern "C" int GetEquipMenu_ov017_021a193c(int* equipMenuTask);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void* GetPitfallZoneIdAndPosition_020120a0(char* gameState, unsigned int diggerObjectIndex);
extern "C" unsigned int func_02012078(void* arg0);
extern "C" void StopFollowingTreasureMap_020116c8(void* gameState);
extern "C" void RestartMapDisplay_020dc2d0(int modeOverride);

extern AllocatorUnion gMainHeap_02114e20;

// USA: PreparePlayerJoin_ov017_021afe00
extern "C" ARM int PreparePlayerJoin_ov017_021afe00(Struct_ov017_021afe00_5* joinTask) {
    GameState* gameState = GameState::GetInstance();
    LocalWireless_0202b2f0* wireless = (LocalWireless_0202b2f0*)func_0202ae18();
    for (int i = 0; i < 4; i++) {
        if (IsLocalWirelessPlayerJoined_0202c1c0(wireless, i) == 0) {
            continue;
        }
        if (i == GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless)) {
            continue;
        }
        Struct_0202b2f0_2* playerRecord = GetLocalWirelessPlayerRecord_0202c178(wireless, i);
        if (playerRecord == 0) {
            continue;
        }
        if (playerRecord->unknown_2_0_ == 0) {
            return joinTask->step_a_;
        }
    }
    joinTask->isJoining_b_ = 1;
    char* zone = (char*)GetZone3D_02012fe4();
    GameResources* gameResources;
#if defined(jpn)
    Struct_ov017_021afe00* questersRest = (Struct_ov017_021afe00*)(zone + 0x860);
#else
    Struct_ov017_021afe00* questersRest = (Struct_ov017_021afe00*)(zone + 0x840);
#endif
    if (joinTask->joinRole_9_ != 2) {
        gameResources = GetGameResources();
        if (IsBrightnessTransitionActive(gameResources) != 0) {
            return 1;
        }
        joinTask->savedBrightness_3c_ = GetBrightness((GameResources*)gameResources, false);
        if (IsBrightnessOutsideValidRange((GameResources*)gameResources, false) != 0) {
            joinTask->isDisplaySaved_42_ = 1;
            DISPCNT = (DISPCNT & ~0x1f00) | 0x100;
            char* currentZone = (char*)GetZone3D_02012fe4();
            if (currentZone != 0) {
#if defined(jpn)
                ZoneFeatures_0201e830* zoneFeatures = (ZoneFeatures_0201e830*)(currentZone + 0x8c);
#else
                ZoneFeatures_0201e830* zoneFeatures = (ZoneFeatures_0201e830*)(currentZone + 0x6c);
#endif
                if (zoneFeatures != 0) {
                    joinTask->savedClearColor_40_ = GetZoneClearColor_0201e830(zoneFeatures);
                }
            }
            int clearColor = 0;
            if (joinTask->savedBrightness_3c_ == 0x10) {
                clearColor = 0x7fff;
            }
            Set3DClearColorAndDepth_020c5588(clearColor, 0x1f, 0x7fff, 0, 0);
            joinTask->savedDisplayFlags_38_ = GetFlags04(gameResources);
            ClearFlags04(gameResources, 0xffffffff);
            SetFlags04(gameResources, 0x8de);
            SetMainBrightness(gameResources, 0, 2);
        }
        for (int i = 0; i < 4; i++) {
            GameObject* partyMember = gameState->GetPartyMemberByIndex(i);
            if (partyMember != 0) {
                if (IsPerformingGesture_020535c8((signed char*)partyMember) != 0) {
                    StopGesture_020531f0(partyMember);
                }
            }
        }
        if (joinTask->pNext_4_ != 0) {
            if (*joinTask->pNext_4_ == 2) {
#if defined(jpn)
                if (GetEquipMenu_ov017_021a193c(*(int**)((char*)GetGameResources() + 0x34f8)) != 0) {
#else
                if (GetEquipMenu_ov017_021a193c(*(int**)((char*)GetGameResources() + 0x3708)) != 0) {
#endif
                    DISPCNT = (DISPCNT & ~0x1f00) | 0x700;
                }
            } else {
                DISPCNT = (DISPCNT & ~0x1f00) | 0x100;
            }
        } else {
            DISPCNT = (DISPCNT & ~0x1f00) | 0x100;
        }
    }
    if (joinTask->joinRole_9_ == 1) {
        SendPartyMemberHeldItems_ov017_021cff8c(GetProtagonistObjectIndex_020100a8(gameState), 0);
    }
    if (joinTask->joinRole_9_ == 2 || joinTask->joinRole_9_ == 0) {
        joinTask->pWorldState_288_ = (Struct_ov017_021afe00_4*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x2e0);
    }
    if (joinTask->joinRole_9_ == 0) {
        Struct_ov017_021afe00_4* worldState = joinTask->pWorldState_288_;
        if (joinTask->pWorldState_288_ != 0) {
#if defined(jpn)
            worldState->spotSetIndex_0_ = *(unsigned char*)((char*)gameState + 0x5a7a);
            memcpy(worldState->spots_4_, (char*)gameState + 0x5a7c, 0x190);
            memcpy(worldState->dqvcBlock_194_, (char*)gameState + 0x5c0c, 0x110);
#else
            worldState->spotSetIndex_0_ = *(unsigned char*)((char*)gameState + 0x5cda);
            memcpy(worldState->spots_4_, (char*)gameState + 0x5cdc, 0x190);
            memcpy(worldState->dqvcBlock_194_, (char*)gameState + 0x5e6c, 0x110);
#endif
            memcpy(worldState->zoneIdAndPositions_2a4_, GetPitfallZoneIdAndPosition_020120a0((char*)gameState, 0), 0x20);
            worldState->unknown_2c4_ = func_02012078(gameState);
            worldState->guestTotal_2c8_ = questersRest->guestTotal_1b34_;
            worldState->occupiedSlotCount_2d0_ = questersRest->occupiedSlotCount_1b38_;
            worldState->questersRestLevel_2d2_ = questersRest->questersRestLevel_1b3c_;
            worldState->suiteGuestBits_2cc_ = questersRest->suiteGuestBits_1b48_;
#if defined(jpn)
            worldState->starflightStop_2d4_ = *(unsigned short*)(zone + 0x27f4);
            worldState->unknown_2d5_ = *(unsigned short*)(zone + 0x27f6);
#else
            worldState->starflightStop_2d4_ = *(unsigned short*)(zone + 0x27b4);
            worldState->unknown_2d5_ = *(unsigned short*)(zone + 0x27b6);
#endif
            for (int i = 0; i < 4; i++) {
                Struct_ov017_021afe00_3* partyMember = (Struct_ov017_021afe00_3*)gameState->GetPartyMemberByIndex(i);
                if (partyMember != 0) {
                    worldState->battleIds_2d6_[i] = partyMember->battleId_1b2_;
                } else {
                    worldState->battleIds_2d6_[i] = 0;
                }
            }
        }
    }
    if (joinTask->joinRole_9_ == 0) {
        memset(&joinTask->playerStates_1b_[0], 0, 4);
        for (int i = 0; i < 4; i++) {
            GameObject* gameObject = gameState->GetGameObjectByIndex(i);
            if (gameObject != 0) {
                if ((gameObject->obj3D_.unknown_0_ & 0x200) != 0) {
                    joinTask->playerStates_1b_[i] = 1;
                } else {
                    joinTask->playerStates_1b_[i] = 2;
                }
            }
        }
        joinTask->playerStates_1b_[joinTask->joiningPlayerIndex_c_] = 1;
        return 2;
    }
    if (joinTask->joinRole_9_ == 2) {
        questersRest->hasReceivedGuestRecords_1b62_ = 0;
    }
    Struct_ov017_021afe00_2* grotto = (Struct_ov017_021afe00_2*)gameState->GetGrottoStruct();
    if (grotto->isFollowingMap_0_ != 0 && joinTask->joinRole_9_ == 2) {
        StopFollowingTreasureMap_020116c8(gameState);
        RestartMapDisplay_020dc2d0(0);
    }
    SendJoinLeaveProgress_ov017_021d0b30(1, 0, 0);
    return 3;
}

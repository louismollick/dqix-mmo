#include "host.h"
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Grotto/Main/GrottoStruct.h"
#include "Resource/GameResources.h"
#include "NitroSDK/Memory.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "std_library_functions.h"







struct Struct_020a99d0_3 {
    unsigned short unknown_0_[70];
    unsigned char unknown_8c_[0x15f];
    unsigned char unknown_1eb_[0xd5];
    unsigned short unknown_2c0_[6];
    unsigned char unknown_2cc_[102];
    unsigned char unknown_332_;
};

struct Struct_020a95a4_7 {
    signed char unknown_0_0_ : 6;
    unsigned char unknown_1_[0x23c - 1];
};

struct Struct_020a95a4_8 {
    unsigned char unknown_0_[0x1d4];
    unsigned char unknown_1d4_[0xe04 - 0x1d4];
    unsigned char unknown_e04_[0x128];
    unsigned char unknown_f2c_[0xf68 - 0xf2c];
    int depositedGold_f68_;
    int gold_f6c_;
    int extraRosterSlots_f70_;
    int miniMedalsHandedInCount_f74_;
    unsigned char unknown_f78_[5];
    unsigned char npcCompanionKind_f7d_;
    unsigned char unknown_f7e_[2];
    Struct_020a95a4_7 pattyMembers_f80_[13];
    unsigned char pattyMemberCount_2c8c_;
    unsigned char trickSlots_2c8d_[7];
    unsigned int returnZoneId_2c94_;
};

struct Struct_020a95a4 {
    unsigned char unknown_0_[0xd98];
    unsigned char unknown_d98_[0xd98];
    unsigned char unknown_1b30_[4];
    int unknown_1b34_;
    int unknown_1b38_;
    int unknown_1b3c_;
    unsigned char unknown_1b40_[4];
    int unknown_1b44_;
    int suiteGuestBits_1b48_;
    int suiteGuestEventBits_1b4c_;
    int ownSuiteGuestBits_1b50_;
    int ownSuiteGuestEventBits_1b54_;
    unsigned char unknown_1b58_[9];
    unsigned char hasNewSuiteGuest_1b61_;
};

struct Struct_020a95a4_2 {
    unsigned short unknown_0_;
    unsigned char unknown1_2_[0x840 - 2];
    Struct_020a95a4 questersRest_840_;
    unsigned char unknown_23a4_[0x2774 - 0x23a4];
    Vector3i shipPosition_2774_;
    int shipRotation_2780_;
    short shipFeatureId_2784_;
    unsigned short shipZoneId_2786_;
    unsigned char isShipAtSea_2788_;
    unsigned char unknown_2789_[0x2794 - 0x2789];
    int stepsUntilEncounter_2794_;
    Vector3i unknown_2798_;
    int unknown_27a4_;
    short unknown_27a8_;
    unsigned short unknown_27aa_;
    unsigned char unknown_27ac_;
    unsigned char unknown_27ad_[3];
    int unknown_27b0_;
    unsigned short starflightStop_27b4_;
    unsigned short unknown_27b6_;
    unsigned char unknown_27b8_[0x27d0 - 0x27b8];
    unsigned char starflightDepartureCount_27d0_;
    unsigned char unknown_27d1_;
    unsigned short unknown_27d2_;
    unsigned short unknown_27d4_;
};

struct Struct_ov031_0224e6e0 {
    int unknown_0_;
    unsigned char unknown_4_[0x100d - 4];
    unsigned char playerCount_100d_;
};

struct Struct_020a95a4_3 {
    unsigned char unknown_0_[0xa0];
    unsigned char unknown_a0_[0x178 - 0xa0];
    unsigned char unknown_178_[0x330];
    unsigned char acceptedQuestBits_4a8_[0x1a];
};

struct Struct_02109bf4_7 {
    unsigned char unknown_0_[0xc8];
    unsigned char unknown_c8_0_ : 1;
    unsigned char unknown_c8_1_ : 1;
    unsigned char isMusicStopBlocked_c8_2_ : 1;
};

struct Struct_020a9eb8 {
    unsigned char numMaps_0_;
    unsigned char unknown_1_;
    TreasureMapMetadata maps_2_[99];
};

struct Struct_020a9eb8_2 {
    unsigned char unknown_0_[0x3e4];
    float savedDayTimer_3e4_;
    unsigned char unknown1_3e8_[0x569c - 0x3e8];
    unsigned char profile_569c_[0x7c];
    unsigned char unknown_5718_[0x5cc8 - 0x5718];
    unsigned char errorType_5cc8_;
    unsigned char unknown_5cc9_[7];
    unsigned char openedChestBits_5cd0_[10];
    unsigned char spotSetIndex_5cda_;
    unsigned char unknown_5cdb_;
    unsigned char spots_5cdc_[0x190];
    unsigned char dqvcBlock_5e6c_[0x110];
    int fontDataSize_5f7c_;
    unsigned char messageText_5f80_[0x200];
    unsigned char fontData_6180_[0x200];
    unsigned char unknown_6380_[0x63dc - 0x6380];
    unsigned char unknown_63dc_;
    unsigned char unknown_63dd_[0x64f4 - 0x63dd];
    Struct_020a9eb8 treasureMaps_64f4_;
    unsigned char unknown_6fca_[2];
    unsigned char exploredTileBitmaps_6fcc_[0x200];
    unsigned int unknown_71cc_;
    unsigned char unknown_71d0_[0x71fc - 0x71d0];
    unsigned char playTimeRecords_71fc_[0x2c4];
    unsigned char unknown_74c0_[0x74fe - 0x74c0];
    struct Struct_020a9eb8_3 { unsigned char unknown_0_[6]; } playerId_74fe_;
    unsigned char records_7504_[0xec];
    unsigned char monsterListEntries_75f0_[0x4d0];
    unsigned char alchemyData_7ac0_[0x3b4];
    int savedReturnZoneId_7e74_;
};

struct Struct_020a95a4_5 {
    unsigned char unknown_0_[0x454];
    unsigned char heldItems_454_[0x10];
};

struct ActiveZone_020fdd44 {
    unsigned short zoneId_0_;
    unsigned short unknown_2_0_ : 4;
    unsigned short unknown_2_4_ : 12;
    unsigned short openDoorMask_4_;
};

struct NPCManager_0203dce4_2;
struct Position_02028460_3;
struct Struct_0203e524 {
    short unknown_0_, unknown_2_, unknown_4_;
};
struct Struct_02087574;
struct Struct_02087574_2 {
    unsigned char unknown_0_[0x14];
};

struct Struct_020a95a4_6 {
    Struct_020a95a4_7 pattyMembers_0_[13];
    unsigned char pattyMemberCount_1d0c_;
    unsigned char ownPartyOrder_1d0d_[4];
    unsigned char ownPartyCount_1d11_;
    struct Struct_01ff85b8 { unsigned char unknown_0_[0x12]; } heldItems_1d12_[4];
    unsigned char unknown_1d5a_[2];
    unsigned char itemBag_1d5c_[0x1d4];
    unsigned short equipmentItemIds_1f30_[0x3f0];
    unsigned char equipmentCounts_2710_[0x3f0];
    unsigned char unknown_2b00_[8];
    unsigned char importantBag_2b08_[0x128];
    int gold_2c30_;
    int depositedGold_2c34_;
    int extraRosterSlots_2c38_;
    int miniMedalsHandedInCount_2c3c_;
    int unknown_2c40_;
    unsigned char trickSlots_2c44_[7];
    unsigned char unknown_2c4b_;
    unsigned short returnZoneId_2c4c_;
    unsigned short unknown_2c4e_;
    unsigned short zoneIdAndPosition_2c50_[4];
    unsigned char musicVolumeLevel_2c58_;
    unsigned char soundEffectVolumeLevel_2c59_;
    unsigned char npcCompanionKind_2c5a_;
    unsigned char unknown_2c5b_;
    unsigned short shipZoneId_2c5c_;
    short shipFeatureId_2c5e_;
    Vector3i shipPosition_2c60_;
    int shipRotation_2c6c_;
    int stepsUntilEncounter_2c70_;
    unsigned char isShipAtSea_2c74_;
    unsigned char starflightStop_2c75_;
    unsigned char unknown_2c76_;
    unsigned char starflightDepartureCount_2c77_;
    Struct_020a9eb8_2::Struct_020a9eb8_3 playerId_2c78_;
    unsigned char unknown_2c7e_[2];
    int suiteGuestBits_2c80_;
    int suiteGuestEventBits_2c84_;
    unsigned char acceptedQuestBits_2c88_[0x1a];
    unsigned char isGuestSave_2ca2_;
    unsigned char unknown_2ca3_[5];
};

struct Struct_020a9eb8_4 {
    int checksum_0_;
    struct Struct_020a9eb8_5 {
        unsigned char isQuickSave_0_;
        unsigned char hasSave_1_;
        unsigned char unknown_2_[2];
        char formatVersion_4_[8];
        float dayTimer_c_;
    } payload_4_;
};

struct Struct_020a9eb8_6 {
    int chapter_0_;
    int step_4_;
    int subStep_8_;
    int progress_c_;
    Struct_020a99d0_3 flagManager_10_;
};

struct Struct_020a9eb8_7 {
    unsigned char spotSetIndex_0_;
    unsigned char unknown_1_[3];
    unsigned char spots_4_[0x190];
};

struct Struct_020a9eb8_8 {
    unsigned char lastGuestRecords_0_[0xd98];
    int occupiedSlotCount_d98_;
    int guestTotal_d9c_;
    int unknown_da0_;
    unsigned short questersRestLevel_da4_;
    unsigned char hasNewSuiteGuest_da6_;
    unsigned char unknown_da7_;
};

struct Struct_020a9eb8_9 {
    unsigned char messageText_0_[0x200];
    unsigned char fontData_200_[0x200];
    int fontDataSize_400_;
};

struct Struct_020a9eb8_10 {
    unsigned short zoneId_0_;
    unsigned short rotationY_2_;
    Vector3i position_4_;
    unsigned short brokenPotOrBarrelMask_10_;
    unsigned short openDoorMask_12_;
    unsigned char isMusicStopBlocked_14_;
    unsigned char nearestNPCId_15_;
    Struct_0203e524 nearestNPCPosition_16_;
};

struct Struct_020a9eb8_11 {
    unsigned char exploredTileBitmaps_0_[0x200];
    unsigned int unknown_200_;
    unsigned char openedChestBits_204_[10];
};

struct Struct_020a9eb8_12 {
    unsigned short hasRecords_0_;
    unsigned short recordCount_2_;
    Struct_02087574_2 records_4_[3];
};

struct Struct_020a9eb8_13 {
    unsigned int checksum_0_;
    Struct_020a95a4_6 partyData_4_;
    Struct_020a9eb8_6 storyData_2cac_;
    unsigned char questState_2ff0_[0xa0];
    unsigned char questRecords_3090_[0x330];
    Struct_020a9eb8_7 fieldItemSpotData_33c0_;
    unsigned char monsterListEntries_3554_[0x4d0];
    unsigned char alchemyData_3a24_[0x3b4];
    unsigned char records_3dd8_[0xec];
    unsigned char firstGuestRecords_3ec4_[0xd98];
    Struct_020a9eb8_8 unknown_4c5c_;
    Struct_020a9eb8_9 messages_5a04_;
    Struct_020a9eb8 treasureMaps_5e08_;
    unsigned char unknown_68de_[2];
    unsigned char profile_68e0_[0x7c];
    Struct_020a9eb8_10 zoneEntry_695c_;
    unsigned char playTimeRecords_6978_[0x2c4];
    unsigned char dqvcBlock_6c3c_[0x110];
    Struct_020a9eb8_11 unknown_6d4c_;
    unsigned char unknown_6f5c_[4];
};

struct Struct_020a9eb8_14 {
    unsigned char unknown_0_[0x84];
    Struct_020a9eb8_13 body_84_;
};

struct Struct_020a9eb8_15 {
    unsigned char unknown_0_;
    Struct_020a9eb8_14* saveBuffer_4_;
};

extern "C" int ComputeCRC32_01ff85b8(void* bytes, int length);
extern "C" Struct_020a95a4_2* GetZone3D_02012fe4(void);
extern "C" Struct_ov031_0224e6e0* func_0202ae18(void);
extern "C" Struct_020a99d0_3* func_0205ec34(void);
extern "C" int IsLocalWirelessGuest_0202c540(Struct_ov031_0224e6e0* wireless);
extern "C" int IsNotLocalWirelessGuest_0202c508(Struct_ov031_0224e6e0* wireless);
extern "C" int WriteSaveMemory_02075acc(int offset, void* source, unsigned int length, int isAsync);
extern "C" void BuildPattyMember_020830cc(Struct_020a95a4_5* memberData, Struct_020a95a4_7* pattyMember);
extern "C" void LoadFileTables_020a0c0c(void);
extern "C" void ReleaseFileTablesForSpace_020a0cc4(unsigned int neededSize);

extern "C" Struct_020a95a4_3* GetQuestManager_02094d6c(void);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" int GetLocalWirelessState_0202ba00(int* wireless);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);
extern "C" Struct_020a95a4_5* func_02053c6c(unsigned char* arg0);
extern "C" unsigned short* GetEquipmentBagItemIds_0207c5f8(unsigned char* bag, unsigned int category);
extern "C" unsigned char* GetEquipmentBagCounts_0207c60c(void* bag, unsigned int category);
extern "C" short GetEquipmentBagCapacity_0207c620(unsigned char* bag, unsigned int category);
extern "C" unsigned char func_0207c694(unsigned char* arg0, unsigned int arg1);
extern "C" unsigned short* GetPitfallZoneIdAndPosition_020120a0(char* gameState, unsigned int diggerObjectIndex);
extern "C" unsigned char GetMusicVolumeLevel_0209ca98(char* manager);
extern "C" unsigned char GetSoundEffectVolumeLevel_0205ea18(unsigned char* manager);
extern "C" int GetStoryChapter_0201079c(char* gameState);
extern "C" int GetStoryStep_020107d0(char* gameState);
extern "C" int GetStorySubStep_02010804(char* gameState);
extern "C" int GetStoryProgress_0201081c(char* gameState);
extern "C" void AddElapsedPlayTime_020ac4f8(int isMultiplayerTimeIncluded);
extern "C" int func_0201b588(int arg0);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern "C" int GetOwnPartyOrder_02011494(char* gameState, void* outOwnPartyOrder);
extern "C" void func_020a99d0(Struct_020a99d0_3* arg0, Struct_020a99d0_3* arg1);
extern "C" int WriteWifiSaveBlock_020ac7b4(int isSecondCopy);
extern "C" void SendReturnZone_ov017_021d0d58(void);
extern "C" ActiveZone_020fdd44* GetActiveZones_02027ca4(void);
extern "C" ActiveZone_020fdd44* FindActiveZone_02028bd0(ActiveZone_020fdd44* zones, int zoneId);
extern "C" NPCManager_0203dce4_2* GetNPCManager_0203cf4c(void);
extern "C" int func_0203e524(NPCManager_0203dce4_2* arg0, Position_02028460_3* arg1, Struct_0203e524* arg2);
extern "C" Struct_02087574_2* func_02087574(Struct_02087574* arg0, int arg1);

extern char data_020f1bf0[];
extern AllocatorUnion gMainHeap_02114e20;
extern Struct_02109bf4_7 gMusicManager_02109bf4;
extern unsigned char gSoundEffectManager_02108760[];

static inline int inline_020a9eb8(void* arg0, unsigned int arg1) {
    return ComputeCRC32_01ff85b8((unsigned char*)arg0 + 4, arg1 - 4);
}

// Nonzero while the save writer targets an in-memory slot.
extern int data_02108e00;

// Server Visits skip the pre-join save that normally fills the guest's
// own suite fields. Keep the announcement with them for guest confessions.
static unsigned char homeSuiteAnnouncement;

void RememberHomeSuite()
{
    auto& inn = GetZone3D_02012fe4()->questersRest_840_;
    inn.ownSuiteGuestBits_1b50_ = inn.suiteGuestBits_1b48_;
    inn.ownSuiteGuestEventBits_1b54_ = inn.suiteGuestEventBits_1b4c_;
    homeSuiteAnnouncement = inn.hasNewSuiteGuest_1b61_;
}

// USA: WriteSaveData_020a9eb8
extern "C" ARM int WriteSaveData_020a9eb8(Struct_020a9eb8_15* progress, Struct_020a9eb8_13* scratchBuffer, unsigned int saveOptions, int isQuickSave) {
    GameState* gameState;
    Struct_020a99d0_3* flagManager;
    Struct_020a95a4_3* questManager;
    Struct_020a95a4_8* party;
    bool isReturnZoneUpdated;
    unsigned short previousReturnZoneId;
    int isGuestSave;
    int i;
    int entryOffset;
    int j;
    int pattyMemberIndex;
    int k;
    Struct_020a95a4_3* questManagerForQuestBits;
    Struct_ov031_0224e6e0* wirelessForParty;
    int isGuest;
    int ownPartyCount;
    const bool portable = data_02108e00 == (int)(gSaveMemory + 0x8000);
    gameState = GameState::GetInstance();
    Struct_020a95a4_2* zone = GetZone3D_02012fe4();
    Struct_ov031_0224e6e0* wireless = func_0202ae18();
    flagManager = func_0205ec34();
    questManager = GetQuestManager_02094d6c();
    party = static_cast<Struct_020a95a4_8*>(GetParty_02010828(gameState));
    reinterpret_cast<Struct_020a9eb8_2*>(gameState)->errorType_5cc8_ = 1;

    isReturnZoneUpdated = false;
    previousReturnZoneId = 0;
    if ((saveOptions & 1) || (saveOptions & 8)) {
        isReturnZoneUpdated = true;
        if (IsLocalWirelessOn_0202b7d8(&wireless->unknown_0_)) {
            if (IsLocalWirelessGuest_0202c540(wireless)) {
                isReturnZoneUpdated = false;
            }
        }
        if (saveOptions & 8) {
            isReturnZoneUpdated = true;
        }
        if (isReturnZoneUpdated) {
            if (func_0206dfb0((int)flagManager, flagManager->unknown_8c_, 0x113c)) {
                previousReturnZoneId = party->returnZoneId_2c94_;
            }
            party->returnZoneId_2c94_ = zone->unknown_0_;
            if (saveOptions & 8) {
                party->returnZoneId_2c94_ = 0x6d;
            }
        }
    }

    Struct_020a9eb8_2* gameStateForDayTimer = reinterpret_cast<Struct_020a9eb8_2*>(GameState::GetInstance());
    Struct_020a9eb8_4 header;
    strcpy(header.payload_4_.formatVersion_4_, data_020f1bf0);
    isGuest = saveOptions & 4;
    float dayTimer;
    if (isGuest) {
        dayTimer = gameStateForDayTimer->savedDayTimer_3e4_;
    } else {
        dayTimer = reinterpret_cast<GameState*>(gameStateForDayTimer)->GetDayTimer();
    }
    header.payload_4_.dayTimer_c_ = dayTimer;
    if (!isGuest) {
        gameStateForDayTimer->savedDayTimer_3e4_ = dayTimer;
    }
    header.payload_4_.isQuickSave_0_ = isQuickSave != 0;
    header.payload_4_.hasSave_1_ = 1;
    header.checksum_0_ = inline_020a9eb8(&header, sizeof(header));
    WriteSaveMemory_02075acc(0x10, &header, sizeof(header), 0);
    WriteWifiSaveBlock_020ac7b4(0);

    char* fileOrigin = (char*)scratchBuffer - 0x84;
    isGuestSave = 0;
    if (isQuickSave == 0 && (saveOptions & 0x10)) {
        isGuestSave = 1;
    }

    {
        Struct_020a95a4_6* source;
        Struct_020a95a4_2* zone;
        GameState* gameState = GameState::GetInstance();
        Struct_020a95a4_8* partyToSave = static_cast<Struct_020a95a4_8*>(GetParty_02010828(gameState));
        wirelessForParty = func_0202ae18();
        zone = GetZone3D_02012fe4();
        GetGameResources();
        questManagerForQuestBits = GetQuestManager_02094d6c();
        ReleaseFileTablesForSpace_020a0cc4(sizeof(Struct_020a95a4_6));
        source = (Struct_020a95a4_6*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, sizeof(Struct_020a95a4_6));
        if (!source && portable) return 0;
        if (source != NULL) {
            memset(source, 0, sizeof(Struct_020a95a4_6));
            Struct_020a9eb8_2::Struct_020a9eb8_3 playerId;
            unsigned char ownPartyOrder[4];
            ownPartyCount = GetOwnPartyOrder_02011494((char*)gameState, ownPartyOrder);
            memcpy(source->pattyMembers_0_, partyToSave->pattyMembers_f80_, partyToSave->pattyMemberCount_2c8c_ * sizeof(Struct_020a95a4_7));
            for (k = 0; k < ownPartyCount; k++) {
                pattyMemberIndex = k + partyToSave->pattyMemberCount_2c8c_;
                GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, ownPartyOrder[k]);
                if (partyMember != NULL) {
                    Struct_020a95a4_5* memberData = func_02053c6c((unsigned char*)partyMember);
                    if (memberData != NULL) {
                        BuildPattyMember_020830cc(memberData, &source->pattyMembers_0_[pattyMemberIndex]);
                    }
                }
            }
            source->pattyMemberCount_1d0c_ = partyToSave->pattyMemberCount_2c8c_;
            for (j = 0; j < ownPartyCount; j++) {
                GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, ownPartyOrder[j]);
                if (partyMember != NULL) {
                    memcpy(&source->heldItems_1d12_[j], func_02053c6c((unsigned char*)partyMember)->heldItems_454_, 0x10);
                }
            }
            memcpy(source->ownPartyOrder_1d0d_, ownPartyOrder, 4);
            source->ownPartyCount_1d11_ = ownPartyCount;
            if (GetProtagonistObjectIndex_020100a8(gameState) != 0 || IsLocalWirelessGuest_0202c540(wirelessForParty) != 0) {
                source->ownPartyOrder_1d0d_[0] = 0;
                source->ownPartyCount_1d11_ = 1;
            }
            memcpy(source->itemBag_1d5c_, partyToSave->unknown_0_, sizeof(partyToSave->unknown_0_));
            entryOffset = 0;
            for (i = 0; i < 8; i++) {
                unsigned short* itemIds = GetEquipmentBagItemIds_0207c5f8(partyToSave->unknown_1d4_, i);
                unsigned char* counts = GetEquipmentBagCounts_0207c60c(partyToSave->unknown_1d4_, i);
                short capacity = GetEquipmentBagCapacity_0207c620(partyToSave->unknown_1d4_, i);
                memcpy(&source->equipmentItemIds_1f30_[entryOffset], itemIds, capacity * 2);
                memcpy(&source->equipmentCounts_2710_[entryOffset], counts, capacity);
                entryOffset += capacity;
                source->unknown_2b00_[i] = func_0207c694(partyToSave->unknown_1d4_, i);
            }
            memcpy(source->importantBag_2b08_, partyToSave->unknown_e04_, sizeof(partyToSave->unknown_e04_));
            source->gold_2c30_ = partyToSave->gold_f6c_;
            source->depositedGold_2c34_ = partyToSave->depositedGold_f68_;
            source->extraRosterSlots_2c38_ = partyToSave->extraRosterSlots_f70_;
            source->miniMedalsHandedInCount_2c3c_ = partyToSave->miniMedalsHandedInCount_f74_;
            source->unknown_2c40_ = 0;
            memcpy(source->trickSlots_2c44_, partyToSave->trickSlots_2c8d_, sizeof(partyToSave->trickSlots_2c8d_));
            Struct_020a9eb8_2* gameStateView = reinterpret_cast<Struct_020a9eb8_2*>(gameState);
            if (isReturnZoneUpdated) {
                source->returnZoneId_2c4c_ = partyToSave->returnZoneId_2c94_;
                gameStateView->savedReturnZoneId_7e74_ = partyToSave->returnZoneId_2c94_;
                if (IsNotLocalWirelessGuest_0202c508(wirelessForParty)) {
                    SendReturnZone_ov017_021d0d58();
                }
            } else {
                source->returnZoneId_2c4c_ = gameStateView->savedReturnZoneId_7e74_;
            }
            source->unknown_2c4e_ = 0;
            unsigned short* zoneIdAndPosition = GetPitfallZoneIdAndPosition_020120a0((char*)gameState, GetProtagonistObjectIndex_020100a8(gameState));
            source->zoneIdAndPosition_2c50_[0] = zoneIdAndPosition[0];
            source->zoneIdAndPosition_2c50_[1] = zoneIdAndPosition[1];
            source->zoneIdAndPosition_2c50_[2] = zoneIdAndPosition[2];
            source->zoneIdAndPosition_2c50_[3] = zoneIdAndPosition[3];
            source->musicVolumeLevel_2c58_ = GetMusicVolumeLevel_0209ca98((char*)&gMusicManager_02109bf4);
            source->soundEffectVolumeLevel_2c59_ = GetSoundEffectVolumeLevel_0205ea18(gSoundEffectManager_02108760);
            source->npcCompanionKind_2c5a_ = partyToSave->npcCompanionKind_f7d_;
            source->unknown_2c5b_ = gameStateView->unknown_63dc_;
            Struct_020a9eb8_2::Struct_020a9eb8_3* playerIdView = &playerId;
            *playerIdView = gameStateView->playerId_74fe_;
            source->playerId_2c78_ = *playerIdView;
            if (IsLocalWirelessGuest_0202c540(wirelessForParty)) {
                Struct_020a95a4* questersRest = &zone->questersRest_840_;
                source->suiteGuestBits_2c80_ = questersRest->ownSuiteGuestBits_1b50_;
                source->suiteGuestEventBits_2c84_ = questersRest->ownSuiteGuestEventBits_1b54_;
                source->shipZoneId_2c5c_ = zone->unknown_27aa_;
                source->shipFeatureId_2c5e_ = zone->unknown_27a8_;
                source->shipPosition_2c60_ = zone->unknown_2798_;
                source->shipRotation_2c6c_ = zone->unknown_27a4_;
                source->isShipAtSea_2c74_ = zone->unknown_27ac_;
                source->stepsUntilEncounter_2c70_ = zone->unknown_27b0_;
                source->starflightStop_2c75_ = zone->unknown_27d2_;
                source->unknown_2c76_ = zone->unknown_27d4_;
                source->starflightDepartureCount_2c77_ = zone->unknown_27d1_;
            } else {
                Struct_020a95a4* questersRest = &zone->questersRest_840_;
                source->suiteGuestBits_2c80_ = questersRest->suiteGuestBits_1b48_;
                source->suiteGuestEventBits_2c84_ = questersRest->suiteGuestEventBits_1b4c_;
                questersRest->ownSuiteGuestBits_1b50_ = source->suiteGuestBits_2c80_;
                questersRest->ownSuiteGuestEventBits_1b54_ = source->suiteGuestEventBits_2c84_;
                source->shipZoneId_2c5c_ = zone->shipZoneId_2786_;
                source->shipFeatureId_2c5e_ = zone->shipFeatureId_2784_;
                source->shipPosition_2c60_ = zone->shipPosition_2774_;
                source->shipRotation_2c6c_ = zone->shipRotation_2780_;
                source->isShipAtSea_2c74_ = zone->isShipAtSea_2788_;
                source->stepsUntilEncounter_2c70_ = zone->stepsUntilEncounter_2794_;
                zone->unknown_27aa_ = source->shipZoneId_2c5c_;
                zone->unknown_27a8_ = source->shipFeatureId_2c5e_;
                zone->unknown_2798_ = source->shipPosition_2c60_;
                zone->unknown_27a4_ = source->shipRotation_2c6c_;
                zone->unknown_27ac_ = source->isShipAtSea_2c74_;
                zone->unknown_27b0_ = source->stepsUntilEncounter_2c70_;
                source->starflightStop_2c75_ = zone->starflightStop_27b4_;
                source->unknown_2c76_ = zone->unknown_27b6_;
                source->starflightDepartureCount_2c77_ = zone->starflightDepartureCount_27d0_;
                zone->unknown_27d2_ = source->starflightStop_2c75_;
                zone->unknown_27d4_ = source->unknown_2c76_;
                zone->unknown_27d1_ = source->starflightDepartureCount_2c77_;
            }
            memcpy(source->acceptedQuestBits_2c88_, questManagerForQuestBits->acceptedQuestBits_4a8_, sizeof(questManagerForQuestBits->acceptedQuestBits_4a8_));
            source->isGuestSave_2ca2_ = isGuestSave;
            WriteSaveMemory_02075acc((char*)&scratchBuffer->partyData_4_ - fileOrigin, source, sizeof(Struct_020a95a4_6), 0);
            func_02012da4(&gMainHeap_02114e20, source);
        }
        LoadFileTables_020a0c0c();
        if (func_0206dfb0((int)flagManager, flagManager->unknown_8c_, 0x113c)) {
            party->returnZoneId_2c94_ = previousReturnZoneId;
        }
    }

    {
        GameState* gameState = GameState::GetInstance();
        func_0202ae18();
        if (isGuest) {
            WriteSaveMemory_02075acc((char*)&scratchBuffer->unknown_4c5c_.hasNewSuiteGuest_da6_ - fileOrigin, &homeSuiteAnnouncement, 1, 0);
            WriteSaveMemory_02075acc((char*)&scratchBuffer->storyData_2cac_ - fileOrigin + 0x1fb, flagManager->unknown_1eb_, sizeof(flagManager->unknown_1eb_), 0);
        } else {
            Struct_020a9eb8_6 story;
            story.chapter_0_ = GetStoryChapter_0201079c((char*)gameState);
            story.step_4_ = GetStoryStep_020107d0((char*)gameState);
            story.subStep_8_ = GetStorySubStep_02010804((char*)gameState);
            story.progress_c_ = GetStoryProgress_0201081c((char*)gameState);
            func_020a99d0(&story.flagManager_10_, flagManager);
            WriteSaveMemory_02075acc((char*)&scratchBuffer->storyData_2cac_ - fileOrigin, &story, sizeof(story), 0);
        }
    }

    if (!isGuest) {
        Struct_020a9eb8_2* gameStateView = reinterpret_cast<Struct_020a9eb8_2*>(GameState::GetInstance());
        Struct_020a9eb8_7* fieldItemSpots = (Struct_020a9eb8_7*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, sizeof(Struct_020a9eb8_7));
        if (!fieldItemSpots && portable) return 0;
        if (fieldItemSpots != NULL) {
            fieldItemSpots->spotSetIndex_0_ = gameStateView->spotSetIndex_5cda_;
            memcpy(fieldItemSpots->spots_4_, gameStateView->spots_5cdc_, sizeof(fieldItemSpots->spots_4_));
            WriteSaveMemory_02075acc((char*)&scratchBuffer->fieldItemSpotData_33c0_ - fileOrigin, fieldItemSpots, sizeof(Struct_020a9eb8_7), 0);
            func_02012da4(&gMainHeap_02114e20, fieldItemSpots);
        }
        int offset = (char*)scratchBuffer->firstGuestRecords_3ec4_ - fileOrigin;
        Struct_020a95a4* questersRest = &GetZone3D_02012fe4()->questersRest_840_;
        WriteSaveMemory_02075acc(offset, questersRest->unknown_0_, sizeof(questersRest->unknown_0_), 0);
        ReleaseFileTablesForSpace_020a0cc4(sizeof(Struct_020a9eb8_8));
        Struct_020a9eb8_8* questersRestTail = (Struct_020a9eb8_8*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, sizeof(Struct_020a9eb8_8));
        if (!questersRestTail && portable) return 0;
        if (questersRestTail != NULL) {
            VectorizedInvertedMemcpy(questersRest->unknown_d98_, questersRestTail->lastGuestRecords_0_, sizeof(questersRest->unknown_d98_));
            questersRestTail->occupiedSlotCount_d98_ = questersRest->unknown_1b38_;
            questersRestTail->guestTotal_d9c_ = questersRest->unknown_1b34_;
            questersRestTail->unknown_da0_ = questersRest->unknown_1b44_;
            questersRestTail->questersRestLevel_da4_ = questersRest->unknown_1b3c_;
            questersRestTail->hasNewSuiteGuest_da6_ = questersRest->hasNewSuiteGuest_1b61_;
            questersRestTail->unknown_da7_ = 0;
            WriteSaveMemory_02075acc(offset + sizeof(questersRest->unknown_0_), questersRestTail, sizeof(Struct_020a9eb8_8), 0);
            func_02012da4(&gMainHeap_02114e20, questersRestTail);
        }
        LoadFileTables_020a0c0c();
        Struct_020a9eb8_2* gameStateForMessages = reinterpret_cast<Struct_020a9eb8_2*>(GameState::GetInstance());
        Struct_020a9eb8_9 messages;
        messages.fontDataSize_400_ = gameStateForMessages->fontDataSize_5f7c_;
        memcpy(messages.messageText_0_, gameStateForMessages->messageText_5f80_, sizeof(messages.messageText_0_));
        memcpy(messages.fontData_200_, gameStateForMessages->fontData_6180_, sizeof(messages.fontData_200_));
        WriteSaveMemory_02075acc((char*)&scratchBuffer->messages_5a04_ - fileOrigin, &messages, sizeof(messages), 0);
        WriteSaveMemory_02075acc((char*)scratchBuffer->dqvcBlock_6c3c_ - fileOrigin, reinterpret_cast<Struct_020a9eb8_2*>(GameState::GetInstance())->dqvcBlock_5e6c_, 0x110, 0);
    }
    WriteSaveMemory_02075acc((char*)scratchBuffer->questState_2ff0_ - fileOrigin, questManager->unknown_0_, sizeof(questManager->unknown_0_), 0);
    WriteSaveMemory_02075acc((char*)scratchBuffer->questRecords_3090_ - fileOrigin, GetQuestManager_02094d6c()->unknown_178_, 0x330, 0);
    WriteSaveMemory_02075acc((char*)scratchBuffer->monsterListEntries_3554_ - fileOrigin, reinterpret_cast<Struct_020a9eb8_2*>(gameState)->monsterListEntries_75f0_, 0x4d0, 0);
    WriteSaveMemory_02075acc((char*)scratchBuffer->alchemyData_3a24_ - fileOrigin, reinterpret_cast<Struct_020a9eb8_2*>(gameState)->alchemyData_7ac0_, 0x3b4, 0);

    Struct_ov031_0224e6e0* wirelessForPlayTime = func_0202ae18();
    int wirelessState = GetLocalWirelessState_0202ba00(&wirelessForPlayTime->unknown_0_);
    int playerCount = wirelessForPlayTime->playerCount_100d_;
    int isMultiplayerTimeIncluded = 0;
    if ((wirelessState == 5 && playerCount > 1) || wirelessState == 6) {
        isMultiplayerTimeIncluded = 1;
    }
    AddElapsedPlayTime_020ac4f8(isMultiplayerTimeIncluded);

    WriteSaveMemory_02075acc((char*)scratchBuffer->records_3dd8_ - fileOrigin, reinterpret_cast<Struct_020a9eb8_2*>(GameState::GetInstance())->records_7504_, 0xec, 0);

    {
        int offset;
        int i;
        offset = (char*)&scratchBuffer->treasureMaps_5e08_ - fileOrigin;
        GameState* gameState = GameState::GetInstance();
        Struct_020a95a4_2* zone = GetZone3D_02012fe4();
        Struct_020a9eb8 treasureMaps;
        if (isQuickSave) {
            offset += 0x8000;
        }
        VectorizedInvertedMemcpy(&reinterpret_cast<Struct_020a9eb8_2*>(gameState)->treasureMaps_64f4_, &treasureMaps, sizeof(treasureMaps));
        if (!func_0201b588(zone->unknown_0_)) {
            TreasureMapMetadata* treasureMap = treasureMaps.maps_2_;
            for (i = 0; i < treasureMaps.numMaps_0_; i++) {
                treasureMap->ClearInitialByteUnknownBit();
                treasureMap++;
            }
        }
        WriteSaveMemory_02075acc(offset, &treasureMaps, sizeof(treasureMaps), 0);
    }

    unsigned char* profile = reinterpret_cast<Struct_020a9eb8_2*>(GameState::GetInstance())->profile_569c_;
    WriteSaveMemory_02075acc((char*)scratchBuffer->profile_68e0_ - fileOrigin, profile, 0x7c, 0);

    if (isQuickSave) {
        Struct_020a9eb8_10 zoneEntry;
        GameObject* currentLeader = GameState::GetInstance()->GetUnknownGameObject();
        if (currentLeader != NULL) {
            zoneEntry.zoneId_0_ = currentLeader->obj3D_.GetField06();
            zoneEntry.position_4_ = currentLeader->obj3D_.position_;
            zoneEntry.rotationY_2_ = currentLeader->obj3D_.rotation_.y;
        }
        Struct_020a95a4_2* zone = GetZone3D_02012fe4();
        ActiveZone_020fdd44* activeZone = FindActiveZone_02028bd0(GetActiveZones_02027ca4(), zone->unknown_0_);
        if (activeZone == NULL) {
            zoneEntry.openDoorMask_12_ = 0;
            zoneEntry.brokenPotOrBarrelMask_10_ = 0;
        } else {
            zoneEntry.openDoorMask_12_ = activeZone->openDoorMask_4_;
            zoneEntry.brokenPotOrBarrelMask_10_ = activeZone->unknown_2_4_;
        }
        zoneEntry.isMusicStopBlocked_14_ = gMusicManager_02109bf4.isMusicStopBlocked_c8_2_;
        zoneEntry.nearestNPCId_15_ = func_0203e524(GetNPCManager_0203cf4c(), (Position_02028460_3*)&currentLeader->obj3D_.position_, &zoneEntry.nearestNPCPosition_16_);
        WriteSaveMemory_02075acc((char*)&scratchBuffer->zoneEntry_695c_ - fileOrigin, &zoneEntry, sizeof(zoneEntry), 0);
    }

    unsigned char* source = reinterpret_cast<Struct_020a9eb8_2*>(GameState::GetInstance())->playTimeRecords_71fc_;
    WriteSaveMemory_02075acc((char*)scratchBuffer->playTimeRecords_6978_ - fileOrigin, source, 0x2c4, 0);

    if (isQuickSave) {
        if (isQuickSave) {
            GameState* gameState = GameState::GetInstance();
            Struct_020a9eb8_2* gameStateView = reinterpret_cast<Struct_020a9eb8_2*>(gameState);
            GetGameResources();
            Struct_020a9eb8_11 grotto;
            VectorizedInvertedMemcpy(gameStateView->exploredTileBitmaps_6fcc_, grotto.exploredTileBitmaps_0_, sizeof(grotto.exploredTileBitmaps_0_));
            VectorizedInvertedMemcpy(gameStateView->openedChestBits_5cd0_, grotto.openedChestBits_204_, sizeof(grotto.openedChestBits_204_));
            grotto.unknown_200_ = gameStateView->unknown_71cc_;
            if (gameState->GetGrottoStruct()->unknown_0[3]) {
                grotto.unknown_200_ |= 1;
            }
            WriteSaveMemory_02075acc((char*)&scratchBuffer->unknown_6d4c_ - fileOrigin, &grotto, sizeof(grotto), 0);
        }
    } else if ((saveOptions & 0x10) && isQuickSave == 0) {
        int i;
        int recordCount;
        Struct_020a95a4_8* party = static_cast<Struct_020a95a4_8*>(GetParty_02010828(GameState::GetInstance()));
        Struct_020a9eb8_12 guestRecords;
        memset(&guestRecords, 0, sizeof(guestRecords));
        recordCount = 0;
        for (i = 0; i < party->pattyMemberCount_2c8c_; i++) {
            Struct_02087574_2* record = func_02087574((Struct_02087574*)party, party->pattyMembers_f80_[i].unknown_0_0_);
            if (record != NULL) {
                memcpy(&guestRecords.records_4_[recordCount], record, sizeof(Struct_02087574_2));
                recordCount++;
            }
        }
        if (recordCount) {
            guestRecords.hasRecords_0_ = 1;
            guestRecords.recordCount_2_ = recordCount;
        }
        WriteSaveMemory_02075acc((char*)&scratchBuffer->unknown_6d4c_ - fileOrigin, &guestRecords, sizeof(guestRecords), 0);
    }

    Struct_020a9eb8_14* saveBuffer = progress->saveBuffer_4_;
    if (saveBuffer != NULL) {
        scratchBuffer->checksum_0_ = inline_020a9eb8(&saveBuffer->body_84_, sizeof(saveBuffer->body_84_));
        WriteSaveMemory_02075acc((char*)&scratchBuffer->checksum_0_ - fileOrigin, scratchBuffer, sizeof(scratchBuffer->checksum_0_), 0);
    }
    return 1;
}

// Called only on a disposable copy at a solo field boundary. Save routines
// can change the party and heap. Nothing from this instance resumes play.
extern "C" int write_portable()
{
    if (data_02108e00) return 0;
    Struct_020a9eb8_13 scratch;
    Struct_020a9eb8_15 progress = {};
    progress.saveBuffer_4_ = (Struct_020a9eb8_14*)(gSaveMemory + 0x8000);
    data_02108e00 = (int)progress.saveBuffer_4_;
    int ok = WriteSaveData_020a9eb8(&progress, &scratch, 0, 1);
    data_02108e00 = 0;
    return ok;
}

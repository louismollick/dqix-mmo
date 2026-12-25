#include <globaldefs.h>

#if defined(jpn)
#define LOW_REGION(j,u) (j)
#else
#define LOW_REGION(j,u) (u)
#endif
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "Memory/SafeAllocator.h"
#include "Grotto/Main/TreasureMapMetadata.h"
#include "std_library_functions.h"
#include "NitroSDK/Memory.h"
#include "NitroSDK/OverlayId.h"
#include "Resource/Brightness.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_ov008_02189c70_17 { char unknown_0_[10]; };

struct Struct_ov008_02189c70_18 {
    unsigned char discoveryStateAndMapType_0_;
    char discoveredBy_1_[10];
    char clearedBy_b_[10];
    unsigned char location_15_;
    unsigned char treasureDiscoveryFlags_16_;
    unsigned char qualityOrLegacyBossID_17_;
    unsigned char legacyBossLevel_18_;
    unsigned short seedOrMinTurns_1a_;
};

#if defined(jpn)
struct Struct_ov008_02189c70_19 {
    char unknown_0_[0x3b];
    char unknown_3b_[0x20];
    char unknown_5b_[0x20];
    char unknown_7b_[0x20];
    char unknown_9b_[8];
};
struct Struct_ov008_02189c70 {
    char unknown_0_[0x90];
    char unknown_90_[0x20];
    char unknown_b0_[0x20];
    char unknown_d0_[8];
};
struct Struct_ov008_02189c70_2 {
    unsigned char unknown_0_;
    unsigned char mapType_1_;
    char unknown_2_[0x4c - 2];
    union {
        Struct_ov008_02189c70_19 unknown_0_;
        Struct_ov008_02189c70 unknown1_0_;
        char unknown2_0_[0x1e4 - 0x4c];
    } unknown_4c_;
};
#else
struct Struct_ov008_02189c70_2 {
    unsigned char unknown_0_;
    unsigned char mapType_1_;
    char unknown_2_[LOW_REGION(0x87 - 2,0xaf - 2)];
    char regularTopScreenName_af_[LOW_REGION(0xdc - 0x87,0x144 - 0xaf)];
    char legacyTopScreenName_144_[LOW_REGION(0x1e4 - 0xdc,0x1c4 - 0x144)];
};
#endif

struct Struct_ov008_02189c70_3 {
    unsigned char count_0_;
    unsigned char unknown_1_;
    Struct_ov008_02189c70_18 maps_2_[99];
    char unknown_ad6_[2];
};

struct Struct_ov008_02189c70_4 {
    unsigned char mapType_0_;
    unsigned char qualityOrLegacyBossID_1_;
    unsigned char legacyBossLevel_2_;
    char unknown_3_;
    unsigned short seedOrMinTurns_4_;
    unsigned char unknown_6_;
    char discoveredBy_7_[0xc];
    char clearedBy_13_[0xd];
    int location_20_;
    unsigned char treasureDiscoveryFlags_24_;
    char unknown_25_;
    unsigned short legacyMinTurns_26_;
};

struct Struct_ov008_02189c70_5 {
    unsigned char bytes_0_[6];
};

struct Struct_ov008_02189c70_6 {
    Struct_ov008_02189c70_5 playerId_0_;
    char unknown_6_[0x14 - 6];
    int playTimeHoursAndAlchemyCount_14_;
    int multiplayerTimeHoursAndBattleVictories_18_;
    int playAndMultiplayerMinutesAndListCompletions_1c_;
    int accoladesGrottoesAndWardrobeCompletion_20_;
    int questsGuestsAndAlchenomiconCompletion_24_;
    short titleId_28_;
    unsigned char genderAndRevocationCount_2a_;
    unsigned char unknown_2b_;
};

struct Struct_ov008_02189c70_7 {
    char unknown_0_[0xb];
    unsigned char unknown_b_0_ : 7;
    unsigned char hasTreasureMap_b_7_ : 1;
    unsigned int vocation_c_0_ : 4;
    unsigned int unknown_c_4_ : 28;
    unsigned int packedGuestNumber_10_;
    char unknown_14_[0x2e - 0x14];
    unsigned char gender_2e_0_ : 1;
    unsigned char unknown_2e_1_ : 7;
    char unknown_2f_[0x50 - 0x2f];
    Struct_ov008_02189c70_18 treasureMap_50_;
};

struct Struct_ov008_02189c70_8 {
    char unknown_0_[0x414];
    unsigned char gender_414_0_ : 1;
    unsigned char unknown_414_1_ : 7;
    int inline_01ff8b48_3() { return gender_414_0_; }
};

struct Struct_01ff8b48_24 {
    char unknown_0_[0x88];
};

struct Struct_01ff8b48_25 {
    char unknown_0_[0x44];
};

struct Struct_ov008_02189c70_9 {
    char unknown_0_[0x44];
    Struct_01ff8b48_25 unknown_44_[2];
};

struct Struct_ov008_02189c70_10 {
    char unknown_0_[LOW_REGION(0x8b8,0x950)];
    int vocation_950_;
#if defined(jpn)
    int inline_ov008_02189c70() const { return vocation_950_; }
#endif
};

struct Struct_ov008_02189c70_11 {
    char unknown_0_[LOW_REGION(0x144,0x150)];
    Struct_ov008_02189c70_10* pPartyMemberData_150_;
};

struct Struct_ov008_02189c70_12 {
    void* pActorNoun_0_;
    char unknown_4_[0x10 - 4];
    void* pTargetNoun_10_;
#if defined(jpn)
    char unknown_14_[0x2c - 0x14];
    char* unknown_2c_;
    char unknown_30_[0x218 - 0x30];
#else
    char unknown1_14_[0x2c8 - 0x14];
#endif
    int defaultCursorIndex_2c8_;
    char unknown_2cc_[LOW_REGION(0x868 - 0x21c,0x998 - 0x2cc)];
    int isOpen_998_;
    int textSoundType_99c_;
    char unknown_9a0_[LOW_REGION(0x17e2 - 0x870,0x19b2 - 0x9a0)];
    unsigned char hasTextSound_19b2_;
};

struct Struct_ov008_02189c70_13 {
    char unknown_0_[9];
    unsigned char hasPendingPalRecord_9_;
    char unknown_a_[0x28 - 0xa];
    char palRecord_28_[0x2c];
};

struct Struct_ov008_02189c70_14 {
    char unknown_0_[2];
    unsigned char isQueued_2_;
};

struct Struct_ov008_02189c70_15 {
    char unknown_0_[LOW_REGION(0x392c,0x3b4c)];
    Struct_ov008_02189c70_14* pMenuTask_3b4c_;
    char unknown_3b50_[0x3b84 - 0x3b50];
    Struct_ov008_02189c70_13* pBattleRecordsTask_3b84_;
};

struct Struct_ov008_02189c70_16 {
    char unknown_0_[0x250];
    SafeAllocator profileStringAllocator_250_;
    char unknown_264_[LOW_REGION(0xddc,0xde0) - 0x250 - sizeof(SafeAllocator)];
    void* pProfileStringList_de0_;
    char unknown_de4_[0xdf0 - 0xde4];
    Struct_ov008_02189c70_5 playerId_df0_;
    char unknown_df6_[0xe04 - 0xdf6];
    int playTimeHoursAndAlchemyCount_e04_;
    int multiplayerTimeHoursAndBattleVictories_e08_;
    int playAndMultiplayerMinutesAndListCompletions_e0c_;
    int accoladesGrottoesAndWardrobeCompletion_e10_;
    int questsGuestsAndAlchenomiconCompletion_e14_;
    short receivedTitleId_e18_;
    unsigned char genderAndRevocationCount_e1a_;
    unsigned char unknown_e1b_;
    unsigned int unknown_e1c_0_ : 21;
    unsigned int speechStyle_e1e_5_ : 4;
    unsigned int gender_e1f_1_ : 1;
    unsigned int isProfileSet_e1f_2_ : 1;
    unsigned int unknown_e1f_3_ : 5;
    unsigned int unknown_e20_0_ : 9;
    int locationId_e21_1_ : 10;
    int titleId_e22_3_ : 11;
    unsigned int unknown_e23_6_ : 2;
    unsigned char messageText_e24_;
    char unknown_e25_[0xe98 - 0xe25];
    unsigned char receivedFlags_e98_;
    unsigned char state_e99_;
    signed char step_e9a_;
    unsigned char viewState_e9b_;
    unsigned char viewStep_e9c_;
    char unknown_e9d_[0xeac - 0xe9d];
    int profileStringsLoadTaskId_eac_;
#if !defined(jpn)
    int profileScriptLoadTaskId_eb0_;
#endif
    char unknown_eb4_[0xeb9 - 0xeb4];
    signed char protagonistObjectIndex_eb9_;
    unsigned char isPalsMenuRequested_eba_;
    unsigned char isPalsListFull_ebb_;
    Struct_ov008_02189c70_7* pGuest_ebc_;
    unsigned char isBattleRecordsVisible_ec0_0_ : 1;
    unsigned char isStringListLoaded_ec0_1_ : 1;
    unsigned char unknown_ec0_2_ : 6;
    char unknown_ec1_[3];
    void* pProfileScript_ec4_;
    unsigned int profileScriptSize_ec8_;
};

#if defined(jpn)
extern char data_ov008_0218c184[];
extern char data_ov008_0218c196[];
extern "C" void func_020474a8(Struct_ov008_02189c70_12*, int, char*, char*);
extern "C" void StartMessage_0204500c(Struct_ov008_02189c70_12*, char*, int);
#endif
extern "C" void* GetMessageWindow_020421a0();
extern "C" int func_0202ae18();
extern "C" void LoadStringList_020728ac(void* stringList, SafeAllocator* allocator, void* scriptData, unsigned int scriptSize, int idFilter, int idFilterCount, int skippedStringCount);
extern "C" void* func_020d6c00();
struct GlobalFlags_02038598_4;
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4*, unsigned int);
extern "C" void __clear(void* arg0, unsigned int arg1);
extern "C" void ForceCloseBattleRecordsDialog_ov008_0218b240(Struct_ov008_02189c70_16* battleRecordsDialog);
extern "C" Struct_ov008_02189c70_9* func_02053c6c(unsigned char*);
extern "C" void func_02042764(void* arg0, void* arg1, int arg2);
struct StringList_02072a68_2;
extern "C" char* FindStringInList_02072a68(StringList_02072a68_2*, int);
struct Struct_0201099c_3;
extern "C" void BuildProfileText_02099304(void* profile, void* profileName, void* profileScript, unsigned int profileScriptSize, char* profileText, int bufferSize, int profileTextFlags, char* locationText, char* titleText);
extern "C" void ClearMessageParams_02046380(void* window);
extern "C" void* func_0205ec34();
extern "C" int func_0206dfb0(int, unsigned char*, int);
extern "C" void SetFlag_0206df6c(void*, unsigned char*, int, int);
extern "C" void InitPartyMemberNoun_020e4bf4(void* noun, int partyMemberIndex);
extern "C" void func_02046608(Struct_ov008_02189c70_12* arg0, int arg1, char* arg2, char* arg3, int arg4, int arg5, unsigned char arg6);
#if !defined(jpn)
extern "C" void StartMessage_0204500c(Struct_ov008_02189c70_12* window, char* text, int arg2, int arg3);
#endif
extern "C" int IsNotLocalWirelessGuest_0202c508(int wireless);
extern "C" int GetMessageChoice_020457e0(Struct_ov008_02189c70_12* window);
extern "C" void func_ov008_0218b1e0(void* arg0);
struct TextWindowManager_0205d6a0;
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0*, int);
extern "C" void func_020a3720();
struct DetailedTreasureMapData;
bool ExportDetailedTreasureMapData(TreasureMapMetadata const*, DetailedTreasureMapData*, bool, unsigned char const*);
extern "C" void func_020a395c();
extern "C" void func_020464e8(char*, int, char*);
extern "C" void SetNoun_020e4b34(void* noun, void* singularText, void* pluralText, int singularIndefiniteArticle, int pluralIndefiniteArticle, int singularDefiniteArticle, int pluralDefiniteArticle, int gender, int isPluralOnly, int isProperName, int hasInitialVowelSound, int isInitialVowelFromText);
extern "C" int GetOwnPartyLeaderObjectIndex_020100b0(GameState* gameState);
extern "C" unsigned char GetTreasureMapCount_02011804(GameState* gameState);
extern "C" void GetTreasureMaps_020ac760(void* treasureMaps);
extern "C" void SetTreasureMaps_020ac734(void* treasureMaps);
struct Struct_02011818;
extern "C" void SetTreasureMapRequest_02011818(void*, Struct_02011818*);
extern "C" void func_02011ab8(char*);
extern "C" void SetTreasureMapRequestName_02011a74(char*, unsigned int, char const*);
extern "C" void func_ov017_021a9ff0(int arg0);
extern "C" void LoadOverlay_020a1940(unsigned int overlayId);
struct Struct_02018300_3;
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3*, int);
struct Struct_02046574_2;
extern "C" void SetMessageString_02046574(Struct_02046574_2*, int, char*);

static inline Struct_ov008_02189c70_8* inline_ov008_02189c70_2(Struct_ov008_02189c70_9* arg0, int arg1) {
    return (Struct_ov008_02189c70_8*)&arg0->unknown_44_[arg1];
}

// USA: UpdateBattleRecordsDialog_ov008_02189c70
extern "C" ARM void UpdateBattleRecordsDialog_ov008_02189c70(Struct_ov008_02189c70_16* battleRecordsDialog) {
    char messageText[0x400];
    char addQuestionText[0x100];
    char addResultText[0x80];
    Struct_ov008_02189c70_2 offeredMapDetails;
    Struct_ov008_02189c70_3 treasureMaps;
    Struct_ov008_02189c70_2 pendingMapDetails;
    Struct_ov008_02189c70_2 receivedMapDetails;
#if !defined(jpn)
    char leaderNoun[0xc];
    char targetNoun[0xc];
#endif

    GameState* gameState = GameState::GetInstance();
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    Struct_ov008_02189c70_12* messageWindow = (Struct_ov008_02189c70_12*)GetMessageWindow_020421a0();
    Struct_ov008_02189c70_15* gameResources = (Struct_ov008_02189c70_15*)GetGameResources();
    Struct_ov008_02189c70_13* battleRecordsTask = gameResources->pBattleRecordsTask_3b84_;
    int wireless = func_0202ae18();

    if (battleRecordsDialog->step_e9a_ == 0) {
#if defined(jpn)
        if ((battleRecordsDialog->receivedFlags_e98_ & 2) && backgroundLoader->GetTaskStatus(battleRecordsDialog->profileStringsLoadTaskId_eac_)) {
            void* var15;
            void* var16;
            unsigned int var17;
            unsigned int var18;
            int var19 = 0;
            backgroundLoader->GetLoadedFileByID(battleRecordsDialog->profileStringsLoadTaskId_eac_, &var15, &var17);
            if (!GetFileInNarc(var15, data_ov008_0218c184, (const void**)&var16, &var18, 0))
                var19 = 1;
            battleRecordsDialog->profileStringAllocator_250_.Reset();
            LoadStringList_020728ac((char*)battleRecordsDialog + 0x280, &battleRecordsDialog->profileStringAllocator_250_, var16, var18, 0, 0, 0);
            battleRecordsDialog->pProfileStringList_de0_ = (char*)battleRecordsDialog + 0x280;
            battleRecordsDialog->isStringListLoaded_ec0_1_ = 1;
            if (!GetFileInNarc(var15, data_ov008_0218c196, (const void**)&var16, &var18, 0))
                var19 = 1;
            if (var19) {
                backgroundLoader->RemoveTask(battleRecordsDialog->profileStringsLoadTaskId_eac_);
                CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)((char*)battleRecordsDialog + 0x18), 1);
                battleRecordsDialog->state_e99_ = 2;
                battleRecordsDialog->step_e9a_ = 0;
                battleRecordsDialog->viewState_e9b_ = 2;
                battleRecordsDialog->viewStep_e9c_ = 0;
                return;
            }
            battleRecordsDialog->pProfileScript_ec4_ = var16;
            battleRecordsDialog->profileScriptSize_ec8_ = var18;
            ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)func_020d6c00(), 0x2f);
            ClearFlags00(GetGameResources(), 0x10);
            battleRecordsDialog->step_e9a_ = battleRecordsDialog->step_e9a_ + 1;
        }
#else
        if ((battleRecordsDialog->receivedFlags_e98_ & 2) && backgroundLoader->GetTaskStatus(battleRecordsDialog->profileStringsLoadTaskId_eac_) && backgroundLoader->GetTaskStatus(battleRecordsDialog->profileScriptLoadTaskId_eb0_)) {
            void* fileData;
            unsigned int fileSize;
            backgroundLoader->GetLoadedFileByID(battleRecordsDialog->profileStringsLoadTaskId_eac_, &fileData, &fileSize);
            battleRecordsDialog->profileStringAllocator_250_.Reset();
            LoadStringList_020728ac((char*)battleRecordsDialog + 0x280, &battleRecordsDialog->profileStringAllocator_250_, fileData, fileSize, 0, 0, 0);
            battleRecordsDialog->pProfileStringList_de0_ = (char*)battleRecordsDialog + 0x280;
            battleRecordsDialog->isStringListLoaded_ec0_1_ = 1;
            backgroundLoader->GetLoadedFileByID(battleRecordsDialog->profileScriptLoadTaskId_eb0_, &fileData, &fileSize);
            battleRecordsDialog->pProfileScript_ec4_ = fileData;
            battleRecordsDialog->profileScriptSize_ec8_ = fileSize;
            ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)func_020d6c00(), 0x2f);
            ClearFlags00(GetGameResources(), 0x10);
            battleRecordsDialog->step_e9a_ = battleRecordsDialog->step_e9a_ + 1;
        }
#endif
    } else if (battleRecordsDialog->step_e9a_ == 1) {
        Struct_ov008_02189c70_11* partyMember = (Struct_ov008_02189c70_11*)gameState->GetPartyMemberByIndex(battleRecordsDialog->protagonistObjectIndex_eb9_);
        Struct_ov008_02189c70_9* memberData = 0;
        int vocation;
        char* profileName;
#if !defined(jpn)
        char nameText[0x30];
        __clear(nameText, 0x30);
#endif
        if (battleRecordsDialog->pGuest_ebc_ == 0) {
            if (partyMember == 0) {
                ForceCloseBattleRecordsDialog_ov008_0218b240(battleRecordsDialog);
                return;
            }
            memberData = func_02053c6c((unsigned char*)partyMember);
            vocation = (signed char)partyMember->pPartyMemberData_150_->vocation_950_;
#if defined(jpn)
            profileName = (char*)battleRecordsDialog + 0xdf2;
#else
            func_02042764((char*)battleRecordsDialog + 0xdf6, nameText, 1);
            profileName = nameText;
#endif
        } else {
#if defined(jpn)
            profileName = (char*)battleRecordsDialog->pGuest_ebc_;
#else
            func_02042764(battleRecordsDialog->pGuest_ebc_, nameText, 1);
            profileName = nameText;
#endif
            vocation = (signed char)battleRecordsDialog->pGuest_ebc_->vocation_c_0_;
        }
        if (memberData != 0 && !battleRecordsDialog->isProfileSet_e1f_2_) {
            Struct_ov008_02189c70_8* memberDataBlock = inline_ov008_02189c70_2(memberData, 1);
            battleRecordsDialog->gender_e1f_1_ = memberDataBlock->gender_414_0_;
            battleRecordsDialog->speechStyle_e1e_5_ = memberDataBlock->gender_414_0_;
            battleRecordsDialog->locationId_e21_1_ = 300;
            int vocationTitleBaseId = 20700;
#if !defined(jpn)
            if (memberDataBlock->gender_414_0_ == 1) vocationTitleBaseId += 50;
#endif
#if defined(jpn)
            battleRecordsDialog->titleId_e22_3_ = partyMember->pPartyMemberData_150_->inline_ov008_02189c70() + 700;
#else
            battleRecordsDialog->titleId_e22_3_ = vocationTitleBaseId - 20000 + partyMember->pPartyMemberData_150_->vocation_950_;
#endif
            battleRecordsDialog->messageText_e24_ = 0;
        }
        int profileTextFlags = battleRecordsDialog->pGuest_ebc_ != 0 ? 3 : 1;
        char* locationText = FindStringInList_02072a68((StringList_02072a68_2*)((char*)battleRecordsDialog + 0x280), (short)(battleRecordsDialog->locationId_e21_1_ + 10000));
        char* titleText;
        int titleId = battleRecordsDialog->titleId_e22_3_;
        if (titleId < 700) {
            titleText = ((char*)((StringList*)((Struct_0201099c_3*)((char*)battleRecordsDialog + 0x288)))->GetString((short)titleId));
        } else if (titleId < 800) {
            int vocationTitleBaseId = 20700;
#if !defined(jpn)
            if (battleRecordsDialog->gender_e1f_1_ == 1) vocationTitleBaseId += 50;
#endif
            titleText = FindStringInList_02072a68((StringList_02072a68_2*)((char*)battleRecordsDialog + 0x280), (short)(vocation + vocationTitleBaseId));
        } else {
            titleText = FindStringInList_02072a68((StringList_02072a68_2*)((char*)battleRecordsDialog + 0x280), (short)(titleId + 20000));
        }
        BuildProfileText_02099304((char*)battleRecordsDialog + LOW_REGION(0xe18,0xe1c), profileName, battleRecordsDialog->pProfileScript_ec4_, battleRecordsDialog->profileScriptSize_ec8_, messageText, 0x400, profileTextFlags, locationText, titleText);
        ClearMessageParams_02046380(messageWindow);
        int isInPalsList = 0;
        char* textEnd = messageText;
        textEnd += strlen(messageText);
        if (battleRecordsDialog->pGuest_ebc_ == 0) {
            void* flagManager = func_0205ec34();
            if (!func_0206dfb0((int)flagManager, (unsigned char*)((char*)flagManager + 0x8c), 0x119b)) {
                char* hintText = FindStringInList_02072a68((StringList_02072a68_2*)((char*)battleRecordsDialog + 0x278), 0x66);
                int hintLength = strlen(hintText);
                memcpy(textEnd, hintText, hintLength);
                textEnd += hintLength;
                SetFlag_0206df6c(flagManager, (unsigned char*)((char*)flagManager + 0x8c), 0x119b, 1);
            }
#if defined(jpn)
            unsigned char* palsListBase;
            Struct_ov008_02189c70_6* palEntry;
            int i;
            palsListBase = (unsigned char*)gameState + 0x3bc + 0x6c00;
#else
            Struct_ov008_02189c70_6* palEntry;
            int i;
            unsigned char* palsListBase = (unsigned char*)gameState + 0x1fc + 0x7000;
#endif
            palEntry = (Struct_ov008_02189c70_6*)(palsListBase + 4);
            Struct_ov008_02189c70_5 playerId = battleRecordsDialog->playerId_df0_;
            for (i = 0; i < *palsListBase; i++, palEntry++) {
                Struct_ov008_02189c70_5 comparedPlayerId = playerId;
                int isSamePlayer;
                int j;
                for (j = 0; j < 6; j++) {
                    if (comparedPlayerId.bytes_0_[j] != palEntry->playerId_0_.bytes_0_[j]) {
                        isSamePlayer = 0;
                        goto compared;
                    }
                }
                isSamePlayer = 1;
            compared:
                if (isSamePlayer) {
                    palEntry->playTimeHoursAndAlchemyCount_14_ = battleRecordsDialog->playTimeHoursAndAlchemyCount_e04_;
                    palEntry->multiplayerTimeHoursAndBattleVictories_18_ = battleRecordsDialog->multiplayerTimeHoursAndBattleVictories_e08_;
                    palEntry->playAndMultiplayerMinutesAndListCompletions_1c_ = battleRecordsDialog->playAndMultiplayerMinutesAndListCompletions_e0c_;
                    palEntry->accoladesGrottoesAndWardrobeCompletion_20_ = battleRecordsDialog->accoladesGrottoesAndWardrobeCompletion_e10_;
                    palEntry->questsGuestsAndAlchenomiconCompletion_24_ = battleRecordsDialog->questsGuestsAndAlchenomiconCompletion_e14_;
                    palEntry->titleId_28_ = battleRecordsDialog->receivedTitleId_e18_;
                    palEntry->genderAndRevocationCount_2a_ = battleRecordsDialog->genderAndRevocationCount_e1a_;
                    palEntry->unknown_2b_ = battleRecordsDialog->unknown_e1b_;
                    isInPalsList = 1;
                    break;
                }
            }
            memset(addQuestionText, 0, 0x100);
            if (!isInPalsList) {
                char* questionFormat = FindStringInList_02072a68((StringList_02072a68_2*)((char*)battleRecordsDialog + 0x278), 0x64);
#if defined(jpn)
                SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, profileName);
                func_020474a8(messageWindow, 0xc, questionFormat, addQuestionText);
#else
                InitPartyMemberNoun_020e4bf4(targetNoun, battleRecordsDialog->protagonistObjectIndex_eb9_);
                messageWindow->pTargetNoun_10_ = targetNoun;
                func_02046608(messageWindow, 0xc, questionFormat, addQuestionText, 0xe3, 0, 1);
#endif
                memcpy(textEnd, addQuestionText, strlen(addQuestionText));
            }
        }
        if (!battleRecordsDialog->gender_e1f_1_) messageWindow->textSoundType_99c_ = 0; else messageWindow->textSoundType_99c_ = 2;
        messageWindow->hasTextSound_19b2_ = 1;
#if defined(jpn)
        StartMessage_0204500c(messageWindow, messageText, 0);
#else
        StartMessage_0204500c(messageWindow, messageText, 0, 0xe3);
#endif
        messageWindow->isOpen_998_ = 1;
        backgroundLoader->RemoveTask(battleRecordsDialog->profileStringsLoadTaskId_eac_);
#if !defined(jpn)
        backgroundLoader->RemoveTask(battleRecordsDialog->profileScriptLoadTaskId_eb0_);
#endif
        battleRecordsDialog->profileStringsLoadTaskId_eac_ = -1;
#if !defined(jpn)
        battleRecordsDialog->profileScriptLoadTaskId_eb0_ = -1;
#endif
        if (battleRecordsDialog->pGuest_ebc_ != 0) {
            if (battleRecordsDialog->pGuest_ebc_->hasTreasureMap_b_7_ && IsNotLocalWirelessGuest_0202c508(wireless)) {
                battleRecordsDialog->step_e9a_ = 3;
            } else {
                battleRecordsDialog->step_e9a_ = 2;
            }
        } else if (isInPalsList) {
            battleRecordsDialog->step_e9a_ = 2;
        } else {
            battleRecordsDialog->step_e9a_ = 100;
        }
    } else if (battleRecordsDialog->step_e9a_ == 100) {
        if (messageWindow->isOpen_998_ != 0) return;
        if (GetMessageChoice_020457e0(messageWindow) == 0) {
            memset(addResultText, 0, 0x80);
            if (*((unsigned char*)gameState + LOW_REGION(0x6000 + 0xfbc,0x7000 + 0x1fc)) >= 0x10) {
                char* listFullText = FindStringInList_02072a68((StringList_02072a68_2*)((char*)battleRecordsDialog + 0x278), 0x69);
                memcpy(addResultText, listFullText, strlen(listFullText));
                battleRecordsDialog->isPalsListFull_ebb_ = 1;
            } else {
#if defined(jpn)
                SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, (char*)battleRecordsDialog + 0xdf2);
                char* var48 = FindStringInList_02072a68((StringList_02072a68_2*)((char*)battleRecordsDialog + 0x278), 0x68);
                func_020474a8(messageWindow, 0xc, var48, addResultText);
#else
                char* addedFormat = FindStringInList_02072a68((StringList_02072a68_2*)((char*)battleRecordsDialog + 0x278), 0x68);
                InitPartyMemberNoun_020e4bf4(targetNoun, battleRecordsDialog->protagonistObjectIndex_eb9_);
                messageWindow->pTargetNoun_10_ = targetNoun;
                func_02046608(messageWindow, 0xc, addedFormat, addResultText, 0xe3, 0, 1);
#endif
                func_ov008_0218b1e0(battleRecordsDialog);
            }
            if (!battleRecordsDialog->gender_e1f_1_) messageWindow->textSoundType_99c_ = 0; else messageWindow->textSoundType_99c_ = 2;
            messageWindow->hasTextSound_19b2_ = 1;
#if defined(jpn)
            StartMessage_0204500c(messageWindow, addResultText, 0);
#else
            StartMessage_0204500c(messageWindow, addResultText, 0, 0xe3);
#endif
            messageWindow->isOpen_998_ = 1;
        }
        battleRecordsDialog->step_e9a_ = 2;
    } else if (battleRecordsDialog->step_e9a_ == 2) {
        if (messageWindow->isOpen_998_ != 0) return;
        if (GetMessageChoice_020457e0(messageWindow) == 0 && battleRecordsDialog->isPalsListFull_ebb_ != 0) {
            memcpy(battleRecordsTask->palRecord_28_, &battleRecordsDialog->playerId_df0_, 0x2c);
            battleRecordsTask->hasPendingPalRecord_9_ = 1;
            battleRecordsDialog->isPalsMenuRequested_eba_ = 1;
        }
        CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)((char*)battleRecordsDialog + 0x18), 1);
        battleRecordsDialog->state_e99_ = 2;
        battleRecordsDialog->step_e9a_ = 0;
        battleRecordsDialog->viewState_e9b_ = 2;
        battleRecordsDialog->viewStep_e9c_ = 0;
    } else if (battleRecordsDialog->step_e9a_ == 3) {
        if (messageWindow->isOpen_998_ != 0) return;
        Struct_ov008_02189c70_18 mapMetadata = battleRecordsDialog->pGuest_ebc_->treasureMap_50_;
        func_020a3720();
        ExportDetailedTreasureMapData((TreasureMapMetadata const*)&mapMetadata, (DetailedTreasureMapData*)&offeredMapDetails, 0, (unsigned char const*)0);
        func_020a395c();
#if defined(jpn)
        if (offeredMapDetails.mapType_1_ == 1) {
            Struct_ov008_02189c70_19* var51 = &offeredMapDetails.unknown_4c_.unknown_0_;
            SetMessageString_02046574((Struct_02046574_2*)messageWindow, 2, var51->unknown_3b_);
            SetMessageString_02046574((Struct_02046574_2*)messageWindow, 3, var51->unknown_5b_);
            SetMessageString_02046574((Struct_02046574_2*)messageWindow, 4, FindStringInList_02072a68((StringList_02072a68_2*)((char*)battleRecordsDialog + 0x278), 0xc8));
            SetMessageString_02046574((Struct_02046574_2*)messageWindow, 5, var51->unknown_9b_);
        } else if (offeredMapDetails.mapType_1_ == 2) {
            Struct_ov008_02189c70* var52 = &offeredMapDetails.unknown_4c_.unknown1_0_;
            SetMessageString_02046574((Struct_02046574_2*)messageWindow, 2, var52->unknown_90_);
            SetMessageString_02046574((Struct_02046574_2*)messageWindow, 3, var52->unknown_b0_);
            SetMessageString_02046574((Struct_02046574_2*)messageWindow, 5, var52->unknown_d0_);
        } else {
            battleRecordsDialog->step_e9a_ = 2;
            return;
        }
#else
        if (offeredMapDetails.mapType_1_ == 1) {
            func_020464e8((char*)messageWindow, 2, offeredMapDetails.regularTopScreenName_af_);
        } else if (offeredMapDetails.mapType_1_ == 2) {
            func_020464e8((char*)messageWindow, 2, offeredMapDetails.legacyTopScreenName_144_);
        } else {
            battleRecordsDialog->step_e9a_ = 2;
            return;
        }
#endif
#if defined(jpn)
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, (char*)battleRecordsDialog->pGuest_ebc_);
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, *(char**)((char*)gameState->GetUnknownGameObject() + 0x134));
#else
        char nameText[0x30];
        __clear(nameText, 0x30);
        func_02042764(battleRecordsDialog->pGuest_ebc_, nameText, 1);
        SetNoun_020e4b34(targetNoun, nameText, nameText, 0, 0, 0, 0, battleRecordsDialog->pGuest_ebc_->gender_2e_0_, 0, 1, 0, 1);
        InitPartyMemberNoun_020e4bf4(leaderNoun, GetOwnPartyLeaderObjectIndex_020100b0(gameState));
        messageWindow->pTargetNoun_10_ = targetNoun;
        messageWindow->pActorNoun_0_ = leaderNoun;
#endif
        if (GetTreasureMapCount_02011804(gameState) >= 0x63) {
#if defined(jpn)
            StartMessage_0204500c(messageWindow, FindStringInList_02072a68((StringList_02072a68_2*)((char*)battleRecordsDialog + 0x278), 0xc9), 0);
#else
            StartMessage_0204500c(messageWindow, FindStringInList_02072a68((StringList_02072a68_2*)((char*)battleRecordsDialog + 0x278), 0xc9), 0, 0xe3);
#endif
        } else {
#if defined(jpn)
            StartMessage_0204500c(messageWindow, FindStringInList_02072a68((StringList_02072a68_2*)((char*)battleRecordsDialog + 0x278), 0xca), 0);
#else
            StartMessage_0204500c(messageWindow, FindStringInList_02072a68((StringList_02072a68_2*)((char*)battleRecordsDialog + 0x278), 0xca), 0, 0xe3);
#endif
        }
        messageWindow->isOpen_998_ = 1;
        messageWindow->hasTextSound_19b2_ = 0;
        battleRecordsDialog->step_e9a_ = 4;
    } else if (battleRecordsDialog->step_e9a_ == 4) {
        if (messageWindow->isOpen_998_ != 0) return;
        if (GetTreasureMapCount_02011804(gameState) >= 0x63) {
#if defined(jpn)
            char* var54 = messageWindow->unknown_2c_;
            char* var55 = *(char**)((char*)gameState->GetUnknownGameObject() + 0x134);
            sprintf(var54, FindStringInList_02072a68((StringList_02072a68_2*)((char*)battleRecordsDialog + 0x278), 0xcb), var55);
            messageWindow->defaultCursorIndex_2c8_ = 1;
            StartMessage_0204500c(messageWindow, var54, 0);
#else
            InitPartyMemberNoun_020e4bf4(leaderNoun, GetOwnPartyLeaderObjectIndex_020100b0(gameState));
            messageWindow->pActorNoun_0_ = leaderNoun;
            messageWindow->defaultCursorIndex_2c8_ = 1;
#if defined(jpn)
            StartMessage_0204500c(messageWindow, FindStringInList_02072a68((StringList_02072a68_2*)((char*)battleRecordsDialog + 0x278), 0xcb), 0);
#else
            StartMessage_0204500c(messageWindow, FindStringInList_02072a68((StringList_02072a68_2*)((char*)battleRecordsDialog + 0x278), 0xcb), 0, 0xe3);
#endif
#endif
            messageWindow->isOpen_998_ = 1;
            messageWindow->hasTextSound_19b2_ = 1;
            battleRecordsDialog->step_e9a_ = 5;
        } else {
            GetTreasureMaps_020ac760(&treasureMaps);
            VectorizedMemset(&treasureMaps.maps_2_[treasureMaps.count_0_], 0, 0x1c);
            Struct_ov008_02189c70_18* guestMap = &battleRecordsDialog->pGuest_ebc_->treasureMap_50_;
            Struct_ov008_02189c70_18* newMap = &treasureMaps.maps_2_[treasureMaps.count_0_];
            newMap->discoveryStateAndMapType_0_ = guestMap->discoveryStateAndMapType_0_;
            *(Struct_ov008_02189c70_17*)newMap->discoveredBy_1_ = *(Struct_ov008_02189c70_17*)guestMap->discoveredBy_1_;
            *(Struct_ov008_02189c70_17*)newMap->clearedBy_b_ = *(Struct_ov008_02189c70_17*)guestMap->clearedBy_b_;
            newMap->location_15_ = guestMap->location_15_;
            newMap->treasureDiscoveryFlags_16_ = guestMap->treasureDiscoveryFlags_16_;
            newMap->qualityOrLegacyBossID_17_ = guestMap->qualityOrLegacyBossID_17_;
            newMap->legacyBossLevel_18_ = guestMap->legacyBossLevel_18_;
            newMap->seedOrMinTurns_1a_ = guestMap->seedOrMinTurns_1a_;
            treasureMaps.count_0_++;
            SetTreasureMaps_020ac734(&treasureMaps);
            battleRecordsDialog->pGuest_ebc_->hasTreasureMap_b_7_ = 0;
            battleRecordsDialog->step_e9a_ = 2;
        }
    } else if (battleRecordsDialog->step_e9a_ == 5) {
        if (messageWindow->isOpen_998_ != 0) return;
        int choice = GetMessageChoice_020457e0(messageWindow);
        if (choice == 0) {
            battleRecordsDialog->step_e9a_ = 2;
            return;
        }
        if (choice != 1) return;
        Struct_ov008_02189c70_18 mapMetadata = battleRecordsDialog->pGuest_ebc_->treasureMap_50_;
        func_020a3720();
        ExportDetailedTreasureMapData((TreasureMapMetadata const*)&mapMetadata, (DetailedTreasureMapData*)&pendingMapDetails, 0, (unsigned char const*)0);
        func_020a395c();
        Struct_ov008_02189c70_4 mapRequest;
        VectorizedMemset(&mapRequest, 0, 0x28);
        mapRequest.discoveredBy_7_[0] = 0;
        mapRequest.clearedBy_13_[0] = 0;
        mapRequest.unknown_6_ = 0;
        mapRequest.location_20_ = -1;
        mapRequest.mapType_0_ = ((TreasureMapMetadata*)&mapMetadata)->GetMapType();
        mapRequest.qualityOrLegacyBossID_1_ = mapMetadata.qualityOrLegacyBossID_17_;
        mapRequest.legacyBossLevel_2_ = mapMetadata.legacyBossLevel_18_;
        mapRequest.seedOrMinTurns_4_ = mapMetadata.seedOrMinTurns_1a_;
        mapRequest.unknown_6_ = 0;
        strcpy(mapRequest.discoveredBy_7_, mapMetadata.discoveredBy_1_);
        strcpy(mapRequest.clearedBy_13_, mapMetadata.clearedBy_b_);
        mapRequest.treasureDiscoveryFlags_24_ = mapMetadata.treasureDiscoveryFlags_16_;
        if (mapRequest.mapType_0_ == 2) mapRequest.legacyMinTurns_26_ = mapMetadata.seedOrMinTurns_1a_;
        mapRequest.location_20_ = mapMetadata.location_15_;
        SetTreasureMapRequest_02011818(gameState, (Struct_02011818*)&mapRequest);
#if defined(jpn)
        if (((TreasureMapMetadata*)&mapMetadata)->GetMapType() == 1) {
            Struct_ov008_02189c70_19* var61 = &pendingMapDetails.unknown_4c_.unknown_0_;
            func_02011ab8((char*)gameState);
            SetTreasureMapRequestName_02011a74((char*)gameState, 0, var61->unknown_3b_);
            SetTreasureMapRequestName_02011a74((char*)gameState, 1, var61->unknown_5b_);
            SetTreasureMapRequestName_02011a74((char*)gameState, 2, FindStringInList_02072a68((StringList_02072a68_2*)((char*)battleRecordsDialog + 0x278), 0xc8));
            SetTreasureMapRequestName_02011a74((char*)gameState, 3, var61->unknown_9b_);
        } else if (((TreasureMapMetadata*)&mapMetadata)->GetMapType() == 2) {
            Struct_ov008_02189c70* var62 = &pendingMapDetails.unknown_4c_.unknown1_0_;
            func_02011ab8((char*)gameState);
            SetTreasureMapRequestName_02011a74((char*)gameState, 0, var62->unknown_90_);
            SetTreasureMapRequestName_02011a74((char*)gameState, 1, var62->unknown_b0_);
            SetTreasureMapRequestName_02011a74((char*)gameState, 3, var62->unknown_d0_);
        }
#else
        if (((TreasureMapMetadata*)&mapMetadata)->GetMapType() == 1) {
            func_02011ab8((char*)gameState);
            SetTreasureMapRequestName_02011a74((char*)gameState, 0, pendingMapDetails.regularTopScreenName_af_);
        } else if (((TreasureMapMetadata*)&mapMetadata)->GetMapType() == 2) {
            SetTreasureMapRequestName_02011a74((char*)gameState, 0, pendingMapDetails.legacyTopScreenName_144_);
        }
#endif
        *(unsigned int*)((char*)gameState + LOW_REGION(0x61f4,0x6474)) = battleRecordsDialog->pGuest_ebc_->packedGuestNumber_10_ >> 2;
        func_ov017_021a9ff0(0);
        CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)((char*)battleRecordsDialog + 0x18), 1);
        battleRecordsDialog->step_e9a_ = 2;
    } else if (battleRecordsDialog->step_e9a_ == 6) {
        if (gameResources->pMenuTask_3b4c_->isQueued_2_ != 0) return;
        LoadOverlay_020a1940(OVERLAY_ID(8));
        battleRecordsDialog->isBattleRecordsVisible_ec0_0_ = 0;
        battleRecordsDialog->step_e9a_ = 7;
    } else if (battleRecordsDialog->step_e9a_ == 7) {
        void* currentLeader = gameState->GetUnknownGameObject();
        if (currentLeader != 0) DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
        if (*((unsigned char*)gameState + LOW_REGION(0x6000 + 0x1ee,0x6000 + 0x46e)) != 0) {
            Struct_ov008_02189c70_18 mapMetadata = battleRecordsDialog->pGuest_ebc_->treasureMap_50_;
            func_020a3720();
            ExportDetailedTreasureMapData((TreasureMapMetadata const*)&mapMetadata, (DetailedTreasureMapData*)&receivedMapDetails, 0, (unsigned char const*)0);
            func_020a395c();
    #if defined(jpn)
            if (receivedMapDetails.mapType_1_ == 1) {
            Struct_ov008_02189c70_19* var65 = &receivedMapDetails.unknown_4c_.unknown_0_;
                SetMessageString_02046574((Struct_02046574_2*)messageWindow, 2, var65->unknown_3b_);
                SetMessageString_02046574((Struct_02046574_2*)messageWindow, 3, var65->unknown_5b_);
                SetMessageString_02046574((Struct_02046574_2*)messageWindow, 4, FindStringInList_02072a68((StringList_02072a68_2*)((char*)battleRecordsDialog + 0x278), 0xc8));
                SetMessageString_02046574((Struct_02046574_2*)messageWindow, 5, var65->unknown_9b_);
            } else if (receivedMapDetails.mapType_1_ == 2) {
            Struct_ov008_02189c70* var66 = &receivedMapDetails.unknown_4c_.unknown1_0_;
                SetMessageString_02046574((Struct_02046574_2*)messageWindow, 2, var66->unknown_90_);
                SetMessageString_02046574((Struct_02046574_2*)messageWindow, 3, var66->unknown_b0_);
                SetMessageString_02046574((Struct_02046574_2*)messageWindow, 5, var66->unknown_d0_);
            }
#else
        if (receivedMapDetails.mapType_1_ == 1) {
                func_020464e8((char*)messageWindow, 2, receivedMapDetails.regularTopScreenName_af_);
            } else if (receivedMapDetails.mapType_1_ == 2) {
                func_020464e8((char*)messageWindow, 2, receivedMapDetails.legacyTopScreenName_144_);
            }
#endif
#if defined(jpn)
            SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, (char*)battleRecordsDialog->pGuest_ebc_);
#else
            char nameText[0x30];
            __clear(nameText, 0x30);
            func_02042764(battleRecordsDialog->pGuest_ebc_, nameText, 1);
            SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, nameText);
#endif
            SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, *(char**)((char*)gameState->GetUnknownGameObject() + 0x134));
#if defined(jpn)
            StartMessage_0204500c(messageWindow, FindStringInList_02072a68((StringList_02072a68_2*)((char*)battleRecordsDialog + 0x278), 0xca), 0);
#else
            StartMessage_0204500c(messageWindow, FindStringInList_02072a68((StringList_02072a68_2*)((char*)battleRecordsDialog + 0x278), 0xca), 0, 0xe3);
#endif
            messageWindow->isOpen_998_ = 1;
            messageWindow->hasTextSound_19b2_ = 0;
            battleRecordsDialog->pGuest_ebc_->hasTreasureMap_b_7_ = 0;
        }
        battleRecordsDialog->step_e9a_ = 2;
    }
}

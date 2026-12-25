#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "GameState/BattleRecordSnapshot.h"
#include "Grotto/Main/TreasureMapMetadata.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_ov003_02170d88_2 { char characters_0_[11]; };
struct Struct_ov003_02170d88_5 { unsigned char unknown_0_[6]; };
struct Struct_ov003_02170d88_6 { short unknown_0_[14]; };
union Struct_ov003_02170d88_8 {
    struct {
        unsigned int unknown_0_;
        unsigned int unknown_4_0_ : 9;
        signed int unknown_5_1_ : 10;
        signed int unknown_6_3_ : 11;
        unsigned int unknown_7_6_ : 2;
        char unknown_8_[116];
    } fields_0_;
    unsigned int words_0_[31];
};
union Struct_ov003_02170d88_14 {
    struct {
        unsigned int unknown_0_0_ : 14;
        unsigned int unknown_1_6_ : 17;
        unsigned int unknown_3_7_ : 1;
        unsigned int unknown_4_0_ : 14;
        unsigned int unknown_5_6_ : 17;
        unsigned int unknown_7_7_ : 1;
        unsigned int unknown_8_0_ : 7;
        unsigned int unknown_8_7_ : 7;
        unsigned int unknown_9_6_ : 7;
        unsigned int unknown_a_5_ : 7;
        unsigned int unknown_b_4_ : 4;
        unsigned int unknown_c_0_ : 10;
        unsigned int unknown_d_2_ : 14;
        unsigned int unknown_f_0_ : 7;
        unsigned int unknown_f_7_ : 1;
        unsigned int unknown_10_0_ : 9;
        unsigned int unknown_11_1_ : 14;
        unsigned int unknown_12_7_ : 7;
        unsigned int unknown_13_6_ : 2;
        short unknown_14_;
        unsigned char unknown_16_0_ : 1;
        unsigned char unknown_16_1_ : 4;
        unsigned char unknown_16_5_ : 3;
        unsigned char unknown_17_;
    } fields_0_;
    unsigned int words_0_[6];
};
union Struct_ov003_02170d88 {
    TreasureMapMetadata metadata_0_;
    short halfwords_0_[14];
};

struct Struct_ov003_02170d88_3 {
    Struct_ov003_02170d88_2 name_0_;
    unsigned char vocation_b_;
    unsigned char level_c_;
    unsigned char hasCanvassMap_d_;
    Struct_ov003_02170d88_5 playerId_e_;
    Struct_ov003_02170d88_8 profile_14_;
    Struct_ov003_02170d88_6 appearance_90_;
    Struct_ov003_02170d88_14 recordSummary_ac_;
    Struct_ov003_02170d88 canvassMap_c4_;
};
struct Struct_ov003_02170d88_4 {
    unsigned char state_0_;
    char unknown_1_[3];
    unsigned int phaseTimeLeft_4_;
    unsigned char unknown_8_[50][8];
    unsigned char unknown_198_;
#if defined(jpn)
    char unknown_199_[0x19c - 0x199];
    Struct_ov003_02170d88_3 guestRecord_1c0_;
    char unknown_27c_[0x614 - 0x27c];
#else
    char unknown1_199_[0x1c0 - 0x199];
    Struct_ov003_02170d88_3 guestRecord_1c0_;
    char unknown_2a0_[0xe0];
    Struct_ov003_02170d88_3 japaneseGuestRecord_380_;
    char unknown_460_[0x718 - 0x460];
#endif
    unsigned char guestCount_718_;
    char unknown_719_[3];
    int isRecordReceived_71c_;
    int isRecordSent_720_;
    int hasReceivedData_724_;
    int unknown_728_;
    int exchangeTime_72c_;
    unsigned char flags_730_;
    signed char unknown_731_;
    signed char unknown_732_;
    unsigned char unknown_733_;
    unsigned char unknown_734_;
    char unknown_735_[3];
    int suiteGuestBits_738_;
};
struct Struct_ov003_02170d88_7 {
    char unknown_0_[0x16c];
    unsigned short levels_16c_[13];
    unsigned char revocationCounts_186_[13];
    char unknown_193_[0x49c - 0x193];
    unsigned char gender_49c_0_ : 1;
    unsigned char unknown_49c_1_ : 7;
    char unknown_49d_[0x56a - 0x49d];
    unsigned char color_56a_;
#if defined(jpn)
    char unknown_56b_[0x8b8 - 0x56b];
#else
    char unknown1_56b_[0x950 - 0x56b];
#endif
    unsigned int vocation_950_;
};
struct Struct_ov003_02170d88_9 : GameObject {
#if defined(jpn)
    char unknown_13c_[0x144 - 0x13c];
#else
    char unknown1_13c_[0x150 - 0x13c];
#endif
    Struct_ov003_02170d88_7* pPartyMemberData_150_;
};
struct Struct_ov003_02170d88_10 {
    char unknown_0_[0x3c];
    BattleRecords_02061c04 battleRecords_3c_;
};
struct Struct_ov003_02170d88_11 {
#if defined(jpn)
    char unknown_0_[0x543c];
    Struct_ov003_02170d88_8 profile_569c_;
    char unknown_54b8_[0x72be - 0x54b8];
#else
    char unknown1_0_[0x569c];
    Struct_ov003_02170d88_8 profile_569c_;
    char unknown_5718_[0x74fe - 0x5718];
#endif
    Struct_ov003_02170d88_5 playerId_74fe_;
    Struct_ov003_02170d88_10 records_7504_;
};
struct Struct_ov003_02170d88_12 {
#if defined(jpn)
    char unknown_0_[0x41e4];
#else
    char unknown1_0_[0x4494];
#endif
    int isWirelessTaskBusy_4494_;
};
struct Struct_02052e2c;
struct Struct_02000c9c_8;
struct Struct_ov003_02170d88_13;
extern "C" void* func_0202ae18();
struct Struct_0202aec0_2;
extern "C" void ResetLocalWireless_0202aec0(Struct_0202aec0_2*);
extern "C" void* func_0202ae24();
extern "C" void ResetLocalWirelessPacketQueue_0205e22c(void*);
extern "C" void VectorizedMemset(void*, int, unsigned int);
extern "C" void* ConvertMemberNameToGlyphIndices_02052a10(char*);
extern "C" short* GetAppearance_02052e2c(Struct_02052e2c*);
extern "C" int GetAlchemyCount_020ac0b4(void*);
extern "C" int AddElapsedPlayTime_020ac4f8(int);
extern "C" int GetDefeatedMonsterListCompletion_020a0870(BattleRecords_02061c04*);
extern "C" int GetItemListCompletion_020a08a4(BattleRecords_02061c04*);
extern "C" int GetWardrobeCompletion_020a08d8(BattleRecords_02061c04*);
extern "C" int GetAlchenomiconCompletion_020a090c(BattleRecords_02061c04*);
extern "C" Struct_ov003_02170d88_7* func_02053c6c(unsigned char*);
extern "C" unsigned char func_0200fb08(Struct_02000c9c_8*);
extern "C" unsigned char GetCanvassMapAndChoosingFlag_020119f8(char*, void*);
extern "C" void func_ov003_02171f80(Struct_ov003_02170d88_13*);
extern "C" void ResetWirelessTask_ov017_021b1d44(void*, int, int);
extern const char* gLanguageNamesInJapanese_ov003_021805e4[5];
extern const char* gGuestGreetingsInJapanese_ov003_021805d0[5];

#if defined(jpn)
static inline Struct_ov003_02170d88_8* inline_ov003_02170d88(Struct_ov003_02170d88_11* arg0) { return &arg0->profile_569c_; }
#endif

// USA: StartTagMode_ov003_02170d88
// EUR: StartTagMode_ov003_02170d88
extern "C" ARM void StartTagMode_ov003_02170d88(Struct_ov003_02170d88_4* tagMode) {
    Struct_ov003_02170d88_10* records;
    tagMode->state_0_ = 8;
    tagMode->phaseTimeLeft_4_ = 0;
    tagMode->isRecordReceived_71c_ = 0;
    tagMode->isRecordSent_720_ = 0;
    tagMode->hasReceivedData_724_ = 0;
    Struct_0202aec0_2* wireless = static_cast<Struct_0202aec0_2*>(func_0202ae18());
    ResetLocalWireless_0202aec0(wireless);
    void* packetQueue = func_0202ae24();
    ResetLocalWirelessPacketQueue_0205e22c(packetQueue);
    GameState* gameState = GameState::GetInstance();
    GameObject* protagonist = gameState->GetProtagonist();
    Struct_ov003_02170d88_9* partyMember = static_cast<Struct_ov003_02170d88_9*>(protagonist);
#if defined(jpn)
    strcpy(tagMode->guestRecord_1c0_.name_0_.characters_0_, (const char*)partyMember->baseStats_);
#else
    strcpy(tagMode->guestRecord_1c0_.name_0_.characters_0_, (const char*)ConvertMemberNameToGlyphIndices_02052a10((char*)partyMember));
#endif
    tagMode->guestRecord_1c0_.vocation_b_ = partyMember->pPartyMemberData_150_->vocation_950_;
    tagMode->guestRecord_1c0_.level_c_ = partyMember->pPartyMemberData_150_->levels_16c_[partyMember->pPartyMemberData_150_->vocation_950_];
    Struct_ov003_02170d88_11* gameStateView = (Struct_ov003_02170d88_11*)gameState;
    memcpy(&tagMode->guestRecord_1c0_.profile_14_, &gameStateView->profile_569c_, 0x7c);
    memcpy(&tagMode->guestRecord_1c0_.appearance_90_, GetAppearance_02052e2c((Struct_02052e2c*)partyMember), 0x1c);
    VectorizedMemset(&tagMode->guestRecord_1c0_.recordSummary_ac_, 0, 0x18);
    Struct_ov003_02170d88_14* recordSummary = &tagMode->guestRecord_1c0_.recordSummary_ac_;
    records = &gameStateView->records_7504_;
    unsigned int alchemyCount = 0;
    GetAlchemyCount_020ac0b4(&alchemyCount);
    unsigned int gender = 0;
    unsigned int revocationCount = 0;
    GameObject* protagonistForRecords = gameState->GetProtagonist();
    Struct_ov003_02170d88_9* partyMemberForRecords = static_cast<Struct_ov003_02170d88_9*>(protagonistForRecords);
    if (partyMemberForRecords != 0) {
        unsigned int vocation = partyMemberForRecords->pPartyMemberData_150_->vocation_950_;
        gender = partyMemberForRecords->pPartyMemberData_150_->gender_49c_0_;
        revocationCount = partyMemberForRecords->pPartyMemberData_150_->revocationCounts_186_[vocation];
    }
    AddElapsedPlayTime_020ac4f8(0);
#if defined(jpn)
    Struct_ov003_02170d88_8* profile = inline_ov003_02170d88(gameStateView);
#else
    Struct_ov003_02170d88_8* profile = &gameStateView->profile_569c_;
#endif
    VectorizedMemset(recordSummary, 0, 0x18);
    recordSummary->fields_0_.unknown_0_0_ = records->battleRecords_3c_.playTimes_0_.playTime_0_.hours_0_;
    recordSummary->fields_0_.unknown_8_0_ = records->battleRecords_3c_.playTimes_0_.playTime_0_.minutes_2_;
    recordSummary->fields_0_.unknown_4_0_ = records->battleRecords_3c_.playTimes_0_.multiplayerTime_4_.hours_0_;
    recordSummary->fields_0_.unknown_8_7_ = records->battleRecords_3c_.playTimes_0_.multiplayerTime_4_.minutes_2_;
    recordSummary->fields_0_.unknown_5_6_ = records->battleRecords_3c_.battleVictoryCount_8_0_;
    recordSummary->fields_0_.unknown_1_6_ = alchemyCount;
    recordSummary->fields_0_.unknown_c_0_ = records->battleRecords_3c_.accoladeCount_10_0_;
    recordSummary->fields_0_.unknown_10_0_ = records->battleRecords_3c_.completedQuestCount_b_0_;
    recordSummary->fields_0_.unknown_d_2_ = records->battleRecords_3c_.completedGrottoCount_d_6_;
    recordSummary->fields_0_.unknown_11_1_ = records->battleRecords_3c_.canvassedGuestCount_11_1_;
    recordSummary->fields_0_.unknown_9_6_ = (unsigned char)GetDefeatedMonsterListCompletion_020a0870(&records->battleRecords_3c_);
    recordSummary->fields_0_.unknown_a_5_ = (unsigned char)GetItemListCompletion_020a08a4(&records->battleRecords_3c_);
    recordSummary->fields_0_.unknown_f_0_ = (unsigned char)GetWardrobeCompletion_020a08d8(&records->battleRecords_3c_);
    recordSummary->fields_0_.unknown_12_7_ = (unsigned char)GetAlchenomiconCompletion_020a090c(&records->battleRecords_3c_);
    recordSummary->fields_0_.unknown_14_ = profile->fields_0_.unknown_6_3_;
    recordSummary->fields_0_.unknown_16_0_ = (unsigned char)gender;
    recordSummary->fields_0_.unknown_16_1_ = (unsigned char)revocationCount;
    recordSummary->fields_0_.unknown_17_ = func_02053c6c((unsigned char*)partyMemberForRecords)->color_56a_;
#if !defined(jpn)
    recordSummary->fields_0_.unknown_3_7_ = 1;
#endif
    VectorizedMemset(&tagMode->guestRecord_1c0_.canvassMap_c4_, 0, 0x1c);
    Struct_ov003_02170d88_5 playerId = gameStateView->playerId_74fe_;
    tagMode->guestRecord_1c0_.playerId_e_ = playerId;
#if !defined(jpn)
    unsigned char language = func_0200fb08((Struct_02000c9c_8*)gameState);
    int languageIndex = 0;
    switch (language) {
    case 2: languageIndex = 1; break;
    case 3: languageIndex = 2; break;
    case 4: languageIndex = 3; break;
    case 5: languageIndex = 4; break;
    }
    tagMode->japaneseGuestRecord_380_.name_0_ = tagMode->guestRecord_1c0_.name_0_;
    tagMode->japaneseGuestRecord_380_.vocation_b_ = tagMode->guestRecord_1c0_.vocation_b_;
    tagMode->japaneseGuestRecord_380_.level_c_ = tagMode->guestRecord_1c0_.level_c_;
    tagMode->japaneseGuestRecord_380_.hasCanvassMap_d_ = tagMode->guestRecord_1c0_.hasCanvassMap_d_;
    tagMode->japaneseGuestRecord_380_.playerId_e_ = tagMode->guestRecord_1c0_.playerId_e_;
    tagMode->japaneseGuestRecord_380_.profile_14_.words_0_ = tagMode->guestRecord_1c0_.profile_14_.words_0_;
    tagMode->japaneseGuestRecord_380_.appearance_90_ = tagMode->guestRecord_1c0_.appearance_90_;
    tagMode->japaneseGuestRecord_380_.recordSummary_ac_.words_0_ = tagMode->guestRecord_1c0_.recordSummary_ac_.words_0_;
    tagMode->japaneseGuestRecord_380_.canvassMap_c4_.halfwords_0_ = tagMode->guestRecord_1c0_.canvassMap_c4_.halfwords_0_;
    memset(tagMode->japaneseGuestRecord_380_.name_0_.characters_0_, 0, 0xb);
    sprintf(tagMode->japaneseGuestRecord_380_.name_0_.characters_0_, gLanguageNamesInJapanese_ov003_021805e4[languageIndex]);
    memset(tagMode->japaneseGuestRecord_380_.profile_14_.fields_0_.unknown_8_, 0, 0x74);
    sprintf(tagMode->japaneseGuestRecord_380_.profile_14_.fields_0_.unknown_8_, gGuestGreetingsInJapanese_ov003_021805d0[languageIndex]);
    Struct_ov003_02170d88_14* japaneseRecordSummary = &tagMode->japaneseGuestRecord_380_.recordSummary_ac_;
    if (profile->fields_0_.unknown_5_1_ >= 310) {
#if defined(eur)
        tagMode->japaneseGuestRecord_380_.profile_14_.fields_0_.unknown_5_1_ = 201;
#else
        tagMode->japaneseGuestRecord_380_.profile_14_.fields_0_.unknown_5_1_ = 203;
#endif
    }
    short adjustedTitleId;
    int titleId = profile->fields_0_.unknown_6_3_;
    adjustedTitleId = titleId;
    if (titleId >= 750 && titleId < 800) adjustedTitleId -= 50;
    else if (titleId >= 900) adjustedTitleId -= 100;
    tagMode->japaneseGuestRecord_380_.profile_14_.fields_0_.unknown_6_3_ = adjustedTitleId;
    japaneseRecordSummary->fields_0_.unknown_14_ = adjustedTitleId;
    TreasureMapMetadata canvassMap;
    GetCanvassMapAndChoosingFlag_020119f8((char*)gameState, &canvassMap);
    if (canvassMap.GetMapType() != TreasureMapType_Invalid) {
        tagMode->japaneseGuestRecord_380_.hasCanvassMap_d_ = 1;
        tagMode->japaneseGuestRecord_380_.canvassMap_c4_.metadata_0_.DiscoveryStateAndMapTypeAndUnknown = canvassMap.DiscoveryStateAndMapTypeAndUnknown;
        INLINE_MEMCPY(tagMode->japaneseGuestRecord_380_.canvassMap_c4_.metadata_0_.DiscoveredBy, canvassMap.DiscoveredBy, 10);
        INLINE_MEMCPY(tagMode->japaneseGuestRecord_380_.canvassMap_c4_.metadata_0_.ClearedBy, canvassMap.ClearedBy, 10);
        tagMode->japaneseGuestRecord_380_.canvassMap_c4_.metadata_0_.Location = canvassMap.Location;
        tagMode->japaneseGuestRecord_380_.canvassMap_c4_.metadata_0_.TreasureDiscoveryFlags = canvassMap.TreasureDiscoveryFlags;
        tagMode->japaneseGuestRecord_380_.canvassMap_c4_.metadata_0_.QualityOrLegacyBossID = canvassMap.QualityOrLegacyBossID;
        tagMode->japaneseGuestRecord_380_.canvassMap_c4_.metadata_0_.LegacyBossLevel = canvassMap.LegacyBossLevel;
        tagMode->japaneseGuestRecord_380_.canvassMap_c4_.metadata_0_.SeedOrMinTurns = canvassMap.SeedOrMinTurns;
        TreasureMapMetadata* japaneseCanvassMap = &tagMode->japaneseGuestRecord_380_.canvassMap_c4_.metadata_0_;
        memset(japaneseCanvassMap->DiscoveredBy, 0, 10);
        memset(japaneseCanvassMap->ClearedBy, 0, 10);
        char languageName[11] = {0};
        memset(languageName, 0, 11);
        memcpy(languageName, gLanguageNamesInJapanese_ov003_021805e4[languageIndex], 11);
        memcpy(japaneseCanvassMap->DiscoveredBy, languageName, 10);
        memset(languageName, 0, 11);
        memcpy(languageName, gLanguageNamesInJapanese_ov003_021805e4[languageIndex], 11);
        memcpy(japaneseCanvassMap->ClearedBy, languageName, 10);
    }
#endif
    func_ov003_02171f80((Struct_ov003_02170d88_13*)tagMode);
    tagMode->guestCount_718_ = 0;
    tagMode->suiteGuestBits_738_ = 0;
    tagMode->exchangeTime_72c_ = 0;
    tagMode->flags_730_ = 3;
    ((Struct_ov003_02170d88_12*)GetGameResources())->isWirelessTaskBusy_4494_ = 1;
    ResetWirelessTask_ov017_021b1d44(GetGameResources()->unknown_ptr_array_3afc[19], 0x20, 1);
}

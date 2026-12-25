#include "GameState/BattleRecordSnapshot.h"
#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
enum { Enum_ov004_02168b44_336 = 0x144, Enum_ov004_02168b44_29888 = 0x7280, Enum_ov004_02168b44_420 = 0x24, Enum_ov004_02168b44_29180 = 0x6fbc, Enum_ov004_02168b44_22172 = 0x543c, Enum_ov004_02168b44_108 = 0x8c, Enum_ov004_02168b44_15236 = 0x3964, Enum_ov004_02168b44_6498 = 0x1790, Enum_ov004_02168b44_6500 = 0x1794, Enum_ov004_02168b44_6536 = 0x17b8 };
#else
enum { Enum_ov004_02168b44_336 = 0x150, Enum_ov004_02168b44_29888 = 0x74c0, Enum_ov004_02168b44_420 = 0x1a4, Enum_ov004_02168b44_29180 = 0x71fc, Enum_ov004_02168b44_22172 = 0x569c, Enum_ov004_02168b44_108 = 0x6c, Enum_ov004_02168b44_15236 = 0x3b84, Enum_ov004_02168b44_6498 = 0x1962, Enum_ov004_02168b44_6500 = 0x1964, Enum_ov004_02168b44_6536 = 0x1988 };
#endif

struct ZoneFeatures_0201e830;
extern "C" int GetDefeatedMonsterListCompletion_020a0870(BattleRecords_02061c04* records);
extern "C" int GetItemListCompletion_020a08a4(BattleRecords_02061c04* records);
extern "C" int GetWardrobeCompletion_020a08d8(BattleRecords_02061c04* records);
extern "C" int GetAlchenomiconCompletion_020a090c(BattleRecords_02061c04* records);
extern "C" int GetZoneClearColor_0201e830(struct ZoneFeatures_0201e830* zoneFeatures);
extern "C" int GetLocalWirelessState_0202ba00(int* wireless);
extern "C" int AddElapsedPlayTime_020ac4f8(int isMultiplayerTimeIncluded);
extern "C" int GetBattleRecords_020ac4c0(void* records);
extern "C" int GetAlchemyCount_020ac0b4(void* count);
extern "C" void Set3DClearColorAndDepth_020c5588(int color, int alpha, int depth, int polygonId, int isFogEnabled);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void SetDisplayWindowInsideLayers_020e2d24(int* displayWindow, int layers, int isEffectEnabled);
extern "C" void* func_ov004_02168ad4(void* arg0, int arg1);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* func_0202ae18(void);
extern "C" void* func_ov011_021845f8(void* arg0, int arg1);
extern "C" void QueueMenuScriptEntry_ov011_021848a0(void* menu, int entryId);
#if defined(jpn)
extern "C" void* func_ov004_02168f08(void* arg0, int arg1);
#define NODE_LOOKUP_CALL func_ov004_02168f08
#else
extern "C" void* func_ov023_021f6524(void* arg0, int arg1);
#define NODE_LOOKUP_CALL func_ov023_021f6524
#endif

struct Struct_ov004_02168b44 {
    char unknown_0_[6];
    signed char senderId_6_;
    unsigned char isReceivingRecord_7_;
    unsigned char byteOffset_8_;
    signed char recordIndex_9_;
};

struct Struct_ov004_02168b44_2 {
    unsigned int playTimeHours_0_0_ : 14;
    unsigned int alchemyCount_1_6_ : 17;
    unsigned int unknown_3_7_ : 1;
    unsigned int multiplayerTimeHours_4_0_ : 14;
    unsigned int battleVictoryCount_5_6_ : 17;
    unsigned int unknown_7_7_ : 1;
    unsigned int playTimeMinutes_8_0_ : 7;
    unsigned int multiplayerTimeMinutes_8_7_ : 7;
    unsigned int defeatedMonsterListCompletion_9_6_ : 7;
    unsigned int itemListCompletion_a_5_ : 7;
    unsigned int unknown_b_4_ : 4;
    unsigned int accoladeCount_c_0_ : 10;
    unsigned int completedGrottoCount_d_2_ : 14;
    unsigned int wardrobeCompletion_f_0_ : 7;
    unsigned int unknown_f_7_ : 1;
    unsigned int completedQuestCount_10_0_ : 9;
    unsigned int canvassedGuestCount_11_1_ : 14;
    unsigned int alchenomiconCompletion_12_7_ : 7;
    unsigned int unknown_13_6_ : 2;
    short titleId_14_;
    unsigned char gender_16_0_ : 1;
};

struct Struct_ov004_02168b44_3 {
#if !defined(jpn)
    char unknown_0_[0x180];
#endif
    unsigned int savedFlags00_180_;
    unsigned int savedFlags04_184_;
    unsigned int savedFlags08_188_;
    unsigned short savedClearColor_18c_;
    unsigned short unknown_18e_;
    unsigned char* pPalsList_190_;
    struct Struct_ov004_02168b44_2* pOwnSummary_194_;
    unsigned char isOwnRecordsShown_198_;
    char unknown_199_[3];
    void* pTextBuffer_19c_;
    unsigned char isPalsListShown_1a0_;
};

struct Struct_ov004_02168b44_4 { char unknown_0_[Enum_ov004_02168b44_336]; struct Struct_ov004_02168b44_5* pPartyMemberData_150_; };
struct Struct_ov004_02168b44_5 { char unknown_0_[0x49c]; unsigned char gender_49c_0_ : 1; };
struct Struct_ov004_02168b44_6 { unsigned int unknown_0_; unsigned int unknown_4_0_ : 19; signed int titleId_6_3_ : 11; unsigned int unknown_7_6_ : 2; };
struct Struct_ov004_021700d4 { int unknown_0_, unknown_4_, unknown_8_; };
class Struct_ov004_02168b44_7 {
public:
    virtual void inline_ov004_02168b44();
    virtual void inline_ov004_02168b44_2();
    virtual void inline_ov004_02168b44_3();
    virtual void inline_ov004_02168b44_4();
    virtual void inline_ov004_02168b44_5();
    virtual void inline_ov004_02168b44_6();
    virtual void inline_ov004_02168b44_7();
    virtual void inline_ov004_02168b44_8(struct Struct_ov004_021700d4* arg0);
};

extern struct Struct_ov004_02168b44_3* gPalsMenu_ov004_02171030;
extern struct Struct_ov004_021700d4 gPalsCursorPosition_ov004_021700d4;

// USA: OpenPalsMenu_ov004_02168b44
extern "C" ARM int OpenPalsMenu_ov004_02168b44(void* menu) {
    GameState* gameState = GameState::GetInstance();
    void* wireless = func_0202ae18();
    struct Struct_ov004_02168b44* receiveSlot = (struct Struct_ov004_02168b44*)((char*)gameState + Enum_ov004_02168b44_29888);
    int i;
    for (i = 0; i < 3; i++, receiveSlot++) {
        if (receiveSlot->senderId_6_ >= 4) {
            if (receiveSlot->isReceivingRecord_7_ != 0 || receiveSlot->byteOffset_8_ != 0 || receiveSlot->recordIndex_9_ >= 0) return 1;
        }
    }
    int wirelessState = GetLocalWirelessState_0202ba00((int*)wireless);
    int playerCount = *((unsigned char*)wireless + 0x100d);
    int isMultiplayerTimeIncluded = 0;
    if ((wirelessState == 5 && playerCount > 1) || wirelessState == 6) isMultiplayerTimeIncluded = 1;
    AddElapsedPlayTime_020ac4f8(isMultiplayerTimeIncluded);

    gPalsMenu_ov004_02171030 = 0;
    void* heap = func_ov011_021845f8(menu, 0);
    if (!heap) return 0;
    struct Struct_ov004_02168b44_3* palsMenu =
        (struct Struct_ov004_02168b44_3*)((SafeAllocator*)((char*)heap + 4))->Allocate(Enum_ov004_02168b44_420);
    gPalsMenu_ov004_02171030 = palsMenu;
    if (!palsMenu) return 0;
    palsMenu->savedFlags00_180_ = 0;
    palsMenu->savedFlags04_184_ = 0;
    palsMenu->savedFlags08_188_ = 0;
    palsMenu->savedClearColor_18c_ = 0;
    palsMenu->isOwnRecordsShown_198_ = 0;
    palsMenu->pPalsList_190_ = 0;
    palsMenu->pOwnSummary_194_ = 0;
    palsMenu->pTextBuffer_19c_ = 0;
    palsMenu->isPalsListShown_1a0_ = 1;
    gPalsMenu_ov004_02171030->pPalsList_190_ = (unsigned char*)gameState + Enum_ov004_02168b44_29180;

    BattleRecords_02061c04 battleRecords;
    int hasBattleRecords = GetBattleRecords_020ac4c0(&battleRecords);
    unsigned int alchemyCount = 0;
    GetAlchemyCount_020ac0b4(&alchemyCount);
    if (alchemyCount > 0x1869f) alchemyCount = 0x1869f;
    int gender = 0;
    struct Struct_ov004_02168b44_4* protagonist =
        (struct Struct_ov004_02168b44_4*)gameState->GetProtagonist();
    if (protagonist) gender = protagonist->pPartyMemberData_150_->gender_49c_0_;
    struct Struct_ov004_02168b44_6* profile = (struct Struct_ov004_02168b44_6*)((char*)gameState + Enum_ov004_02168b44_22172);
    gPalsMenu_ov004_02171030->pOwnSummary_194_ =
        (struct Struct_ov004_02168b44_2*)((SafeAllocator*)((char*)heap + 4))->Allocate(0x18);
    memset(gPalsMenu_ov004_02171030->pOwnSummary_194_, 0, 0x18);

    if (hasBattleRecords) {
        gPalsMenu_ov004_02171030->pOwnSummary_194_->playTimeHours_0_0_ = battleRecords.playTimes_0_.playTime_0_.hours_0_;
        gPalsMenu_ov004_02171030->pOwnSummary_194_->playTimeMinutes_8_0_ = battleRecords.playTimes_0_.playTime_0_.minutes_2_;
        gPalsMenu_ov004_02171030->pOwnSummary_194_->multiplayerTimeHours_4_0_ = battleRecords.playTimes_0_.multiplayerTime_4_.hours_0_;
        gPalsMenu_ov004_02171030->pOwnSummary_194_->multiplayerTimeMinutes_8_7_ = battleRecords.playTimes_0_.multiplayerTime_4_.minutes_2_;
        gPalsMenu_ov004_02171030->pOwnSummary_194_->battleVictoryCount_5_6_ = battleRecords.battleVictoryCount_8_0_;
        gPalsMenu_ov004_02171030->pOwnSummary_194_->alchemyCount_1_6_ = alchemyCount;
        gPalsMenu_ov004_02171030->pOwnSummary_194_->accoladeCount_c_0_ = battleRecords.accoladeCount_10_0_;
        gPalsMenu_ov004_02171030->pOwnSummary_194_->completedQuestCount_10_0_ = battleRecords.completedQuestCount_b_0_;
        gPalsMenu_ov004_02171030->pOwnSummary_194_->completedGrottoCount_d_2_ = battleRecords.completedGrottoCount_d_6_;
        gPalsMenu_ov004_02171030->pOwnSummary_194_->canvassedGuestCount_11_1_ = battleRecords.canvassedGuestCount_11_1_;
        gPalsMenu_ov004_02171030->pOwnSummary_194_->defeatedMonsterListCompletion_9_6_ =
            (unsigned char)GetDefeatedMonsterListCompletion_020a0870(&battleRecords);
        gPalsMenu_ov004_02171030->pOwnSummary_194_->itemListCompletion_a_5_ =
            (unsigned char)GetItemListCompletion_020a08a4(&battleRecords);
        gPalsMenu_ov004_02171030->pOwnSummary_194_->wardrobeCompletion_f_0_ =
            (unsigned char)GetWardrobeCompletion_020a08d8(&battleRecords);
        gPalsMenu_ov004_02171030->pOwnSummary_194_->alchenomiconCompletion_12_7_ =
            (unsigned char)GetAlchenomiconCompletion_020a090c(&battleRecords);
        gPalsMenu_ov004_02171030->pOwnSummary_194_->titleId_14_ = profile->titleId_6_3_;
        gPalsMenu_ov004_02171030->pOwnSummary_194_->gender_16_0_ = gender;
    }

    gPalsMenu_ov004_02171030->pTextBuffer_19c_ = ((SafeAllocator*)((char*)heap + 4))->Allocate(0x800);
    memset(gPalsMenu_ov004_02171030->pTextBuffer_19c_, 0, 4);

    void* zone3D = GetZone3D_02012fe4();
    if (!zone3D) return 0;
    struct ZoneFeatures_0201e830* zoneFeatures = (struct ZoneFeatures_0201e830*)((char*)zone3D + Enum_ov004_02168b44_108);
    if (!zoneFeatures) return 0;
    gPalsMenu_ov004_02171030->savedClearColor_18c_ = GetZoneClearColor_0201e830(zoneFeatures);

    unsigned int* gameResources = (unsigned int*)GetGameResources();
    gPalsMenu_ov004_02171030->savedFlags00_180_ = GetFlags00((GameResources*)gameResources);
    gPalsMenu_ov004_02171030->savedFlags04_184_ = GetFlags04((GameResources*)gameResources);
    gPalsMenu_ov004_02171030->savedFlags08_188_ = GetFlags08((GameResources*)gameResources);
    SetFlags00((GameResources*)gameResources, 4);
    SetFlags04((GameResources*)gameResources, 0x8de);
    Set3DClearColorAndDepth_020c5588(0, 0, 0x7fff, 0, 0);

    struct Struct_ov004_02168b44_7* grid = (struct Struct_ov004_02168b44_7*)NODE_LOOKUP_CALL(menu, 0x64);
    if (gPalsMenu_ov004_02171030->pPalsList_190_[0] <= 8) {
        *(short*)((char*)grid + 0x5c) = 0;
        *(short*)((char*)grid + 0x5e) = 1;
    } else {
        *(short*)((char*)grid + 0x5c) = 0;
        *(short*)((char*)grid + 0x5e) = 2;
    }

    unsigned char* battleRecordsTask = *(unsigned char**)((char*)gameResources + Enum_ov004_02168b44_15236);
    if (gPalsMenu_ov004_02171030->pPalsList_190_[0] == 0) {
        QueueMenuScriptEntry_ov011_021848a0(menu, 0x65);
    } else if (battleRecordsTask[9] != 0) {
        QueueMenuScriptEntry_ov011_021848a0(menu, 0x67);
        struct Struct_ov004_02168b44_7* cursorSprite = (struct Struct_ov004_02168b44_7*)func_ov004_02168ad4(menu, 2);
        struct Struct_ov004_021700d4 spritePosition = gPalsCursorPosition_ov004_021700d4;
        cursorSprite->inline_ov004_02168b44_8(&spritePosition);
    } else {
        QueueMenuScriptEntry_ov011_021848a0(menu, 0x64);
    }

    char* messageWindow = (char*)GetMessageWindow_020421a0();
    ResetMessageWindow_02043204(messageWindow);
    *(unsigned char*)(messageWindow + Enum_ov004_02168b44_6498) = 1;
    SetDisplayWindowInsideLayers_020e2d24((int*)(messageWindow + Enum_ov004_02168b44_6500), 9, 1);
    SetDisplayWindowInsideLayers_020e2d24((int*)(messageWindow + Enum_ov004_02168b44_6536), 0x19, 1);
    return 0;
}

#include <globaldefs.h>
#include "GameState/BattleRecordSnapshot.h"
#include "GameState/GameState.h"
#include "World/Object3D.h"
#include <Memory/SafeAllocator.h>
#include "Graphics/BGLayer.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

struct Struct_ov008_021843f8_2 {
    PlayTime_020ac4f8 unknown_0_[2];
    unsigned int battleVictoryCount_8_0_ : 17;
    unsigned int unknown_a_1_ : 7;
    unsigned int unknown_b_0_ : 7;
    unsigned int unknown_b_7_ : 1;
    unsigned int alchemyCount_c_0_ : 17;
    unsigned int unknown_e_1_ : 7;
    unsigned int unknown_f_0_ : 7;
    unsigned int unknown_f_7_ : 1;
    unsigned int accoladeCount_10_0_ : 9;
    unsigned int completedGrottoCount_11_1_ : 14;
    unsigned int clearAccoladeId_12_7_ : 9;
    unsigned int unknown_14_;
};

struct Struct_ov008_021843f8_3 {
    PlayTime_020ac4f8 unknown_0_;
    PlayTime_020ac4f8 unknown_4_;
    unsigned int unknown_8_;
    unsigned int unknown_c_;
    unsigned int accoladeCount_10_0_ : 9;
    unsigned int canvassedGuestCount_11_1_ : 14;
    unsigned int unknown_12_7_ : 9;
    char unknown_14_[0x90 - 0x14];
    Struct_ov008_021843f8_2 unknown_90_;
    unsigned int unknown_a8_;
    unsigned int unknown_ac_;
};

struct Struct_ov000_021735d0 {
    unsigned int unknown_0_[15];
};

struct Struct_ov008_021843f8 {
    Struct_ov000_021735d0 unknown_0_;
    Struct_ov008_021843f8_3 battleRecords_3c_;
};

static inline Struct_ov008_021843f8* inline_ov008_021843f8(GameState* arg0)
{
#if defined(jpn)
    return (Struct_ov008_021843f8*)((char*)arg0 + 0x2c4 + 0x7000);
#else
    return (Struct_ov008_021843f8*)((char*)arg0 + 0x104 + 0x7400);
#endif
}

struct StringTable_0201099c_14;
struct Struct_020a13c4;
struct BGLayer_02020cb8;
struct TextWindowManager_0205cfd4;
struct KeyMenuCursor_0205bef8;

extern "C" void* func_020d6c00();
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
extern "C" void ClearAccoladeTable_020a13c4(Struct_020a13c4* table);
extern "C" void InitTextWindowManager_0205cfd4(TextWindowManager_0205cfd4* windowManager);
extern "C" void InitKeyMenuCursor_0205bef8(KeyMenuCursor_0205bef8* cursor);
extern "C" void InitFollowCamera_020a2010(void* storage);
extern "C" void InitTextWindow_0204c684(void* textWindow);

struct Struct_ov008_021842a0_2 {
    SafeAllocator unknown_0_;
    SafeAllocator subBGAllocator_14_;
    SafeAllocator unknown_28_;
    SafeAllocator spriteAllocator_3c_;
    SafeAllocator subSpriteAllocator_50_;
    SafeAllocator unknown_64_;
    SafeAllocator workAllocator_78_;
    SafeAllocator accoladeTableAllocator_8c_;
    char unknown_a0_[0x18];
    char* unknown_b8_;
    char unknown_bc_[0x14];
    char unknown_d0_[3][0x20];
    char unknown_130_[0xbc];
    char unknown_1ec_[6][0xe0];
    void* unknown_72c_;
    void* unknown_730_;
    void* unknown_734_;
    void* unknown_738_;
    void* unknown_73c_;
    void* unknown_740_;
    unsigned char unknown_744_[8];
    unsigned char entryCount_74c_;
    char unknown_74d_[3];
    char unknown_750_[0x40];
    Object3D obj3D_790_;
    char camera_83c_[0x2c8];
    void* pSelectionScript_b04_;
    void* pAccoladeDisplay_b08_;
    void* pDisplayEntry_b0c_;
    signed char state_b10_;
    unsigned char step_b11_;
    unsigned char loadStep_b12_;
    unsigned char unknown_b13_;
    short commentId_b14_;
    short commentFileId_b16_;
    int flags_b18_;
    int unknown_b1c_;
    int loadTaskId_b20_;
    int isSubScreenOnly_b24_;
    unsigned char listId_b28_;
    unsigned char firstVisibleIndex_b29_;
    unsigned char isHostDisconnectHandled_b2a_;
    int unknown_b2c_;
    const void* unknown_b30_;
    void* pRecordsSummary_b34_;
    void* unknown_b38_;
#if !defined(jpn)
    void* pAccoladeNames_b3c_;
#endif
    PlayTime_020ac4f8 unknown_b40_[2];
};

extern "C" void BuildBattleRecordsMenuEntries_ov008_02186cec(Struct_ov008_021842a0_2* battleRecords);

// USA: InitBattleRecords_ov008_021843f8
extern "C" ARM void InitBattleRecords_ov008_021843f8(Struct_ov008_021842a0_2* battleRecords)
{
    SetGlobalFlags_020466e4((unsigned int*)func_020d6c00(), 0xf);
    battleRecords->unknown_0_.ResetAllocatorPointer();
    battleRecords->subBGAllocator_14_.ResetAllocatorPointer();
    battleRecords->unknown_28_.ResetAllocatorPointer();
    battleRecords->spriteAllocator_3c_.ResetAllocatorPointer();
    battleRecords->subSpriteAllocator_50_.ResetAllocatorPointer();
    battleRecords->unknown_64_.ResetAllocatorPointer();
    battleRecords->workAllocator_78_.ResetAllocatorPointer();
    battleRecords->accoladeTableAllocator_8c_.ResetAllocatorPointer();
    ((StringList*)((StringTable_0201099c_14*)battleRecords->unknown_a0_))->Reset();
    battleRecords->unknown_b8_ = NULL;
    ClearAccoladeTable_020a13c4((Struct_020a13c4*)battleRecords->unknown_bc_);
    ((BGLayer*)((BGLayer_02020cb8*)battleRecords->unknown_d0_[0]))->Reset();
    ((BGLayer*)((BGLayer_02020cb8*)battleRecords->unknown_d0_[1]))->Reset();
    ((BGLayer*)((BGLayer_02020cb8*)battleRecords->unknown_d0_[2]))->Reset();
    InitTextWindowManager_0205cfd4((TextWindowManager_0205cfd4*)battleRecords->unknown_130_);
    for (int i = 0; i < 6; i++)
        InitTextWindow_0204c684(battleRecords->unknown_1ec_[i]);
    battleRecords->unknown_72c_ = NULL;
    battleRecords->unknown_730_ = NULL;
    battleRecords->unknown_734_ = NULL;
    battleRecords->unknown_738_ = NULL;
    battleRecords->unknown_73c_ = NULL;
    battleRecords->unknown_734_ = NULL;
    InitKeyMenuCursor_0205bef8((KeyMenuCursor_0205bef8*)battleRecords->unknown_750_);
    battleRecords->obj3D_790_.Initialize();
    InitFollowCamera_020a2010(battleRecords->camera_83c_);
    battleRecords->pSelectionScript_b04_ = NULL;
    battleRecords->pAccoladeDisplay_b08_ = NULL;
    battleRecords->pDisplayEntry_b0c_ = NULL;
    battleRecords->state_b10_ = 0;
    battleRecords->step_b11_ = 0;
    battleRecords->loadStep_b12_ = 0;
    battleRecords->unknown_b13_ = 0;
    battleRecords->commentId_b14_ = -1;
    battleRecords->commentFileId_b16_ = -1;
    battleRecords->flags_b18_ = 0;
    battleRecords->unknown_b1c_ = 0;
    battleRecords->loadTaskId_b20_ = 0;
    battleRecords->isSubScreenOnly_b24_ = 0;
    battleRecords->listId_b28_ = 0;
    battleRecords->firstVisibleIndex_b29_ = 0;
    battleRecords->isHostDisconnectHandled_b2a_ = 0;
    battleRecords->unknown_b2c_ = 0;
    battleRecords->unknown_b30_ = NULL;
    battleRecords->pRecordsSummary_b34_ = NULL;
    battleRecords->unknown_b38_ = NULL;
#if !defined(jpn)
    battleRecords->pAccoladeNames_b3c_ = NULL;
#endif
    ClearPlayTime_ov008_02184598(&battleRecords->unknown_b40_[0]);
    ClearPlayTime_ov008_02184598(&battleRecords->unknown_b40_[1]);
    Struct_ov008_021843f8* recordsBase = inline_ov008_021843f8(GameState::GetInstance());
    if (recordsBase->battleRecords_3c_.accoladeCount_10_0_ != 0)
        battleRecords->flags_b18_ |= 0x2000;
    if (recordsBase->battleRecords_3c_.unknown_90_.clearAccoladeId_12_7_ != 0)
        battleRecords->flags_b18_ |= 4;
    BuildBattleRecordsMenuEntries_ov008_02186cec(battleRecords);
}

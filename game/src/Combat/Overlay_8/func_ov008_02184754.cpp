#include <globaldefs.h>
#include <Memory/SafeAllocator.h>
#include <World/Object3D.h>
#include <GameState/GameState.h>

struct Struct_01ff8b48_26 {
    unsigned short unknown_0_;
    unsigned char unknown_2_;
    unsigned char unknown_3_;
};

struct Struct_01ff8b48_13 {
    int unknown_0_[0x18 / 4];
};

struct Struct_ov003_021594c4 {
    int unknown_0_[0x20 / 4];
};

struct Struct_02081870_2 {
    int unknown_0_[0xbc / 4];
};

struct Struct_ov006_02158478 {
    int unknown_0_[0xe0 / 4];
};

struct Struct_ov009_02186e00_2 {
    int unknown_0_[0x40 / 4];
};

struct Struct_ov008_021842a0_2 {
    SafeAllocator unknown_0_;
    SafeAllocator subBGAllocator_14_;
    SafeAllocator unknown_28_;
    SafeAllocator spriteAllocator_3c_;
    SafeAllocator subSpriteAllocator_50_;
    SafeAllocator unknown_64_;
    SafeAllocator workAllocator_78_;
    SafeAllocator accoladeTableAllocator_8c_;
    Struct_01ff8b48_13 unknown_a0_;
    char* unknown_b8_;
    char unknown_bc_[0x14];
    Struct_ov003_021594c4 unknown_d0_[3];
    Struct_02081870_2 unknown_130_;
    Struct_ov006_02158478 unknown_1ec_[6];
    void* unknown_72c_;
    void* unknown_730_;
    void* unknown_734_;
    void* unknown_738_;
    void* unknown_73c_;
    void* unknown_740_;
    unsigned char unknown_744_[8];
    unsigned char entryCount_74c_;
    Struct_ov009_02186e00_2 unknown_750_;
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
    void* pAccoladeNames_b3c_;
    Struct_01ff8b48_26 unknown_b40_[2];
};

typedef void (Struct_ov008_021842a0_2::*Type_02000c9c_12)(unsigned int ticks);

struct Struct_ov008_0218b340 {
    Type_02000c9c_12 unknown_0_[15];
};

extern Struct_ov008_0218b340 data_ov008_0218b340;
extern Type_02000c9c_12 gNullMemberFunctionPointer_020e6d5c;

struct Struct_ov008_02184754;
struct SelectionScript_0209ff6c;

extern "C" void RestoreBattleRecordsModelStandAnimation_ov008_021870e4(Struct_ov008_02184754* battleRecords, unsigned int tickCount);
extern "C" void UpdateSelectionScript_0209ff6c(SelectionScript_0209ff6c* script);

extern "C" {
void CloseBattleRecordsOnHostDisconnect_ov008_02188ef0(Struct_ov008_021842a0_2* battleRecords);
unsigned char UpdateTextWindowManager_0205d0e0(Struct_02081870_2* windowManager, int ticks);
void UpdateBattleRecordsModelRotation_ov008_02186e4c(Struct_ov008_021842a0_2* battleRecords, unsigned int tickCount);
void UpdateBattleRecordsPlayTime_ov008_0218747c(Struct_ov008_021842a0_2* battleRecords, int playTimeIndex);
void UpdateAccoladeDisplay_ov023_021eb43c(void* display);
}

// USA: UpdateBattleRecords_ov008_02184754
extern "C" ARM int UpdateBattleRecords_ov008_02184754(Struct_ov008_021842a0_2* battleRecords)
{
    CloseBattleRecordsOnHostDisconnect_ov008_02188ef0(battleRecords);
    unsigned int tickCount = GameState::GetInstance()->GetTickCount();
    if (tickCount == 0)
        tickCount = 1;
    UpdateTextWindowManager_0205d0e0(&battleRecords->unknown_130_, tickCount);
    UpdateBattleRecordsModelRotation_ov008_02186e4c(battleRecords, tickCount);
    battleRecords->obj3D_790_.AdvanceEffects();
    RestoreBattleRecordsModelStandAnimation_ov008_021870e4((Struct_ov008_02184754*)battleRecords, tickCount);
    UpdateBattleRecordsPlayTime_ov008_0218747c(battleRecords, 0);
    UpdateBattleRecordsPlayTime_ov008_0218747c(battleRecords, 1);
    Struct_ov008_0218b340 handlerTable = data_ov008_0218b340;
    handlerTable.unknown_0_[14] = gNullMemberFunctionPointer_020e6d5c;
    if (handlerTable.unknown_0_[battleRecords->state_b10_] == NULL)
        return 0;
    (battleRecords->*handlerTable.unknown_0_[battleRecords->state_b10_])(tickCount);
    if (battleRecords->pSelectionScript_b04_ != NULL)
        UpdateSelectionScript_0209ff6c((SelectionScript_0209ff6c*)battleRecords->pSelectionScript_b04_);
    if (battleRecords->pAccoladeDisplay_b08_ != NULL)
        UpdateAccoladeDisplay_ov023_021eb43c(battleRecords->pAccoladeDisplay_b08_);
    if (battleRecords->state_b10_ == 14)
        return 1;
    return 0;
}

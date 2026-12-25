#include <globaldefs.h>

#if defined(jpn)
enum { Enum_0201bdac_1788 = 0x4ec, Enum_0201bdac_1860 = 0x784, Enum_0201bdac_2920 = 0x948, Enum_0201bdac_1861 = 0x785, Enum_0201bdac_1862 = 0x786, Enum_0201bdac_72 = 0x88, Enum_0201bdac_3000 = 0x998 };
#else
enum { Enum_0201bdac_1788 = 0x6fc, Enum_0201bdac_1860 = 0x744, Enum_0201bdac_2920 = 0xb68, Enum_0201bdac_1861 = 0x745, Enum_0201bdac_1862 = 0x746, Enum_0201bdac_72 = 0x48, Enum_0201bdac_3000 = 0xbb8 };
#endif

#include "GameState/GameState.h"
#include "Grotto/Main/GrottoStruct.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void ResetTreasureMapRewardTask_ov017_021a9bc4(void* task, int triggerConditionValue);
extern "C" void GenerateTreasureMapReward_ov017_021a9a9c(void* task, int mapType, int qualityOrLegacyBossID, int seedOrLegacyBossLevel, int mapLocation);
extern "C" void func_ov017_021aa4cc(void* arg0, int arg1);
extern "C" void* func_0202ae18(void);
extern "C" void ApplyEventFlagsToMap_020ae53c(int isSendAllowed);

extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" int IsQueueEmpty_02046b08(void** queue);

struct QueueNode_0201bdac { char unknown_0_[2]; unsigned char isQueued_2_; char unknown_3_; QueueNode_0201bdac* pNext_4_; };
struct Queue_0201bdac_2 { QueueNode_0201bdac* pHead_0_; QueueNode_0201bdac* pTail_4_; };
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2* queue, QueueNode_0201bdac* node);

struct Struct_0201bdac_3 { unsigned char unknown_0_; unsigned char unknown_1_[7]; unsigned char unknown_8_; };
extern "C" void func_020d9850(Struct_0201bdac_3* arg0);

extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);

struct Struct_0201bdac_4;
extern "C" int IsPartyDead_02086b98(Struct_0201bdac_4* party);

// USA: RunPendingZoneRequests_0201bdac
extern "C" ARM void RunPendingZoneRequests_0201bdac(unsigned char* zone) {
    GameState* gameState = GameState::GetInstance();
    unsigned char* gameResources = (unsigned char*)GetGameResources();
    Queue_0201bdac_2* queue = *(Queue_0201bdac_2**)(gameResources + 0x3000 + Enum_0201bdac_1788);
    void* wireless = func_0202ae18();
    void* party = GetParty_02010828(gameState);

    if (!IsQueueEmpty_02046b08((void**)queue)) return;
    if (!IsBrightnessZero((GameResources*)gameResources, false)) return;
    if (!IsBrightnessZero((GameResources*)gameResources, true)) return;

    unsigned char pendingRequests = *(zone + 0x2000 + Enum_0201bdac_1860);
    if (pendingRequests & 1) {
        struct GrottoStruct* grotto = gameState->GetGrottoStruct();
        grotto->unknown_9 = 2;
        QueueNode_0201bdac* treasureMapTask = *(QueueNode_0201bdac**)(gameResources + 0x3000 + Enum_0201bdac_2920);
        ResetTreasureMapRewardTask_ov017_021a9bc4(treasureMapTask, 0);
        int mapLocation = 0;
        int mapType = *(zone + 0x2000 + Enum_0201bdac_1861);
        int qualityOrLegacyBossID = *(zone + 0x2000 + Enum_0201bdac_1862);
        int seedOrLegacyBossLevel = *(unsigned short*)(zone + 0x2700 + Enum_0201bdac_72);
        GenerateTreasureMapReward_ov017_021a9a9c(treasureMapTask, mapType, qualityOrLegacyBossID, seedOrLegacyBossLevel, mapLocation);
        AppendToQueue_020469b4(queue, treasureMapTask);
        *(zone + 0x2000 + Enum_0201bdac_1860) &= ~1;
        return;
    }
    if (pendingRequests & 2) {
        Struct_0201bdac_3* evacOfferTask = *(Struct_0201bdac_3**)(gameResources + 0x3000 + Enum_0201bdac_3000);
        func_020d9850(evacOfferTask);
        AppendToQueue_020469b4(queue, (QueueNode_0201bdac*)evacOfferTask);
        *(zone + 0x2000 + Enum_0201bdac_1860) &= ~2;
        return;
    }
    if (pendingRequests & 4) {
        ApplyEventFlagsToMap_020ae53c(0);
        *(zone + 0x2000 + Enum_0201bdac_1860) &= ~4;
        return;
    }

    if (IsLocalWirelessOn_0202b7d8((int*)wireless)) {
        if (IsPartyDead_02086b98((Struct_0201bdac_4*)party) != 0 || (*(zone + 0x2000 + Enum_0201bdac_1860) & 8)) {
            func_ov017_021aa4cc(gameResources, 1);
        }
    }
    *(zone + 0x2000 + Enum_0201bdac_1860) = 0;
}

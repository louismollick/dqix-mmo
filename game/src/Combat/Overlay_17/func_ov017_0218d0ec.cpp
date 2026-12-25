#if defined(jpn)
enum { Enum_ov017_0218d0ec_1788 = 0x4ec, Enum_ov017_0218d0ec_1816 = 0x508 };
#else
enum { Enum_ov017_0218d0ec_1788 = 0x6fc, Enum_ov017_0218d0ec_1816 = 0x718 };
#endif

#include <globaldefs.h>
#include "Graphics/LightingManager.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif



extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* func_0202ae18(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" void* func_0205ec34(void);
extern "C" void SetFlag_0206df6c(void* flagManager, unsigned char* flags, int flagIndex, int isSet);

struct QueueNode_02015438;
extern "C" int GetQueueHeadType_02046b24(struct QueueNode_02015438** queue);
extern "C" unsigned char GetGameMode_0200fb9c(char* gameState);
extern "C" int GetTitleState_0201201c(void* gameState);

struct Struct_ov017_0218d0ec_3;

extern "C" void SendDayTimer_ov017_021cdaa0(void);
extern "C" int IsBattleSceneRunning_ov017_021b8b54(void* battleManager);

struct Struct_ov017_0218d0ec_4 { unsigned char unknown_0_[0x94]; float dayNightTimer_94_; int timeOfDayIndex_98_; };

struct Struct_ov017_0218d0ec { unsigned char unknown_0_[8]; unsigned char* pMapRecord_8_; };
struct Struct_ov017_0218d0ec_2 { unsigned char zoneType_0_0_ : 4; unsigned char unknown_0_4_ : 4; };

// USA: UpdateDayTimer_ov017_0218d0ec
extern "C" ARM void UpdateDayTimer_ov017_0218d0ec(unsigned char* gameResources) {
    GameState* gameState = GameState::GetInstance();
    Struct_ov017_0218d0ec* zone = (Struct_ov017_0218d0ec*)GetZone3D_02012fe4();
    void* wireless = func_0202ae18();

    if (GetQueueHeadType_02046b24(*(struct QueueNode_02015438***)(gameResources + 0x3000 + Enum_ov017_0218d0ec_1788)) == 3) return;
    if (GetGameMode_0200fb9c((char*)gameState) == 6) return;
    if (GetTitleState_0201201c(gameState) == 5) return;

    Struct_ov017_0218d0ec_2* zoneTypeBits = (Struct_ov017_0218d0ec_2*)(zone->pMapRecord_8_ + 0xc);
    unsigned int zoneType = zoneTypeBits->zoneType_0_0_;
    int var5 = 1;
    if (zoneType != 0 && zoneType != 7) var5 = 0;

    int previousTimeOfDay = gameState->GetTimeOfDay();
    if (var5 != 0) {
        ((GameState*)((struct Struct_ov017_0218d0ec_3*)gameState))->AdvanceDayTimer();
    }

    int timeOfDay = gameState->GetTimeOfDay();
    if (IsNotLocalWirelessGuest_0202c508(wireless) != 0 && previousTimeOfDay != timeOfDay) {
        SendDayTimer_ov017_021cdaa0();
    }

    if (GetQueueHeadType_02046b24(*(struct QueueNode_02015438***)(gameResources + 0x3000 + Enum_ov017_0218d0ec_1788)) == 0xa) {
        if (IsBattleSceneRunning_ov017_021b8b54(*(void**)(gameResources + 0x3000 + Enum_ov017_0218d0ec_1816)) != 0) return;
    }
    if (GetQueueHeadType_02046b24(*(struct QueueNode_02015438***)(gameResources + 0x3000 + Enum_ov017_0218d0ec_1788)) == 4) return;
    if (GetQueueHeadType_02046b24(*(struct QueueNode_02015438***)(gameResources + 0x3000 + Enum_ov017_0218d0ec_1788)) == 0x16) return;

    Struct_ov017_0218d0ec_4* lightingManager = (Struct_ov017_0218d0ec_4*)LightingManager::GetInstance();
    int lightingTimeOfDay = lightingManager->timeOfDayIndex_98_;
    if (lightingTimeOfDay != gameState->GetTimeOfDay()) {
        if (gameState->GetTimeOfDay() == 1 || gameState->GetTimeOfDay() == 0) {
            void* flagManager = func_0205ec34();
            SetFlag_0206df6c(flagManager, (unsigned char*)flagManager + 0x8c, 0x1140, 1);
        }
    }

    lightingManager->dayNightTimer_94_ = gameState->GetDayTimer();
    lightingManager->timeOfDayIndex_98_ = gameState->GetTimeOfDay();
}

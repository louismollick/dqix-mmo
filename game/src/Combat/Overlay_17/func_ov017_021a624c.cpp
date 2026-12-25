#include <globaldefs.h>

#include "Combat/BattleSkillEligibility.h"
#include "GameState/GameState.h"
#include "Grotto/Main/GrottoStruct.h"
#include "Resource/GameResources.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define GLOB1C_FLAG_021a624c 0x868
#else
#define GLOB1C_FLAG_021a624c 0x998
#endif

#if defined(jpn)
#define func_020daf90 func_020dc998
#endif

extern "C" void* func_0202ae18(void);
extern "C" Zone3D* GetZone3D_02012fe4(void);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);

extern "C" int GetGestureDirection_02039750(void* object);
extern "C" int GetMessageWindow_020421a0();
extern "C" void* func_020daf90(void);
extern "C" int IsQueueEmpty_02046b08(void** queue);

struct Struct_02015a2c_2;
extern "C" int func_02015a2c(struct Struct_02015a2c_2* arg0);

extern "C" int func_020db2d4(void* arg0);

extern "C" void UnloadPutMapAwayButton_ov017_021a5bac(unsigned char* gameResources);
extern "C" void func_ov017_021a5b48(unsigned char* arg0);
extern "C" void LoadPutMapAwayButton_ov017_021a5cbc(GameResources* gameResources);

typedef union {
    unsigned short unknown_0_;
    struct {
        unsigned short unknown_0_0_ : 2;
        unsigned short unknown_0_2_ : 4;
        unsigned short unknown_0_6_ : 1;
        unsigned short unknown_0_7_ : 1;
        unsigned short unknown_1_0_ : 5;
        unsigned short unknown_1_5_ : 1;
        unsigned short unknown_1_6_ : 2;
    };
} Struct_ov017_021a624c;

static inline Struct_ov017_021a624c inline_ov017_021a624c() {
    return *(volatile Struct_ov017_021a624c*)0x400000a;
}

static inline Struct_ov017_021a624c inline_ov017_021a624c_2() {
    volatile Struct_ov017_021a624c* var0 = (volatile Struct_ov017_021a624c*)0x400000c;
    return *var0;
}

// USA: UpdatePutMapAwayButton_ov017_021a624c
extern "C" ARM void UpdatePutMapAwayButton_ov017_021a624c(GameResources* gameResources) {
    void* wireless = func_0202ae18();
    GameState* gameState = GameState::GetInstance();
    GameObject* protagonist = gameState->GetProtagonist();
    if (protagonist == 0) return;

    int gestureDirection = GetGestureDirection_02039750(protagonist);
    int messageWindow = GetMessageWindow_020421a0();
    GrottoStruct* grotto;
    Zone3D_StructPtr_8* currentMap;
    Zone3D* zone = GetZone3D_02012fe4();
    currentMap = zone->pUnknownStruct_8_;
    grotto = gameState->GetGrottoStruct();
    void* loadingIndicator = func_020daf90();

    if (gameState->GetGrottoStruct()->unknown_0[0] == 0 ||
        gameResources->unknown_4080_ != 0 || gestureDirection != -1 ||
        !IsQueueEmpty_02046b08((void**)gameResources->unknown_ptr_array_36fc[0]) ||
        IsLocalWirelessGuest_0202c540(wireless) ||
        IsInGrotto_020117f0(GameState::GetInstance()) != 0 ||
        *(int*)((char*)messageWindow + GLOB1C_FLAG_021a624c) != 0 ||
        func_02015a2c((struct Struct_02015a2c_2*)zone) ||
        currentMap == 0 || currentMap->unknown_c_low_ != 0 ||
        func_020db2d4(loadingIndicator)) {
        grotto->unknown_0[2] = 1;
        UnloadPutMapAwayButton_ov017_021a5bac((unsigned char*)gameResources);
    } else if (*(int*)(gameResources->unknown_4094 + 0x12c) == 0) {
        *(Struct_ov017_021a624c*)gameResources->unknown_ptr_array_4088[0] = inline_ov017_021a624c();
        *(Struct_ov017_021a624c*)gameResources->unknown_ptr_array_4088[1] = inline_ov017_021a624c_2();
        grotto->unknown_0[2] = 0;
        func_ov017_021a5b48((unsigned char*)gameResources);
        *(int*)(gameResources->unknown_4094 + 0x12c) = 1;
    } else {
        LoadPutMapAwayButton_ov017_021a5cbc(gameResources);
    }
}

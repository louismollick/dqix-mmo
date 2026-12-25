#include <globaldefs.h>
#include "GameState/GameState.h"
#include "NitroSDK/OverlayId.h"

struct MenuTask_0206f81c_2;
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
struct Queue_020469f8;
struct QueueNode_020469f8_2;
struct SafeAllocator;
struct GameResources;
struct Struct_020213fc;

extern "C" int GetResources_0200fb8c(int* gameState);
extern "C" void ResetMenuTask_ov017_021b2174(unsigned char* node);
extern "C" void SetMenuTaskFileName_ov017_021b2ba0(MenuTask_0206f81c_2* menuTask, char* fileName);
extern "C" void SetMenuTaskSetupFunction_ov017_021b2bd0(void* menuTask, int setupFunction, int overlayId);
extern "C" void PrependToQueue_020469f8(Queue_020469f8* queue, QueueNode_020469f8_2* node);
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2* queue, QueueNode_0201bdac* node);
void SetBrightness(GameResources* resources, int brightness, int frames);
extern "C" void SetSubScreenFadeInHeld_020213fc(Struct_020213fc* subScreenDisplay, int isHeld);
extern "C" void SetupTreasureMapMenu_ov004_02165df4(SafeAllocator* allocator, void* menu);
extern char gTreasureMapMenuFileName_ov017_021d7831;

// USA: func_ov017_021a9ff0
extern "C" ARM void func_ov017_021a9ff0(int arg0) {
#if defined(jpn)
 enum {Enum_ov017_021a9ff0_15180=0x392c, Enum_ov017_021a9ff0_14076=0x34ec};
#else
 enum {Enum_ov017_021a9ff0_15180=0x3b4c, Enum_ov017_021a9ff0_14076=0x36fc};
#endif
    GameResources* var0 = (GameResources*)GetResources_0200fb8c((int*)GameState::GetInstance());
    Struct_020213fc* var1;
    void* var2;
    unsigned char* var3;
    var3 = *(unsigned char**)((char*)var0 + Enum_ov017_021a9ff0_15180);
#if defined(jpn)
    var1 = *(Struct_020213fc**)((char*)var0 + 0x34c0);
#else
    var1 = *(Struct_020213fc**)((char*)var0 + 0x36d0);
#endif
    var2 = *(void**)((char*)var0 + Enum_ov017_021a9ff0_14076);
    ResetMenuTask_ov017_021b2174(var3);
    SetMenuTaskFileName_ov017_021b2ba0((MenuTask_0206f81c_2*)var3, &gTreasureMapMenuFileName_ov017_021d7831);
    SetMenuTaskSetupFunction_ov017_021b2bd0(var3, (int)SetupTreasureMapMenu_ov004_02165df4, OVERLAY_ID(4));
    if (arg0) {
        PrependToQueue_020469f8((Queue_020469f8*)var2, (QueueNode_020469f8_2*)var3);
    } else {
        AppendToQueue_020469b4((Queue_0201bdac_2*)var2, (QueueNode_0201bdac*)var3);
    }
    SetBrightness(var0, -16, 0x19);
    SetSubScreenFadeInHeld_020213fc(var1, 1);
}

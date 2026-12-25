#include <globaldefs.h>
#if defined(jpn)
enum { Enum_0202b1f4_23752 = 0x5a68 };
#else
enum { Enum_0202b1f4_23752 = 0x5cc8 };
#endif

#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02046708 func_02047528
#endif

extern "C" void* func_020d6c00(void);
struct GlobalFlags_02012de8;
extern "C" int func_02046708(struct GlobalFlags_02012de8* arg0, unsigned int arg1);
extern "C" int func_0202b284(int arg0, int arg1);
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
extern "C" void EndLocalWirelessSession_ov017_021c37a4(void);
struct GameResources;
void SetBrightness(GameResources*, int, int);
struct Struct_02011544;
extern "C" void RequestErrorScreen_02011544(struct Struct_02011544* gameState);

// USA: WaitForLocalWirelessLinkIdle_0202b1f4
extern "C" ARM int WaitForLocalWirelessLinkIdle_0202b1f4(int* wireless) {
    GameState* gameState = GameState::GetInstance();
    int gameResources = ((int)GetGameResources());
    struct GlobalFlags_02012de8* globalFlags = (struct GlobalFlags_02012de8*)func_020d6c00();
    if (func_02046708(globalFlags, 0x1000000)) {
        return 3;
    }
    int status = func_0202b284((int)wireless, 1);
    if ((unsigned int)((status + 0xfe) & 0xff) > 1) {
        return status;
    }
    SetGlobalFlags_020466e4((unsigned int*)globalFlags, 0x1000000);
    EndLocalWirelessSession_ov017_021c37a4();
    SetBrightness((GameResources*)gameResources, -16, 10);
    *(unsigned char*)((char*)gameState + Enum_0202b1f4_23752) = 4;
    RequestErrorScreen_02011544((struct Struct_02011544*)gameState);
    *wireless = 3;
    return 3;
}

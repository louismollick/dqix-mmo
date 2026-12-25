#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" int* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" int func_ov017_02195760(int arg0);
extern "C" void func_020e3778(unsigned char* arg0);
extern "C" void SendJoinLockCommand_ov017_021ced48(int command, unsigned char playerIndex);
struct LocalWireless_0202b2f0;
extern "C" int IsLocalWirelessPlayerDisconnected_0202c578(struct LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);

// USA: func_020e35a0
extern "C" ARM void func_020e35a0(unsigned char* arg0) {
    GameState* var0 = GameState::GetInstance();
    int var1 = ((int)GetGameResources());
    int* var2 = func_0202ae18();
    if (!IsLocalWirelessOn_0202b7d8(var2)) return;

    if (IsNotLocalWirelessGuest_0202c508(var2)) {
        int var3;
        if (func_ov017_02195760(var1)) {
            for (var3 = 0; var3 < 4; var3++) {
                if (arg0[0] & (1 << var3)) {
                    if (var3 == 0) {
                        func_020e3778(arg0);
                    } else {
                        SendJoinLockCommand_ov017_021ced48(1, (unsigned char)var3);
                    }
                }
            }
            arg0[1] |= arg0[0];
            arg0[0] = 0;
        }
        for (var3 = 1; var3 < 4; var3++) {
            if (!var0->GetGameObjectByIndex(var3) || IsLocalWirelessPlayerDisconnected_0202c578((struct LocalWireless_0202b2f0*)var2, var3)) {
                arg0[0] &= ~(1 << var3);
                arg0[1] &= ~(1 << var3);
            }
        }
    } else {
        if (IsLocalWirelessPlayerDisconnected_0202c578((struct LocalWireless_0202b2f0*)var2, 0)) {
            arg0[2] = 1;
        }
    }
}

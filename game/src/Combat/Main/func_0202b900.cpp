#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"

extern char data_020feffc[];

extern "C" int GetLocalWirelessLinkState_0202d6a8(void);
extern "C" int EndLocalWirelessHostSearch_0202d0b4(void);
void SleepCurrentContext(unsigned int);
extern "C" int func_0202dc40(int arg0, void* arg1);
unsigned long long GetCurrentTimestamp(void);

// USA: func_0202b900
extern "C" ARM int func_0202b900(int* arg0, unsigned char* arg1) {
    char* var0;
    int var1;
    int var2;
    int var3;
    int var4;
    int var5;
    GameState* var6;
    unsigned long long var7;

    var1 = 0;
    while (GetLocalWirelessLinkState_0202d6a8() == 2) {
        EndLocalWirelessHostSearch_0202d0b4();
        var1++;
        if (var1 > 0x1388) {
            return -1;
        }
        SleepCurrentContext(1);
    }

    var1 = 0;
    while (GetLocalWirelessLinkState_0202d6a8() != 1) {
        var1++;
        if (var1 > 0x1388) {
            return -1;
        }
        SleepCurrentContext(1);
    }

    var3 = arg0[3];
    var2 = -1;
    var4 = 0;
    var5 = 0xc0;
    var0 = (char*)arg0;
    var0 += 0x10;

    for (; var4 < var3; var4++) {
        if (memcmp(arg1, var0 + var4 * var5 + 4, 6) == 0) {
            func_0202dc40(5, data_020feffc + var4 * var5);
            *arg0 = 6;
            var6 = GameState::GetInstance();
            var7 = GetCurrentTimestamp();
            *(unsigned int*)((char*)var6 + 0x3f0) = (unsigned int)var7;
            var2 = var4;
            *(unsigned int*)((char*)var6 + 0x3f4) = (unsigned int)(var7 >> 32);
            break;
        }
    }
    return var2;
}

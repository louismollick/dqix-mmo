#include <globaldefs.h>
extern "C" int StopWirelessExchange_020d5aec(int);

extern char gLocalWirelessLink_021015a0;
extern "C" void func_0202ccdc(void*);
extern "C" void SetLocalWirelessLinkError_0202c848(int);

// USA: func_0202cca4
extern "C" ARM int func_0202cca4(void) {
    int var0;
    *(int*)(&gLocalWirelessLink_021015a0 + 0x10) = 3;
    var0 = StopWirelessExchange_020d5aec((int)((void*)func_0202ccdc));
    if (var0 == 2) return 1;
    SetLocalWirelessLinkError_0202c848(var0);
    return 0;
}

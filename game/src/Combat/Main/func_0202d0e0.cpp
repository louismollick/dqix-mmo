#include <globaldefs.h>
extern "C" int StopWirelessSearch_020d5490(int);

extern "C" int func_0202d108(void*);
extern "C" void SetLocalWirelessLinkError_0202c848(int errorCode);

// USA: func_0202d0e0
extern "C" ARM int func_0202d0e0(void) {
    int var0 = StopWirelessSearch_020d5490((int)(func_0202d108));
    if (var0 == 2) {
        return 1;
    }
    SetLocalWirelessLinkError_0202c848(var0);
    return 0;
}

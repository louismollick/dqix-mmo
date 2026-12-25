#include <globaldefs.h>
#include "std_library_functions.h"

extern int gPageTag_ov012_0218b312;
extern "C" int BuildProfileText_02099304(const char* profile, int profileName, int profileScript, int profileScriptSize, void* profileText, int bufferSize, int profileTextFlags, void* locationText, void* titleText);

// USA: func_ov012_0218ae74
extern "C" ARM int func_ov012_0218ae74(unsigned char* arg0, const char* arg1) {
    arg0[0x1335] = 1;
    int var0 = 1;

    memset(*(void**)(arg0 + 0x1374), 0, 0x960);

    BuildProfileText_02099304(arg1, *(int*)(arg0 + 0x13b0), *(int*)(arg0 + 0x13b4), *(int*)(arg0 + 0x13b8),
                  *(void**)(arg0 + 0x1374), 0x960, 0, arg0 + 0x1440, arg0 + 0x1400);

    char* var1 = (char*)*(void**)(arg0 + 0x1374);
    char* var2 = strstr(var1, (const char*)&gPageTag_ov012_0218b312);

    if (var2 == 0) {
        var0 = 0;
        arg0[0x14bd] = 0;
        arg0[0x1334] = 0;
        arg0[0x1335] = 0;
    } else if (arg0[0x14bd] == 0) {
        *var2 = 0;
    } else {
        var1 = var2 + strlen(*(char**)(arg0 + 0x13b0)) + 0xb;
    }

    memset(*(void**)(arg0 + 0x13bc), 0, 0xf2);
    unsigned int var3 = strlen(var1);
    memcpy(*(void**)(arg0 + 0x13bc), var1, var3);

    return var0;
}

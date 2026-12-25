#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" unsigned long long ComputeDownloadCheckRemainder_ov023_021f6324(int downloadSize, unsigned char* downloadBytes);
extern "C" void InitRC4State_ov031_022118a8(void* state, unsigned char* key, int keyLength);
extern "C" void ApplyRC4Keystream_ov031_02211938(unsigned char* ctx, const unsigned char* in, int len, unsigned char* out);
extern unsigned char gRC4Key_ov023_021fe3c8[];

// USA: func_ov023_021f5cd8
extern "C" ARM int func_ov023_021f5cd8(unsigned char* arg0, int arg1, unsigned char* arg2) {
    if (ComputeDownloadCheckRemainder_ov023_021f6324(arg1, arg0) != 0) {
        return 0;
    }
    char var0[0x104];
    char* var1 = (char*)gRC4Key_ov023_021fe3c8;
    int var2 = strlen(var1);
    InitRC4State_ov031_022118a8(var0, (unsigned char*)var1, var2);
    ApplyRC4Keystream_ov031_02211938((unsigned char*)var0, arg0, arg1 - 4, arg2);
    memcpy(arg0, arg2, arg1 - 4);
    return 1;
}

#include <globaldefs.h>
#include "std_library_functions.h"
#include "Resource/StringList.h"

extern int gRandomNameCounts_ov009_0218a9ac[];

struct Struct_0201099c_3;

// USA: func_ov009_0218a8b8
extern "C" ARM void func_ov009_0218a8b8(void* arg0) {
    char* var0 = (char*)arg0;
    void** var1 = *(void***)(var0 + 0xdb0);
    void* var2 = var1[*(unsigned char*)(var0 + 0xda3)];
    int var3;
    int var4;
    int var5;
    unsigned char var6;

    memset(var2, 0, 0x48);

    var6 = *(unsigned char*)(var0 + 0xda3);
    int var7 = gRandomNameCounts_ov009_0218a9ac[var6];
    var3 = rand() % var7;

    var6 = *(unsigned char*)(var0 + 0xda3);
    int var8 = var6 * 1000;
    var8 += 0xe20;
    var8 += 0x4000;
    var4 = (short)(var3 + var8);
    var5 = ((int)((StringList*)((struct Struct_0201099c_3*)(var0 + 0xe0)))->GetString(var4));

    sprintf((char*)var2, (const char*)(long)var5);
}

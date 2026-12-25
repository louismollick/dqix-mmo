#include <globaldefs.h>
#include "Resource/StringList.h"

struct StringTable_0201099c_14;
extern int gItemDescriptionPath_020f2a3c;
extern int gItemDescriptionFileName_020f2a24;

struct Struct_020dcfc8 { unsigned char unknown_0_[0x18]; };

// JPN: func_020de9cc
// USA: func_020dcfc8
extern "C" ARM void func_020dcfc8(int arg0, char* arg1) {
    if (arg0 > 0 && arg1 != NULL) {
        int var2, var3;
        arg1[0] = 0;
        var3 = gItemDescriptionPath_020f2a3c;
        var2 = gItemDescriptionFileName_020f2a24;
        StringList var0;
        ((StringList*)((StringTable_0201099c_14*)&var0))->Reset();
        GetStringFromNAT((char*)((int)arg1), (const char*)((void*)var2), arg0, 0, 1, (const char*)(var3));
    }
}

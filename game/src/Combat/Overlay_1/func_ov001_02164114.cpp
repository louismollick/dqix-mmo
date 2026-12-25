#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void SetScriptNatives_ov017_021d4cc0(void* scriptVM, int* natives, int nativeCount);

struct Struct_ov001_02164d6c { unsigned int unknown_0_; int unknown_4_; };
extern struct Struct_ov001_02164d6c data_ov001_02164d6c[];
extern int gEventScriptNatives_ov001_02165d74[1000];

// USA: func_ov001_02164114
extern "C" ARM void func_ov001_02164114(void* arg0) {
    memset(gEventScriptNatives_ov001_02165d74, 0, 0xfa0);
    struct Struct_ov001_02164d6c* var0 = data_ov001_02164d6c;
    while (var0 != 0) {
        if (var0->unknown_0_ == 0) {
            break;
        }
        if (var0->unknown_4_ >= 0 && var0->unknown_4_ < 0x3e8) {
            if (gEventScriptNatives_ov001_02165d74[var0->unknown_4_] != 0) {
                while (1) {}
            }
            gEventScriptNatives_ov001_02165d74[var0->unknown_4_] = var0->unknown_0_;
        }
        var0++;
    }
    SetScriptNatives_ov017_021d4cc0(arg0, gEventScriptNatives_ov001_02165d74, 0x3e8);
}

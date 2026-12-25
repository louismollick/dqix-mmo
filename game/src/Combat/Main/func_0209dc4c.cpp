#include <globaldefs.h>
#if defined(jpn)
#define data_02109cc4 data_0210997c
#define data_020f1758 data_020f18c0
#endif
#include "std_library_functions.h"

struct Struct_020f1758 {
    int native_0_;
    int nativeIndex_4_;
};

extern int data_02109cc4[49];
extern struct Struct_020f1758 data_020f1758;

extern "C" void SetScriptNatives_ov017_021d4cc0(void*, int*, int);

// USA: SetQuestBattleScriptNatives_0209dc4c
extern "C" ARM void SetQuestBattleScriptNatives_0209dc4c(void* scriptVM) {
    memset(data_02109cc4, 0, sizeof(data_02109cc4));

    for (struct Struct_020f1758* var0 = &data_020f1758; var0 != NULL; var0++) {
        if (var0->native_0_ == 0) {
            break;
        }
        if (var0->nativeIndex_4_ >= 0 && var0->nativeIndex_4_ < 49) {
            if (data_02109cc4[var0->nativeIndex_4_] != 0) {
                for (;;) {}
            } else {
                data_02109cc4[var0->nativeIndex_4_] = var0->native_0_;
            }
        }
    }

    SetScriptNatives_ov017_021d4cc0(scriptVM, data_02109cc4, 49);
}

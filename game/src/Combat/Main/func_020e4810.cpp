#if !defined(jpn)
#include <globaldefs.h>
#include "Resource/GameStrings.h"

extern "C" void* AppendNameWithArticle_020e462c(void* outText, int article, int name, void* arg3);

struct Struct_020e4810 {
    int unknown_0_;
    int unknown_4_;
    unsigned int unknown_8_0_ : 18;
    unsigned int unknown_a_2_ : 6;
};

// USA: func_020e4810
extern "C" ARM void* func_020e4810(void* arg0, struct Struct_020e4810* arg1) {
    void* var0 = arg0;
    if (arg1->unknown_4_ != 0) {
        int var1 = ((int)GetArticleTemplate((short)(arg1->unknown_a_2_ + 0xc8)));
        var0 = AppendNameWithArticle_020e462c(arg0, var1, arg1->unknown_4_, arg1);
    }
    return var0;
}
#endif

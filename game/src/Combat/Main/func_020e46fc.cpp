#if !defined(jpn)
#include <globaldefs.h>
#include "Resource/GameStrings.h"

extern "C" void* AppendNameWithArticle_020e462c(void* outText, int article, int name, void* arg3);

struct Struct_020e46fc {
    int unknown_0_;
    int unknown_4_;
    unsigned int unknown_8_0_ : 6;
};

// USA: func_020e46fc
extern "C" ARM void* func_020e46fc(void* arg0, struct Struct_020e46fc* arg1) {
    void* var0 = arg0;
    if (arg1->unknown_0_ != 0) {
        int var1 = ((int)GetArticleTemplate((short)(arg1->unknown_8_0_ + 0x64)));
        var0 = AppendNameWithArticle_020e462c(arg0, var1, arg1->unknown_0_, 0);
    }
    return var0;
}
#endif

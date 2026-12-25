#include <globaldefs.h>

extern "C" int func_ov016_0218f2f0(void*);

// USA: SkipMovieFrame_ov016_0218e72c
extern "C" ARM int SkipMovieFrame_ov016_0218e72c(void* decoder) {
    if (decoder == NULL) return 0;
    return func_ov016_0218f2f0(decoder) == 1;
}

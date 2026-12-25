#include <globaldefs.h>

struct Struct_020401e4;
extern "C" ARM void ClearNPCSpriteCache_020401e4(struct Struct_020401e4* spriteCache);

// USA: func_020404ac
extern "C" ARM void* func_020404ac(struct Struct_020401e4* arg0) {
    ClearNPCSpriteCache_020401e4(arg0);
    return arg0;
}

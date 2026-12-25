#include <globaldefs.h>

extern "C" unsigned int func_020c7dcc();

struct Struct_0211155c {
    int unknown_0_;
    int unknown_4_;
};
extern Struct_0211155c gMemoryArenaState_0211155c;

// USA: func_020c862c
extern "C" ARM unsigned int func_020c862c(unsigned int arg0) {
    switch (arg0) {
    case 0:
        return 0x022a3200;
    case 2: {
        if (gMemoryArenaState_0211155c.unknown_4_ == 0 || (func_020c7dcc() & 3) == 1) return 0;
        return 0x023e0000;
    }
    case 3:
        return 0x01fff280;
    case 4:
        return 0x027e0080;
    case 5:
        return 0x027ff000;
    case 6:
        return 0x037f8000;
    case 1:
    default:
        return 0;
    }
}

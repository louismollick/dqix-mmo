#include <globaldefs.h>



extern void* gSpriteTextManager_02105244;

struct Struct_0203c284 {
    char unknown_0_[0x21];
    unsigned char unknown_21_;
    char unknown_22_[6];
};

// USA: func_0203c284
extern "C" ARM unsigned char func_0203c284(char* arg0) {
    char* var6 = (char*)gSpriteTextManager_02105244;
    if (var6 == NULL) return 0;
    {
        struct Struct_0203c284* var7 = (struct Struct_0203c284*)(var6 + 4);
        short var8 = *(short*)(arg0 + 0x14);
        if (var8 < 0) return 0;
        return var7[var8].unknown_21_;
    }
}


#include <globaldefs.h>
#include "Graphics/OBJSpriteSet.h"
enum { Enum_ov003_02173b4c_236 = 0xec };
enum { Enum_ov003_02173b4c_238 = 0xee };
enum { Enum_ov003_02173b4c_304 = 0x130 };
enum { Enum_ov003_02173b4c_278528 = 0x44000 };

struct Struct_ov003_02173b4c;
extern "C" void* func_ov003_02173bb0(Struct_ov003_02173b4c*, unsigned int);

// USA: func_ov003_02173b4c
extern "C" ARM void func_ov003_02173b4c(void* arg0) {
    unsigned char* var0 = (unsigned char*)arg0;
    unsigned int var1;
    void* var2;
    if (var0[Enum_ov003_02173b4c_236] == 0) {
        return;
    }
    if (var0[Enum_ov003_02173b4c_236] == 1) {
        if (var0[Enum_ov003_02173b4c_238] < 2) {
            return;
        }
    }
    var1 = 6;
    if (var0[0] != 0) {
        var1 = 7;
    }
    var2 = func_ov003_02173bb0((Struct_ov003_02173b4c*)((char*)arg0 + Enum_ov003_02173b4c_304), var1);
    if (var2 == 0) {
        return;
    }
    *(int*)((char*)var2 + 0x14) = Enum_ov003_02173b4c_278528;
    *(int*)((char*)var2 + 0x18) = 0x5f000;
    ((OBJSpriteSet*)((char*)arg0 + Enum_ov003_02173b4c_304))->DrawMetatile((OBJSpriteSet::Metatile*)(var2));
}

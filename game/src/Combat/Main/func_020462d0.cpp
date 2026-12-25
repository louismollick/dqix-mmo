#include <globaldefs.h>

struct Struct_0204166c;
extern "C" void func_020416c0(struct Struct_0204166c* arg0);

struct Struct_020462d0 {
    char unknown_0_[8];
    int bitmapIndex_8_;
    char unknown_c_[0x1c - 0xc];
};

// USA: ReleaseGlyphCodes_020462d0
extern "C" ARM void ReleaseGlyphCodes_020462d0(char* window, unsigned short* glyphCodes, int maxCodeCount) {
    if (glyphCodes == 0) {
        return;
    }
    if (maxCodeCount < 0) {
        return;
    }

    enum { Enum_020462d0_65281 = 0xff01 };

    for (int i = 0; i < maxCodeCount; i++) {
        unsigned short code = glyphCodes[i];
        glyphCodes[i] = Enum_020462d0_65281;
        if (code == Enum_020462d0_65281) {
            return;
        }
        if ((code & 0xff00) == 0xff00) {
            continue;
        }
        if (code >= 0x80) {
            continue;
        }
        struct Struct_020462d0* glyphSlot = &((struct Struct_020462d0*)(window + 0x9b8))[code];
        if (glyphSlot->bitmapIndex_8_ < 0) {
            continue;
        }
        int useCount = ((unsigned char*)(window + 0x17b8))[code] - 1;
        ((unsigned char*)(window + 0x17b8))[code] = useCount;
        if ((useCount & 0xff) != 0) {
            continue;
        }
        func_020416c0((struct Struct_0204166c*)glyphSlot);
        int* glyphSlotCounter = (int*)(window + 0x9b4);
        *glyphSlotCounter = (*glyphSlotCounter - 1) & 0x7f;
    }
}

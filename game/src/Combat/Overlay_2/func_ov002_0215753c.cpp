#include <globaldefs.h>

extern "C" void func_ov002_0215a658(void* arg0, int arg1);
extern "C" void RemoveItemFromHolder_ov002_0215a7b4(void* menu, int holderIndex, int itemId, int heldItemIndex, int isConsumableOnly);

// USA: func_ov002_0215753c
extern "C" ARM int func_ov002_0215753c(unsigned char* arg0) {
    int var5 = -1;

    if (*(short*)(arg0 + 0x1c00 + 0x12) != 0) {
        goto end;
    }

    if (*(short*)(arg0 + 0x1b00 + 0xf0) >= 0) {
        signed char var6 = *(signed char*)(arg0 + 0x1c00 + 0x20);
        var5 = 0x238e;
        func_ov002_0215a658(arg0, var6);
    }

    if (*(short*)(arg0 + 0x1c00 + 0x22) > 0) {
        if (*(short*)(arg0 + 0x1b00 + 0xea) == 2) {
            signed char var7 = *(signed char*)(arg0 + 0x1c00 + 0x20);
            short var8 = *(short*)(arg0 + 0x1c00 + 0x22);
            short var9 = *(short*)(arg0 + 0x1b00 + 0xe8);
            var5 = 0x2366;
            RemoveItemFromHolder_ov002_0215a7b4(arg0, var7, var8, var9, 0);
        }
    }

    if (*(int*)(arg0 + 0x1000 + 0xbbc) == 0x24) {
        var5 = 0x125d;
    }

end:
    return var5;
}

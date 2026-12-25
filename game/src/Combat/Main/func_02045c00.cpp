#include <globaldefs.h>

struct Struct_02045c00 {
    char unknown_0_[0x16];
    unsigned char unknown_16_0_ : 1;
    unsigned char unknown_16_1_ : 1;
    unsigned char unknown_16_2_ : 1;
    unsigned char unknown_16_3_ : 5;
    char unknown_17_;
    int unknown_18_;
};

struct MessageWindow_02045c00_2 {
    char unknown_0_[0x9b8];
    struct Struct_02045c00 unknown_9b8_[0x80];
    unsigned char glyphSlotUseCounts_17b8_[0x80];
    char unknown_1838_[0x123];
    unsigned char unknown_195b_;
};

// USA: func_02045c00
extern "C" ARM int func_02045c00(struct MessageWindow_02045c00_2* arg0, int arg1) {
    int var3;
    if (arg1 == 0) {
        return -1;
    }
    for (var3 = 0; var3 < 0x80; var3++) {
        struct Struct_02045c00* var4;
        if (arg0->glyphSlotUseCounts_17b8_[var3] == 0) continue;
        var4 = &arg0->unknown_9b8_[var3];
        if (arg1 != var4->unknown_18_) continue;
        if (arg0->unknown_195b_ & 0x80) {
            if (var4->unknown_16_2_) return var3;
        } else if (arg0->unknown_195b_ & 0x2) {
            if (var4->unknown_16_1_) return var3;
        } else {
            return var3;
        }
    }
    return -1;
}

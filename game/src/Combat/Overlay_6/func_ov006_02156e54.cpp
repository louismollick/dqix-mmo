#include <globaldefs.h>

#if defined(jpn)
#define LOW_REGION(j, u) (j)
#else
#define LOW_REGION(j, u) (u)
#endif
#include "Filesystem/BackgroundLoader.h"

#if defined(jpn)
#define func_0203be40 func_0203b898
#endif

#if defined(jpn)
#define func_0203bd08 func_0203b760
#endif

extern "C" void* func_0203bd08();
extern "C" unsigned int func_0203be40(void* arg0);

struct Struct_ov006_02156e54_2 {
    char unknown_0_[0x14];
    unsigned int pOAMEntries_14_;
    char unknown_18_[0x38 - 0x18];
    unsigned int vramStart_38_;
    unsigned int paletteIndex_3c_;
    int priority_40_;
    int unknown_44_;
    char unknown_48_[4];
    int unknown_4c_;
    char unknown_50_[0x5e - 0x50];
    unsigned char isSubScreen_5e_;
    char unknown_5f_[0x70 - 0x5f];
};

struct Struct_ov006_02156e54 {
    Struct_ov006_02156e54_2 unknown_0_;
    int loadTaskId_70_;
    short unknown_74_;
    short x_76_;
    short y_78_;
    unsigned char unknown_7a_;
};

extern "C" void func_ov006_0215479c(Struct_ov006_02156e54* arg0);

struct Struct_ov006_02154614 {
    char unknown_0_[LOW_REGION(0x714, 0x894)];
    Struct_ov006_02156e54 itemSprites_894_[4];
};

// USA: ResetItemSprites_ov006_02156e54
extern "C" ARM void ResetItemSprites_ov006_02156e54(Struct_ov006_02154614* krakPotMainScreen) {
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    Struct_ov006_02156e54* itemSprite = krakPotMainScreen->itemSprites_894_;
    for (unsigned char i = 0; i < 4; i++) {
        if (itemSprite->loadTaskId_70_ > 0)
            loader->RemoveTask(itemSprite->loadTaskId_70_);
        itemSprite->loadTaskId_70_ = -1;
        func_ov006_0215479c(itemSprite);
        itemSprite->unknown_0_.isSubScreen_5e_ = 0;
        itemSprite->unknown_0_.pOAMEntries_14_ = func_0203be40(func_0203bd08()) + (i << 6) + 0x100;
        itemSprite->unknown_0_.vramStart_38_ = i * 0x120 + 0x240;
        itemSprite->unknown_0_.paletteIndex_3c_ = (i + LOW_REGION(8, 10)) & 0xf;
        itemSprite->unknown_0_.priority_40_ = 0;
        itemSprite->x_76_ = (i << 5) + 0x20;
        itemSprite->y_78_ = 0x80;
        itemSprite++;
    }
}

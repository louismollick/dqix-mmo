#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov006_02156fdc_2196 = 0x714 };
#else
enum { Enum_ov006_02156fdc_2196 = 0x894 };
#endif

#include "Filesystem/BackgroundLoader.h"

struct Struct_ov006_02156e54_2 {
    char unknown_0_[0x70];
};

extern "C" void LoadOBJSPRSprite_02076080(Struct_ov006_02156e54_2* sprite, SafeAllocator* allocator, void* fileData, unsigned int fileSize);

struct Struct_ov006_02156e54 {
    Struct_ov006_02156e54_2 unknown_0_;
    int loadTaskId_70_;
    short unknown_74_;
    short x_76_;
    short y_78_;
    unsigned char unknown_7a_;
};

struct Struct_ov006_02154614 {
    char unknown_0_[Enum_ov006_02156fdc_2196];
    Struct_ov006_02156e54 itemSprites_894_[4];
    SafeAllocator unknown_a84_[4];
};

// USA: FinishItemSpriteLoads_ov006_02156fdc
extern "C" ARM void FinishItemSpriteLoads_ov006_02156fdc(Struct_ov006_02154614* krakPotMainScreen) {
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    Struct_ov006_02156e54* itemSprite = krakPotMainScreen->itemSprites_894_;
    for (unsigned char i = 0; i < 4; i++) {
        if (itemSprite->unknown_7a_) {
            if (loader->GetTaskStatus(itemSprite->loadTaskId_70_)) {
                void* fileData;
                unsigned int fileSize;
                loader->GetLoadedFileByID(itemSprite->loadTaskId_70_, &fileData, &fileSize);
                if (fileData != 0) {
                    krakPotMainScreen->unknown_a84_[i].Reset();
                    LoadOBJSPRSprite_02076080(&itemSprite->unknown_0_, &krakPotMainScreen->unknown_a84_[i], fileData, fileSize);
                }
                loader->RemoveTask(itemSprite->loadTaskId_70_);
                itemSprite->loadTaskId_70_ = -1;
                itemSprite->unknown_7a_ = 0;
            }
            itemSprite->x_76_ = 0x6f;
            itemSprite->y_78_ = -0x1a;
        }
        itemSprite++;
    }
}

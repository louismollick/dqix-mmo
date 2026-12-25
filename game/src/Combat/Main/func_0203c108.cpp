#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void __clear(void* arg0, int arg1);
extern "C" void func_0203c5a8(void* arg0, void* arg1, short* arg2);
extern void* gSpriteTextManager_02105244;

extern "C" void ClearSpriteText_0203c198(char* spriteText);

struct SpriteTextManager_0203c108;
extern "C" void RetainSpriteTextSlot_0203c6b8(struct SpriteTextManager_0203c108* spriteTextManager, short slotIndex);

struct Struct_0203c108_2;
extern "C" void func_0203c6fc(struct Struct_0203c108_2* arg0, short arg1);

struct Struct_0203c108_3 {
    char unknown_0_[0x14];
    short unknown_14_;
};

// USA: SetSpriteText_0203c108
extern "C" ARM void SetSpriteText_0203c108(struct Struct_0203c108_3* spriteText, char* text) {
    if (gSpriteTextManager_02105244 != NULL && text != NULL && *text != 0) {
        char formattedText[0x100];
        __clear(formattedText, 0x100);
        sprintf(formattedText, text);
        short oldSlot = spriteText->unknown_14_;
        RetainSpriteTextSlot_0203c6b8((struct SpriteTextManager_0203c108*)gSpriteTextManager_02105244, oldSlot);
        ClearSpriteText_0203c198((char*)spriteText);
        func_0203c5a8(gSpriteTextManager_02105244, formattedText, &spriteText->unknown_14_);
        func_0203c6fc((struct Struct_0203c108_2*)gSpriteTextManager_02105244, oldSlot);
    }
}

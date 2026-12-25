#include <globaldefs.h>
#include "Resource/CharacterCreationUI.h"
#include "Graphics/OBJSpriteSet.h"

struct YesNoWindow_020e28dc;
extern "C" int IsYesNoWindowOpen_020e28dc(struct YesNoWindow_020e28dc *yesNoWindow);

struct TextWindowManager_0205d81c;
struct TextWindow_0205d0e0 {
    unsigned char unknown_0_[0xac];
    short tileX_ac_;
    short tileY_ae_;
    unsigned char unknown_b0_[0xc];
    short unknown_bc_;
    short unknown_be_;
};
extern "C" struct TextWindow_0205d0e0 *GetCursorTextWindow_0205d8c4(struct TextWindowManager_0205d81c *windowManager);
extern "C" int IsTextWindowOpen_0204c7e0(unsigned char *textWindow);

struct SpriteAnimationList_0205a254;
struct SpriteAnimation_0205a254_2 {
    unsigned char unknown_0_[0x15];
    unsigned char unknown_15_;
};
extern "C" void SetSpriteAnimationPosition_020e27ec(struct SpriteAnimationList_0205a254 *spriteList, int index, short x, short y);

struct SpriteAnimationList_0205a330;

#if defined(jpn)
enum { Enum_ov002_0215afb8_9340 = 0x22ac, Enum_ov002_0215afb8_3784 = 0xe20, Enum_ov002_0215afb8_6764 = 0x19c4,
       Enum_ov002_0215afb8_7072 = 0x1a68, Enum_ov002_0215afb8_6760 = 0x19c0 };
#else
enum { Enum_ov002_0215afb8_9340 = 0x247c, Enum_ov002_0215afb8_3784 = 0xec8, Enum_ov002_0215afb8_6764 = 0x1a6c,
       Enum_ov002_0215afb8_7072 = 0x1ba0, Enum_ov002_0215afb8_6760 = 0x1a68 };
#endif

namespace {
struct Struct_ov002_0215afb8 {
    unsigned char unknown_0_[4];
    YesNoWindow_020e28dc* pYesNoWindow_4_;
    unsigned char unknown_8_[Enum_ov002_0215afb8_3784 - 8];
    Struct_ov023_021d9c7c windowManager_ec8_;
    unsigned char unknown_f84_[Enum_ov002_0215afb8_6760 - Enum_ov002_0215afb8_3784 - sizeof(Struct_ov023_021d9c7c)];
    void* pSpriteSet_1a68_;
    SpriteAnimationList_0205a254* pSpriteList_1a6c_;
    unsigned char unknown_1a70_[Enum_ov002_0215afb8_7072 - Enum_ov002_0215afb8_6764 - 4];
    int ticks_1ba0_;
    unsigned char unknown_1ba4_[Enum_ov002_0215afb8_9340 - Enum_ov002_0215afb8_7072 - 4];
    int flags_247c_;
};
}

// JPN: func_ov002_0215c318
// USA: DrawMenuCursorSprite_ov002_0215afb8
extern "C" ARM void DrawMenuCursorSprite_ov002_0215afb8(char *menuBytes) {
    Struct_ov002_0215afb8* menu = ((Struct_ov002_0215afb8*)(menuBytes));
    struct SpriteAnimation_0205a254_2 *sprite;

    if (!(menu->flags_247c_ & 4)) return;

    struct TextWindow_0205d0e0 *cursorWindow = GetCursorTextWindow_0205d8c4(((TextWindowManager_0205d81c*)(&menu->windowManager_ec8_)));
    if (cursorWindow == NULL) return;
    if (!IsTextWindowOpen_0204c7e0(((unsigned char*)(cursorWindow)))) return;
    struct YesNoWindow_020e28dc *yesNoWindow = menu->pYesNoWindow_4_;
    if (yesNoWindow == NULL) return;
    if (IsYesNoWindowOpen_020e28dc(yesNoWindow)) return;

    short x = (short) (cursorWindow->tileX_ac_ * 8);
    short y = (short) (cursorWindow->tileY_ae_ * 8);
    x += cursorWindow->unknown_bc_;
    y += cursorWindow->unknown_be_;
    struct SpriteAnimationList_0205a254 *spriteList = menu->pSpriteList_1a6c_;
    ((OBJSpriteSet::List*)(spriteList))->PlaySpriteAnimation(0);
    sprite = ((SpriteAnimation_0205a254_2*)((OBJSpriteSet::List*)(spriteList))->GetSprite(0));
    if (sprite != NULL) {
        sprite->unknown_15_ |= 8;
    }
    ((OBJSpriteSet::List*)(((SpriteAnimationList_0205a330*)(spriteList))))->UpdateAll(menu->ticks_1ba0_);
    SetSpriteAnimationPosition_020e27ec(spriteList, 0, x - 8, y - 2);
    ((OBJSpriteSet*)(menu->pSpriteSet_1a68_))->DrawAll();
}

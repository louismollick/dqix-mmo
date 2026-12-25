#include <globaldefs.h>
#include "Graphics/OBJSpriteSet.h"

struct TextWindowManager_0205d81c;
struct TextWindow_0205d0e0 {
    unsigned char unknown_0_[0xac];
    short tileX_ac_;
    short tileY_ae_;
    unsigned char unknown_b0_[0xc];
    short unknown_bc_;
    short unknown_be_;
};
extern "C" TextWindow_0205d0e0* GetCursorTextWindow_0205d8c4(TextWindowManager_0205d81c*);
extern "C" int IsTextWindowOpen_0204c7e0(unsigned char*);

struct SpriteAnimationList_0205a254;

struct SpriteAnimationList_0205a330;

struct Struct_ov013_02186cac {
    char unknown_0_[0x3c];
    void* pSpriteList_3c_;
};

// USA: DrawSkillPointAllocationCursorSprite_ov013_02186cac
extern "C" ARM void DrawSkillPointAllocationCursorSprite_ov013_02186cac(void* allocationWindows) {
#if defined(jpn)
    enum { Enum_ov013_02186cac_1724 = 0x644, Enum_ov013_02186cac_56 = 0x34, Enum_ov013_02186cac_1596 = 0x5c8 };
#else
    enum { Enum_ov013_02186cac_1724 = 0x6bc, Enum_ov013_02186cac_56 = 0x38, Enum_ov013_02186cac_1596 = 0x63c };
#endif
    unsigned char* allocationWindowsBytes = (unsigned char*)allocationWindows;
    TextWindow_0205d0e0* cursorWindow;
    short x, y;
    unsigned char state;
    Struct_ov013_02186cac* spriteSet;
    SpriteAnimationList_0205a254* spriteList;
    unsigned char* sprite;

    if (*(void**)(allocationWindowsBytes + 0x18) == 0) return;
    if (!(allocationWindowsBytes[Enum_ov013_02186cac_1724] & 1)) return;

    cursorWindow = GetCursorTextWindow_0205d8c4((TextWindowManager_0205d81c*)(allocationWindowsBytes + Enum_ov013_02186cac_56));
    if (cursorWindow == 0) return;
    if (!IsTextWindowOpen_0204c7e0((unsigned char*)cursorWindow)) return;

    x = cursorWindow->tileX_ac_ * 8;
    y = cursorWindow->tileY_ae_ * 8;
    x += cursorWindow->unknown_bc_;
    y += cursorWindow->unknown_be_;
    state = allocationWindowsBytes[Enum_ov013_02186cac_1596];

    if (state != 3 && state != 4) {
        x = x - 8;
        y = y - 2;
    } else {
        x = x - 8;
    }

    spriteSet = *(Struct_ov013_02186cac**)(allocationWindowsBytes + 0x18);
    spriteList = (SpriteAnimationList_0205a254*)spriteSet->pSpriteList_3c_;
    if (spriteList == 0) return;

    ((OBJSpriteSet::List*)(spriteList))->PlaySpriteAnimation(*(unsigned short*)(allocationWindowsBytes + 0x1c));
    sprite = ((unsigned char*)((OBJSpriteSet::List*)(spriteList))->GetSprite(*(unsigned short*)(allocationWindowsBytes + 0x1c)));
    if (sprite != 0) sprite[0x15] |= 8;

    ((OBJSpriteSet::List*)((SpriteAnimationList_0205a330*)spriteList))->UpdateAll(*(int*)(allocationWindowsBytes + 0x14));

    sprite = ((unsigned char*)((OBJSpriteSet::List*)(spriteList))->GetSprite(*(unsigned short*)(allocationWindowsBytes + 0x1c)));
    if (sprite != 0) {
        *(short*)(sprite + 4) = x;
        *(short*)(sprite + 6) = y;
    }

    ((OBJSpriteSet*)(*(void**)(allocationWindowsBytes + 0x18)))->DrawAll();
}

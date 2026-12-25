#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/OBJSpriteSet.h"

#if defined(jpn)
enum { Enum_ov003_0216dcf0_704 = 0x150 };
enum { Enum_ov003_0216dcf0_680 = 0x138 };
enum { Enum_ov003_0216dcf0_4716 = 0x10fc };
#else
enum { Enum_ov003_0216dcf0_704 = 0x2c0 };
enum { Enum_ov003_0216dcf0_680 = 0x2a8 };
enum { Enum_ov003_0216dcf0_4716 = 0x126c };
#endif

struct TextWindow_0205d0e0 {
    char unknown_0_[0xac];
    short tileX_ac_;
    short tileY_ae_;
};

struct TextWindowManager_0205d81c;
extern "C" struct TextWindow_0205d0e0* GetCursorTextWindow_0205d8c4(struct TextWindowManager_0205d81c* windowManager);
extern "C" int IsTextWindowOpen_0204c7e0(unsigned char* textWindow);

struct Struct_0205c570;
extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570* windowManager);

struct SpriteAnimationList_0205a254;
struct SpriteAnimation_0205a254_2;
extern "C" void SetSpriteAnimationPosition_020e27ec(struct SpriteAnimationList_0205a254* spriteList, int index, short x, short y);

struct SpriteAnimationList_0205a330;


// USA: DrawInnReceptionCursorSprite_ov003_0216dcf0
extern "C" ARM void DrawInnReceptionCursorSprite_ov003_0216dcf0(char* reception) {
    GameState* gameState = GameState::GetInstance();
    struct TextWindow_0205d0e0* cursorWindow = GetCursorTextWindow_0205d8c4(*(struct TextWindowManager_0205d81c**)(reception + 0x1000 + Enum_ov003_0216dcf0_704));
    if (cursorWindow != 0 && IsTextWindowOpen_0204c7e0((unsigned char*)cursorWindow) != 0) {
        short windowY = cursorWindow->tileY_ae_ << 3;
        short windowTileX = cursorWindow->tileX_ac_;
        short cursorIndex = GetCursorIndex_0205d794(*(struct Struct_0205c570**)(reception + 0x1000 + Enum_ov003_0216dcf0_704));
        short cursorY = windowY + cursorIndex * 12;
        struct SpriteAnimationList_0205a254* spriteList = *(struct SpriteAnimationList_0205a254**)(reception + 0x1000 + Enum_ov003_0216dcf0_680);
        if (spriteList == 0) return;
        ((OBJSpriteSet::List*)(spriteList))->PlaySpriteAnimation(0);
        struct SpriteAnimation_0205a254_2* sprite = ((SpriteAnimation_0205a254_2*)((OBJSpriteSet::List*)(spriteList))->GetSprite(0));
        if (sprite != 0) {
            *(unsigned char*)((char*)sprite + 0x15) |= 8;
        }
        ((OBJSpriteSet::List*)((struct SpriteAnimationList_0205a330*)spriteList))->UpdateAll(gameState->GetTickCount());
        SetSpriteAnimationPosition_020e27ec(spriteList, 0, (short)(windowTileX * 8) - 4, cursorY + 2);
        ((OBJSpriteSet*)(reception + Enum_ov003_0216dcf0_4716))->DrawAll();
        return;
    }

    struct SpriteAnimationList_0205a254* spriteList = *(struct SpriteAnimationList_0205a254**)(reception + 0x1000 + Enum_ov003_0216dcf0_680);
    if (spriteList == 0) return;
    struct SpriteAnimation_0205a254_2* sprite = ((SpriteAnimation_0205a254_2*)((OBJSpriteSet::List*)(spriteList))->GetSprite(0));
    if (sprite != 0) {
        *(unsigned char*)((char*)sprite + 0x15) &= ~8;
    }
}

#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/OBJSpriteSet.h"

#if defined(jpn)
enum { Enum_ov003_0215e2a8_962 = 0x3da };
enum { Enum_ov003_0215e2a8_152 = 0xb0 };
enum { Enum_ov003_0215e2a8_1010 = 0x40a };
enum { Enum_ov003_0215e2a8_2304 = 0x700 };
enum { Enum_ov003_0215e2a8_22 = 0xe6 };
enum { Enum_ov003_0215e2a8_916 = 0x3ac };
enum { Enum_ov003_0215e2a8_856 = 0x370 };
#else
enum { Enum_ov003_0215e2a8_962 = 0x3c2 };
enum { Enum_ov003_0215e2a8_152 = 0x98 };
enum { Enum_ov003_0215e2a8_1010 = 0x3f2 };
enum { Enum_ov003_0215e2a8_2304 = 0x900 };
enum { Enum_ov003_0215e2a8_22 = 0x16 };
enum { Enum_ov003_0215e2a8_916 = 0x394 };
enum { Enum_ov003_0215e2a8_856 = 0x358 };
#endif

struct TextWindowManager_0205d81c;
struct TextWindow_0205d0e0;
extern "C" TextWindow_0205d0e0* GetCursorTextWindow_0205d8c4(TextWindowManager_0205d81c*);
extern "C" int IsTextWindowOpen_0204c7e0(unsigned char*);
extern "C" int GetMessageWindow_020421a0(void);

struct SpriteAnimationList_0205a254;
struct SpriteAnimation_0205a254_2;

struct SpriteAnimationList_0205a330;


// USA: DrawInnMenuCursorSprite_ov003_0215e2a8
extern "C" ARM void DrawInnMenuCursorSprite_ov003_0215e2a8(char* inn) {
    if (*(unsigned char*)(inn + Enum_ov003_0215e2a8_962) == 0) return;

    TextWindow_0205d0e0* cursorWindow = GetCursorTextWindow_0205d8c4((TextWindowManager_0205d81c*)(inn + Enum_ov003_0215e2a8_152));
    if (cursorWindow == NULL) return;
    if (*(unsigned char*)((char*)cursorWindow + 0xc4) != 1) return;
    if (!IsTextWindowOpen_0204c7e0((unsigned char*)cursorWindow)) return;
    if (*(unsigned char*)((char*)cursorWindow + 0xc5) & 0x20) return;

    short tileX = *(short*)((char*)cursorWindow + 0xac);
    short tileY = *(short*)((char*)cursorWindow + 0xae);
    short cursorMarkX = *(short*)((char*)cursorWindow + 0xbc);
    short cursorMarkY = *(short*)((char*)cursorWindow + 0xbe);

    short x = (short)(cursorMarkX + (short)((tileX << 3)));
    short y = (short)(cursorMarkY + (short)((tileY << 3)));
    x = (short)(x - 8);
    y = (short)(y - 2);

    if (*(unsigned char*)(inn + Enum_ov003_0215e2a8_1010) != 0) {
        int messageWindow = GetMessageWindow_020421a0();
        int frameY = *(short*)((char*)messageWindow + Enum_ov003_0215e2a8_2304 + Enum_ov003_0215e2a8_22);
        x = (short)(x - 2);
        y = (short)(y + (short)(frameY % 8));
    }

    GameState* gameState = GameState::GetInstance();
    SpriteAnimationList_0205a254* spriteList = *(SpriteAnimationList_0205a254**)(inn + Enum_ov003_0215e2a8_916);
    if (spriteList == NULL) return;

    ((OBJSpriteSet::List*)(spriteList))->PlaySpriteAnimation(0);
    SpriteAnimation_0205a254_2* sprite = ((SpriteAnimation_0205a254_2*)((OBJSpriteSet::List*)(spriteList))->GetSprite(0));
    if (sprite != NULL) {
        *(unsigned char*)((char*)sprite + 0x15) |= 8;
    }

    int tickCount = (int)gameState->GetTickCount();
    ((OBJSpriteSet::List*)((SpriteAnimationList_0205a330*)spriteList))->UpdateAll(tickCount);

    sprite = ((SpriteAnimation_0205a254_2*)((OBJSpriteSet::List*)(spriteList))->GetSprite(0));
    if (sprite != NULL) {
        *(short*)((char*)sprite + 0x4) = x;
        *(short*)((char*)sprite + 0x6) = y;
    }

    ((OBJSpriteSet::List*)(spriteList))->SetSpriteOBJIndex(0, 0x3f);
    ((OBJSpriteSet*)(inn + Enum_ov003_0215e2a8_856))->DrawAll();
}

#include <globaldefs.h>
#include "Graphics/OBJSpriteSet.h"

#if defined(jpn)
#define REGION_VALUE(j, u) (j)
#else
#define REGION_VALUE(j, u) (u)
#endif

struct SpriteAnimationList_0205a254;
struct SpriteAnimation_0205a254_2;
extern "C" void SetSpriteAnimationPosition_020e27ec(struct SpriteAnimationList_0205a254* spriteList, int index, short x, short y);

struct SpriteAnimationList_0205a330;

// USA: DrawSaveQuillSprite_ov002_0215b0a8
// KEEP-NAME
extern "C" ARM void DrawSaveQuillSprite_ov002_0215b0a8(char* menu) {
    if ((*(int*)(menu + REGION_VALUE(0x22ac, 0x247c)) & 8) == 0) {
        return;
    }
    struct SpriteAnimationList_0205a254* spriteList = *(struct SpriteAnimationList_0205a254**)(*(char**)(menu + REGION_VALUE(0x19c0, 0x1a68)) + 0x3c);
    ((OBJSpriteSet::List*)(spriteList))->PlaySpriteAnimation(0);
    struct SpriteAnimation_0205a254_2* sprite = ((SpriteAnimation_0205a254_2*)((OBJSpriteSet::List*)(spriteList))->GetSprite(0));
    if (sprite != 0) {
        *(unsigned char*)((char*)sprite + 0x15) |= 8;
    }
    ((OBJSpriteSet::List*)((struct SpriteAnimationList_0205a330*)spriteList))->UpdateAll(*(int*)(menu + REGION_VALUE(0x1a68, 0x1ba0)));
    SetSpriteAnimationPosition_020e27ec(spriteList, 0, 0xd7, 0x96);
    ((OBJSpriteSet::List*)(spriteList))->SetSpriteOBJIndex(0, 0);
    ((OBJSpriteSet*)(*(void**)(menu + REGION_VALUE(0x19c0, 0x1a68))))->DrawAll();
}

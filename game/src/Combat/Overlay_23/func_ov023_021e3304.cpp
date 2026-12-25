#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/OBJSpriteSet.h"

struct SpriteAnimationList_0205a254;
struct SpriteAnimation_0205a254_2;

struct SpriteAnimationList_0205a330;



// USA: DrawEquipMenuCursor_ov023_021e3304
extern "C" ARM void DrawEquipMenuCursor_ov023_021e3304(void* equipMenu, int x, int y) {
    GameState* gameState = GameState::GetInstance();
    ((OBJSpriteSet::List*)(*(struct SpriteAnimationList_0205a254**)((char*)equipMenu + 0xd0)))->SetSpriteOBJIndex(0, 0);
    ((OBJSpriteSet::List*)(*(struct SpriteAnimationList_0205a254**)((char*)equipMenu + 0xd0)))->PlaySpriteAnimation(0);
    struct SpriteAnimation_0205a254_2* sprite = ((SpriteAnimation_0205a254_2*)((OBJSpriteSet::List*)(*(struct SpriteAnimationList_0205a254**)((char*)equipMenu + 0xd0)))->GetSprite(0));
    if (sprite != NULL) {
        *(unsigned char*)((char*)sprite + 0x15) |= 8;
    }
    int tickCount = (int)gameState->GetTickCount();
    ((OBJSpriteSet::List*)((struct SpriteAnimationList_0205a330*)(*(struct SpriteAnimationList_0205a254**)((char*)equipMenu + 0xd0))))->UpdateAll(tickCount);
    sprite = ((SpriteAnimation_0205a254_2*)((OBJSpriteSet::List*)(*(struct SpriteAnimationList_0205a254**)((char*)equipMenu + 0xd0)))->GetSprite(0));
    if (sprite != NULL) {
        *(short*)((char*)sprite + 0x4) = (short)x;
        *(short*)((char*)sprite + 0x6) = (short)y;
    }
    ((OBJSpriteSet*)(*(void**)((char*)equipMenu + 0xc8)))->DrawAll();
}

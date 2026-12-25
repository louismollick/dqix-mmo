#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/OBJSpriteSet.h"

struct SpriteAnimationList_0205a254;
struct SpriteAnimationList_0205a330;

struct Struct_ov023_021ecf78 {
    char unknown_0_[4];
    unsigned short drawX_4_;
    unsigned short drawY_6_;
    char unknown_8_[0x15 - 8];
    unsigned char flags_15_;
};

struct Struct_ov023_021ecf78_2 {
    char unknown_0_[0x424];
    void* pSpriteSet_424_;
    char unknown_428_[0x42c - 0x428];
    struct SpriteAnimationList_0205a254* pSpriteList_42c_;
    char unknown_430_[0x438 - 0x430];
    unsigned short flags_438_;
    char unknown_43a_[0x448 - 0x43a];
    short sweepX_448_;
};

// USA: DrawAccoladeSweep_ov023_021ecf78
extern "C" ARM void DrawAccoladeSweep_ov023_021ecf78(struct Struct_ov023_021ecf78_2* display) {
    if ((display->flags_438_ & 0x80) == 0) {
        return;
    }

    GameState* gameState = GameState::GetInstance();
    ((OBJSpriteSet::List*)(display->pSpriteList_42c_))->SetSpriteOBJIndex(0, 0x40);
    ((OBJSpriteSet::List*)(display->pSpriteList_42c_))->PlaySpriteAnimation(0);

    struct Struct_ov023_021ecf78* sprite = ((Struct_ov023_021ecf78*)((OBJSpriteSet::List*)(display->pSpriteList_42c_))->GetSprite(0));
    if (sprite != NULL) {
        sprite->flags_15_ |= 8;
    }

    unsigned int tickCount = gameState->GetTickCount();
    ((OBJSpriteSet::List*)((struct SpriteAnimationList_0205a330*)display->pSpriteList_42c_))->UpdateAll(tickCount);

    short sweepX = display->sweepX_448_;
    struct Struct_ov023_021ecf78* sweepSprite = ((Struct_ov023_021ecf78*)((OBJSpriteSet::List*)(display->pSpriteList_42c_))->GetSprite(0));
    if (sweepSprite != NULL) {
        sweepSprite->drawX_4_ = sweepX;
        sweepSprite->drawY_6_ = 0x24;
    }

    ((OBJSpriteSet*)(display->pSpriteSet_424_))->DrawAll();
}

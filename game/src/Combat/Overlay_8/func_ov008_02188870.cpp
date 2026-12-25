#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/OBJSpriteSet.h"

struct MenuCursor_0205bb84;
extern "C" int GetMenuCursorIndex_0205bb84(struct MenuCursor_0205bb84* cursor);

struct SpriteAnimationList_0205a254;
struct SpriteAnimationList_0205a330;


struct Struct_ov008_02188870 {
    char unknown_0_[4];
    unsigned short drawX_4_;
    unsigned short drawY_6_;
    char unknown_8_[0x15 - 8];
    unsigned char flags_15_;
};



struct Struct_ov008_02188870_2 {
    char unknown_0_[0x730];
    void* pSpriteSet_730_;
    char unknown_734_[0x738 - 0x734];
    void* pSpriteList_738_;
    char unknown_73c_[0xb18 - 0x73c];
    unsigned int flags_b18_;
    char unknown_b1c_[0xb29 - 0xb1c];
    unsigned char firstVisibleIndex_b29_;
};

// USA: DrawBattleRecordsMenuCursor_ov008_02188870
extern "C" ARM void DrawBattleRecordsMenuCursor_ov008_02188870(struct Struct_ov008_02188870_2* battleRecords) {
    if (battleRecords->pSpriteSet_730_ == 0) return;
    if (!(battleRecords->flags_b18_ & 8)) return;
    if (!(battleRecords->flags_b18_ & 0x80000)) return;

    GameState* gameState = GameState::GetInstance();
    int cursorIndex = GetMenuCursorIndex_0205bb84((struct MenuCursor_0205bb84*)((char*)battleRecords + 0x750));
    short cursorY = (short)(((cursorIndex - battleRecords->firstVisibleIndex_b29_) << 4) + 7);

    ((OBJSpriteSet::List*)((struct SpriteAnimationList_0205a254*)battleRecords->pSpriteList_738_))->SetSpriteOBJIndex(0, 0x3f);
    ((OBJSpriteSet::List*)((struct SpriteAnimationList_0205a254*)battleRecords->pSpriteList_738_))->PlaySpriteAnimation(0);

    struct Struct_ov008_02188870* sprite = ((Struct_ov008_02188870*)((OBJSpriteSet::List*)((struct SpriteAnimationList_0205a254*)battleRecords->pSpriteList_738_))->GetSprite(0));
    if (sprite != NULL) {
        sprite->flags_15_ |= 8;
    }

    unsigned int tickCount = gameState->GetTickCount();
    ((OBJSpriteSet::List*)((struct SpriteAnimationList_0205a330*)battleRecords->pSpriteList_738_))->UpdateAll(tickCount);

    sprite = ((Struct_ov008_02188870*)((OBJSpriteSet::List*)((struct SpriteAnimationList_0205a254*)battleRecords->pSpriteList_738_))->GetSprite(0));
    if (sprite != NULL) {
        sprite->drawX_4_ = 4;
        sprite->drawY_6_ = cursorY;
    }

    ((OBJSpriteSet*)(battleRecords->pSpriteSet_730_))->DrawAll();
}

#if defined(jpn)
enum { Enum_ov017_021aad8c_728 = 0x228 };
#else
enum { Enum_ov017_021aad8c_728 = 0x2d8 };
#endif

#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/OBJSpriteSet.h"

struct MenuLayout_0207fcb8;
extern "C" void ClearMenuLayoutBGScreenData_0207fcb8(struct MenuLayout_0207fcb8* menuLayout);
struct MenuLayout_0207fd00;
extern "C" void DrawMenuLayoutWindows_0207fd00(struct MenuLayout_0207fd00* menuLayout);
extern "C" void FillBGUnderMenuLayoutWindows_0207fe80(void* menuLayout, int fillBGIndex, int windowBGIndex, int screenEntry);
struct MenuLayout_0207fd44_2;
extern "C" void FlushMenuLayoutBGScreenData_0207fd44(struct MenuLayout_0207fd44_2* menuLayout);
struct MenuLayout_0207fdcc_2;
extern "C" void* FindMenuLayoutWindow_02081da8(struct MenuLayout_0207fdcc_2* menuLayout, int windowId);
extern "C" void GetMenuLayoutTextPosition_020809c4(void* menuLayout, int windowId, int textId, short* outX, short* outY);
extern "C" int GetMessageWindow_020421a0(void);
struct SpriteAnimationList_0205a330;
struct SpriteAnimationList_0205a254;

struct Struct_ov017_021aad8c_3 {
    char unknown_0_[4];
    short x_4_;
    short y_6_;
    char unknown_8_[0x15 - 8];
    unsigned char flags_15_;
};

struct Struct_ov017_021aad8c {
    char unknown_0_[Enum_ov017_021aad8c_728];
    void* pSpriteSet_2d8_;
    char unknown_2dc_[4];
    void* pSpriteList_2e0_;
    unsigned short cursorSpriteId_2e4_;
};

struct Struct_ov017_021aad8c_2 {
    char unknown_0_[0x14];
    int step_14_;
    void* pMenuLayout_18_;
    char unknown_1c_[0x28];
    short* pCursorTextId_44_;
    short windowId_48_;
};

// USA: DrawDeadPartyMenuTask2D_ov017_021aad8c
extern "C" ARM void DrawDeadPartyMenuTask2D_ov017_021aad8c(struct Struct_ov017_021aad8c_2* task) {
    if (task->step_14_ != 5) return;

    if (task->pMenuLayout_18_ != NULL) {
        void* menuLayout = task->pMenuLayout_18_;
        ClearMenuLayoutBGScreenData_0207fcb8((struct MenuLayout_0207fcb8*)menuLayout);
        DrawMenuLayoutWindows_0207fd00((struct MenuLayout_0207fd00*)menuLayout);
        FillBGUnderMenuLayoutWindows_0207fe80(menuLayout, 2, 1, 1);
        FlushMenuLayoutBGScreenData_0207fd44((struct MenuLayout_0207fd44_2*)menuLayout);
    }

    if (task->pCursorTextId_44_ == NULL) return;
    if (task->windowId_48_ < 0) return;
    if (FindMenuLayoutWindow_02081da8((struct MenuLayout_0207fdcc_2*)task->pMenuLayout_18_, task->windowId_48_) == NULL) return;

    short cursorX, cursorY;
    GetMenuLayoutTextPosition_020809c4(task->pMenuLayout_18_, task->windowId_48_, *task->pCursorTextId_44_, &cursorX, &cursorY);
    cursorX -= 0x10;
    cursorY -= 3;

    struct Struct_ov017_021aad8c* messageWindow = (struct Struct_ov017_021aad8c*)GetMessageWindow_020421a0();
    void* spriteList = messageWindow->pSpriteList_2e0_;
    unsigned int cursorSpriteId = messageWindow->cursorSpriteId_2e4_;
    void* spriteSet = messageWindow->pSpriteSet_2d8_;
    if (spriteSet != NULL && spriteList != NULL) {
        GameState* gameState = GameState::GetInstance();
        unsigned int tickCount = gameState->GetTickCount();
        ((OBJSpriteSet::List*)((struct SpriteAnimationList_0205a330*)spriteList))->UpdateAll(tickCount);
        ((OBJSpriteSet::List*)((struct SpriteAnimationList_0205a254*)spriteList))->PlaySpriteAnimation(cursorSpriteId);

        struct Struct_ov017_021aad8c_3* cursorSprite = (struct Struct_ov017_021aad8c_3*)((void*)((OBJSpriteSet::List*)((struct SpriteAnimationList_0205a254*)spriteList))->GetSprite(cursorSpriteId));
        if (cursorSprite != NULL) cursorSprite->flags_15_ |= 8;

        short spriteX;
        short spriteY = cursorY;
        spriteX = cursorX;
        struct Struct_ov017_021aad8c_3* positionedSprite = (struct Struct_ov017_021aad8c_3*)((void*)((OBJSpriteSet::List*)((struct SpriteAnimationList_0205a254*)spriteList))->GetSprite(cursorSpriteId));
        if (positionedSprite != NULL) {
            positionedSprite->x_4_ = spriteX;
            positionedSprite->y_6_ = spriteY;
        }

        ((OBJSpriteSet*)(spriteSet))->DrawAll();
    }
}

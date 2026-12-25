#include <globaldefs.h>
#include "Graphics/OBJSpriteSet.h"

struct SpriteAnimationList_0205a254;
struct SpriteAnimationList_0205a330;
struct YesNoWindow_020e2604;

extern "C" void UpdateYesNoWindowSelection_020e269c(void* yesNoWindow);
extern "C" void UpdateYesNoWindowCursorPosition_020e2604(struct YesNoWindow_020e2604* yesNoWindow);

struct SpriteAnimation_020e263c {
    char unknown_0_[0x15];
    unsigned char flags_15_;
};

struct YesNoWindow_020e263c_2 {
    char unknown_0_[0x1c];
    unsigned short cursorAnimationIndex_1c_;
    unsigned char cursorAnimationFlags_1e_;
    char unknown_1f_;
    struct SpriteAnimationList_0205a254* pSpriteList_20_;
};

// USA: UpdateYesNoWindow_020e263c
extern "C" ARM void UpdateYesNoWindow_020e263c(struct YesNoWindow_020e263c_2* yesNoWindow, int ticks) {
    if (yesNoWindow->pSpriteList_20_ == NULL) {
        return;
    }
    UpdateYesNoWindowSelection_020e269c(yesNoWindow);
    ((OBJSpriteSet::List*)(yesNoWindow->pSpriteList_20_))->PlaySpriteAnimation(yesNoWindow->cursorAnimationIndex_1c_);
    unsigned char animationFlags = yesNoWindow->cursorAnimationFlags_1e_;
    struct SpriteAnimation_020e263c* animation = ((SpriteAnimation_020e263c*)((OBJSpriteSet::List*)(yesNoWindow->pSpriteList_20_))->GetSprite(yesNoWindow->cursorAnimationIndex_1c_));
    if (animation != NULL) {
        animation->flags_15_ |= animationFlags;
    }
    ((OBJSpriteSet::List*)((struct SpriteAnimationList_0205a330*)yesNoWindow->pSpriteList_20_))->UpdateAll(ticks);
    UpdateYesNoWindowCursorPosition_020e2604((struct YesNoWindow_020e2604*)yesNoWindow);
}

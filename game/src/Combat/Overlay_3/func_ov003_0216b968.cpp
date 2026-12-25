#include <globaldefs.h>
#if defined(jpn)
#define REGION_LAYOUT(j,u) j
#else
#define REGION_LAYOUT(j,u) u
#endif

#include "GameState/GameState.h"
#include "NitroSDK/ColorEffects.h"
#include "Input/Input.h"
#include "Graphics/OBJSpriteSet.h"

struct SpriteAnimationList_0205a330;
struct Struct_0205c570;
struct TextWindowManager_0205da38;
struct SoundEffectManager_02108760;
struct TextWindowManager_0205d6a0;

struct Struct_ov003_0216b968 {
    char unknown_0_[REGION_LAYOUT(0x230, 0x2e0)];
    struct SpriteAnimationList_0205a330* pSpriteList_2e0_;
    char unknown_2e4_[REGION_LAYOUT(0x63c, 0x6bc)];
    int messageState_9a0_;
    char unknown_9a4_[REGION_LAYOUT(0xf6a, 0x100a)];
    unsigned char nextPageMarkerCounter_19ae_;
};

struct Struct_ov003_0216b968_2 {
    char unknown_0_[0x4];
    short state_4_;
    short step_6_;
    char unknown_8_[0x8];
    int cursorChange_10_;
    char unknown_14_[REGION_LAYOUT(0x113c, 0x12ac)];
    void* pWindowManager_12c0_;
    char unknown_12c4_[0x126];
    unsigned char isFontLoadEnabled_13ea_;
    char unknown_13eb_;
    unsigned char flags_13ec_;
    char unknown_13ed_;
    unsigned char canvassedCount_13ee_;
};

extern "C" Struct_ov003_0216b968* GetMessageWindow_020421a0(void);
extern "C" void SetCursorIndex_0205d7a0(void* windowManager, int index);
extern "C" void OpenInnReceptionMenuWindow_ov003_0216da90(Struct_ov003_0216b968_2* reception);
extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570* windowManager);
extern "C" void func_ov003_0216dc58(Struct_ov003_0216b968_2* arg0);
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);
extern "C" int HitTestCursorWindowTouch_0205d97c(void* windowManager);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" void CloseTextWindows_0205d6a0(struct TextWindowManager_0205d6a0* windowManager, int isAll);

extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;

// USA: UpdateInnReceptionMenu_ov003_0216b968
extern "C" ARM void UpdateInnReceptionMenu_ov003_0216b968(Struct_ov003_0216b968_2* reception) {
    Struct_ov003_0216b968* messageWindow = GetMessageWindow_020421a0();

    if (reception->step_6_ == 0) {
        if (messageWindow->messageState_9a0_ == 3) {
            reception->isFontLoadEnabled_13ea_ = 1;
            reception->step_6_ = 1;
        }
    } else if (reception->step_6_ == 1) {
        if (reception->flags_13ec_ & 1) {
            return;
        }
        SetCursorIndex_0205d7a0(reception->pWindowManager_12c0_, 0);
        OpenInnReceptionMenuWindow_ov003_0216da90(reception);
        ColorEffect_ConfigureAlphaBlend(0x04000050, 4, 1, 10, 6);
        reception->step_6_ = 2;
    } else if (reception->step_6_ == 2) {
        GameState* gameState = GameState::GetInstance();
        struct SpriteAnimationList_0205a330* spriteList = messageWindow->pSpriteList_2e0_;
        ((OBJSpriteSet::List*)(spriteList))->UpdateAll(gameState->GetTickCount());
        messageWindow->nextPageMarkerCounter_19ae_ = 0;
        reception->canvassedCount_13ee_ = 0;
        GetCursorIndex_0205d794((struct Struct_0205c570*)reception->pWindowManager_12c0_);
        if (reception->cursorChange_10_ != 0) {
            func_ov003_0216dc58(reception);
        }

        int choice = -1;
        if (IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)reception->pWindowManager_12c0_, 0x14) != 0) {
            choice = GetCursorIndex_0205d794((struct Struct_0205c570*)reception->pWindowManager_12c0_);
        } else if (g_keyManager.TestKeysPressed(0x401) != 0) {
            choice = GetCursorIndex_0205d794((struct Struct_0205c570*)reception->pWindowManager_12c0_);
        } else if (g_keyManager.TestKeysPressed(2) != 0 || HitTestCursorWindowTouch_0205d97c(reception->pWindowManager_12c0_) == 2) {
            choice = -2;
        }

#if defined(jpn)
        switch (choice) {
        case 0:
            reception->state_4_ = 3;
            reception->step_6_ = 0;
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0*)reception->pWindowManager_12c0_, 0);
            break;
        case 1:
            reception->state_4_ = 5;
            reception->step_6_ = 0;
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0*)reception->pWindowManager_12c0_, 0);
            break;
        case 2:
            reception->state_4_ = 4;
            reception->step_6_ = 0;
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0*)reception->pWindowManager_12c0_, 0);
            break;
        case 3:
            reception->state_4_ = 6;
            reception->step_6_ = 0;
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0*)reception->pWindowManager_12c0_, 0);
            break;
        case -2:
            reception->state_4_ = 6;
            reception->step_6_ = 0;
            CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0*)reception->pWindowManager_12c0_, 0);
            break;
        default:
            break;
        }
#else
        int nextState;
        int isSoundPlayed = 1;
        switch (choice) {
        case 0:
            nextState = 3;
            break;
        case 1:
            nextState = 5;
            break;
        case 2:
            nextState = 4;
            break;
        case 3:
            nextState = 6;
            break;
        case -2:
            nextState = 6;
            isSoundPlayed = 0;
            break;
        default:
            return;
        }

        reception->state_4_ = nextState;
        reception->step_6_ = 0;
        if (isSoundPlayed) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        }
        CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0*)reception->pWindowManager_12c0_, 0);
#endif
    }
}

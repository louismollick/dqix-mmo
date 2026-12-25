#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Input/Input.h"
#include "Resource/GameResources.h"
#include "Graphics/OBJSpriteSet.h"

struct Struct_ov003_0217d6ac;
extern "C" struct Struct_ov003_0217d6ac *GetZone3D_02012fe4(void);
extern "C" void SetCursorIndex_0205d7a0(void *windowManager, int index);
extern "C" void ColorEffect_ConfigureAlphaBlend(unsigned int *out, unsigned char a, unsigned char b, unsigned char c, int d);
extern "C" char *GetMessageWindow_020421a0(void);
struct SpriteAnimationList_0205a330;
struct Struct_0205c570;
extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570 *windowManager);
struct TextWindowManager_0205da38;
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);
extern "C" int HitTestCursorWindowTouch_0205d97c(void *windowManager);
struct TextWindowManager_0205d6a0;
extern "C" void CloseTextWindows_0205d6a0(struct TextWindowManager_0205d6a0 *windowManager, int isAll);
extern "C" void ResetMessageWindow_02043204(char *window);
struct SoundEffectManager_02108760;
extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760 *manager, int soundEffectIndex, int handle);
extern "C" void ResetEventTask_ov017_021baedc(void *node, int isRestart);
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
extern "C" void AppendToQueue_020469b4(struct Queue_0201bdac_2 *queue, struct QueueNode_0201bdac *node);
extern "C" void ResetZoneLoadTask_ov017_0219e310(unsigned char *task, int isFullReset);
extern "C" void *GetZoneEntry_0200fd0c(GameState *gameState);
extern "C" void InitZoneEntry_02070378(char *zoneEntry);

struct Struct_ov003_0217d6ac_2;
extern "C" void func_ov003_0217dd60(Struct_ov003_0217d6ac_2 *arg0);
extern "C" int func_ov003_0217e1e4(Struct_ov003_0217d6ac_2 *arg0);
extern "C" void func_ov003_0217dfb4(Struct_ov003_0217d6ac_2 *arg0);

#if defined(jpn)
#define RG(usa, jpn) (jpn)
#else
#define RG(usa, jpn) (usa)
#endif

struct Struct_ov003_0217d53c_4 {
    unsigned char unknown_0_[RG(0xb3c, 0x1b3c)];
    int questersRestLevel_b3c_;
};

struct Struct_ov003_0217d6ac {
    unsigned char unknown_0_[RG(0x1840, 0x860)];
    struct Struct_ov003_0217d53c_4 unknown_1840_;
};

static inline struct Struct_ov003_0217d53c_4 *inline_ov003_0216e714_2(struct Struct_ov003_0217d6ac *arg0) { return &arg0->unknown_1840_; }
static inline int inline_ov003_0217d6ac(struct Struct_ov003_0217d53c_4 *arg0) { return arg0->questersRestLevel_b3c_; }

struct Struct_ov003_0217d6ac_3 {
    unsigned char unknown_0_[0x8];
    unsigned short eventId_8_;
    unsigned char unknown_a_[RG(0x10b, 0x107) - 0xa];
    unsigned char isFadeInSkipped_10b_;
};

struct Struct_ov003_0217d6ac_4 {
    unsigned short zoneId_0_;
    unsigned char unknown_2_[0x7 - 0x2];
    unsigned char hasPosition_7_;
    unsigned char unknown_8_[0xc - 0x8];
    unsigned char hasEntrySound_c_;
    unsigned char unknown_d_[0x14 - 0xd];
    int positionY_14_;
    int positionZ_18_;
};

struct Struct_ov003_0217d6ac_2 {
    unsigned char unknown_0_[0x4];
    unsigned char state_4_;
    signed char step_5_;
    unsigned char unknown_6_[RG(0x14, 0x10) - 0x6];
    int cursorChange_14_;
    unsigned char roomNumbers_18_[0x32 - 0x18];
    unsigned char pageCount_32_;
    unsigned char unknown_33_[0x90 - 0x33];
    void *pWindowManager_90_;
};

// USA: UpdateRoomSelectChoice_ov003_0217d6ac
extern "C" ARM void UpdateRoomSelectChoice_ov003_0217d6ac(Struct_ov003_0217d6ac_2 *roomSelectMenu) {
    GameState *gameState;
    char *gameResources;
    char *messageWindow;
    int isTouchPressed;
    int choice;
    struct Queue_0201bdac_2 *taskQueue;
#if defined(jpn)
    struct Struct_ov003_0217d53c_4 *questersRest;
#else
    struct Struct_ov003_0217d6ac *zone;
#endif
    gameResources     = (char *) GetGameResources();
    taskQueue    = *(struct Queue_0201bdac_2 **) (gameResources + RG(0x36fc, 0x34ec));
#if defined(jpn)
    questersRest = inline_ov003_0216e714_2(GetZone3D_02012fe4());
#else
    zone = GetZone3D_02012fe4();
#endif
    if (roomSelectMenu->step_5_ == 0) {
        SetCursorIndex_0205d7a0(roomSelectMenu->pWindowManager_90_, 0);
        func_ov003_0217dd60(roomSelectMenu);
        ColorEffect_ConfigureAlphaBlend((unsigned int *) 0x04000050, 4, 1, 10, 6);
        roomSelectMenu->step_5_ = 1;
        return;
    }
    if (roomSelectMenu->step_5_ != 1) return;

    gameState                                = GameState::GetInstance();
    messageWindow                            = GetMessageWindow_020421a0();
    struct SpriteAnimationList_0205a330 *spriteList = *(struct SpriteAnimationList_0205a330 **) (messageWindow + RG(0x2e0, 0x230));
    ((OBJSpriteSet::List*)(spriteList))->UpdateAll(gameState->GetTickCount());
    messageWindow[RG(0x19ae, 0x17de)] = 0;
    GetCursorIndex_0205d794((struct Struct_0205c570 *) roomSelectMenu->pWindowManager_90_);
    isTouchPressed = 0;
    if (roomSelectMenu->pageCount_32_ > 1) {
        isTouchPressed = func_ov003_0217e1e4(roomSelectMenu);
    }
    choice = -1;
    if (IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)roomSelectMenu->pWindowManager_90_, 0x14) == 1) {
        choice = GetCursorIndex_0205d794((struct Struct_0205c570 *) roomSelectMenu->pWindowManager_90_);
    } else if (g_keyManager.TestKeysPressed(0x601) != 0) {
        choice = GetCursorIndex_0205d794((struct Struct_0205c570 *) roomSelectMenu->pWindowManager_90_);
    } else if (g_keyManager.TestKeysPressed(2) != 0) {
        choice = -2;
    } else if (HitTestCursorWindowTouch_0205d97c(roomSelectMenu->pWindowManager_90_) == 2) {
        choice = -2;
    }
    if (roomSelectMenu->cursorChange_14_ != 0 || isTouchPressed != 0) {
        func_ov003_0217dfb4(roomSelectMenu);
    }
    if (choice == -2) {
        roomSelectMenu->state_4_ = 4;
        roomSelectMenu->step_5_  = 0;
        CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0 *) roomSelectMenu->pWindowManager_90_, 0);
        ResetMessageWindow_02043204(messageWindow);
        return;
    }
    if (choice == -1) return;

    roomSelectMenu->state_4_ = 4;
    roomSelectMenu->step_5_  = 0;
    PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
    CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0 *) roomSelectMenu->pWindowManager_90_, 0);
    ResetMessageWindow_02043204(messageWindow);
    Struct_ov003_0217d6ac_3 *eventTask = *(Struct_ov003_0217d6ac_3 **) (gameResources + RG(0x3734, 0x3524));
    ResetEventTask_ov017_021baedc(eventTask, 1);
    eventTask->isFadeInSkipped_10b_ = 1;
#if defined(jpn)
    switch (inline_ov003_0217d6ac(questersRest)) {
#else
    switch (inline_ov003_0217d6ac(inline_ov003_0216e714_2(zone))) {
#endif
        case 0:
        case 1:
        case 2: eventTask->eventId_8_ = 0xd067; break;
        case 3:
        case 4: eventTask->eventId_8_ = 0xd068; break;
        case 5: eventTask->eventId_8_ = 0xd069; break;
        case 6: eventTask->eventId_8_ = 0xd06a; break;
    }
    AppendToQueue_020469b4(taskQueue, (struct QueueNode_0201bdac *) eventTask);
    if (choice != 0) {
        unsigned char *zoneLoadTask = *(unsigned char **) (gameResources + RG(0x370c, 0x34fc));
        ResetZoneLoadTask_ov017_0219e310(zoneLoadTask, 0);
        Struct_ov003_0217d6ac_4 *zoneEntry = (Struct_ov003_0217d6ac_4 *) GetZoneEntry_0200fd0c(gameState);
        InitZoneEntry_02070378((char *) zoneEntry);
        zoneEntry->zoneId_0_         = roomSelectMenu->roomNumbers_18_[choice] + 0xc544;
        zoneEntry->hasPosition_7_  = 1;
        zoneEntry->positionY_14_ = 0x2b8;
        zoneEntry->positionZ_18_ = -0x7b33;
        zoneEntry->hasEntrySound_c_  = 1;
        AppendToQueue_020469b4(taskQueue, (struct QueueNode_0201bdac *) zoneLoadTask);
    } else {
        unsigned char *zoneLoadTask = *(unsigned char **) (gameResources + RG(0x370c, 0x34fc));
        ResetZoneLoadTask_ov017_0219e310(zoneLoadTask, 0);
        Struct_ov003_0217d6ac_4 *zoneEntry = (Struct_ov003_0217d6ac_4 *) GetZoneEntry_0200fd0c(gameState);
        InitZoneEntry_02070378((char *) zoneEntry);
        zoneEntry->zoneId_0_         = 0xc3bc;
        zoneEntry->hasPosition_7_  = 1;
        zoneEntry->positionY_14_ = 0x266;
        zoneEntry->positionZ_18_ = -0x7b33;
        zoneEntry->hasEntrySound_c_  = 1;
        AppendToQueue_020469b4(taskQueue, (struct QueueNode_0201bdac *) zoneLoadTask);
    }
}

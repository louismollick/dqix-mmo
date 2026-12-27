#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"

#define RG(u, j) (u)

extern "C" void func_ov003_021612c0(void* arg0);
extern "C" int UpdatePattyMenuYesNoChoice_ov003_02161344(void* pattyMenu);
extern "C" bool gLeaveVisit;
struct MenuLayout_0207fe44;
extern "C" void CloseMenuLayoutWindows_0207fe44(struct MenuLayout_0207fe44* menuLayout);

struct Struct_ov003_0216552c {
    char unknown_0_[RG(0x36, 0x2a)];
    short cursorTextId_36_;
};

struct Struct_ov003_0216552c_2 {
    char unknown_0_[RG(0x324, 0x20c)];
    Struct_ov003_0216552c* pMenuLayout_324_;
    char unknown_328_[RG(0x13c, 0x7c)];
    unsigned int flags_464_;
    char unknown_468_[0xc];
    short currentTextId_474_;
    char unknown_476_[0xe];
    short messageIds_484_[2];
    short activeWindowId_488_;
    short menuCursorTextId_48a_;
    char unknown_48c_[0x17];
    unsigned char state_4a3_;
    unsigned char step_4a4_;
};

// USA: UpdateStopInvitingFriends_ov003_0216552c
extern "C" ARM void UpdateStopInvitingFriends_ov003_0216552c(Struct_ov003_0216552c_2* pattyMenu) {
    Struct_ov003_0216552c* menuLayout = pattyMenu->pMenuLayout_324_;
    short* messageIds = pattyMenu->messageIds_484_;

    if (pattyMenu->step_4a4_ == 0) {
        messageIds[0] = 0x20;
        pattyMenu->step_4a4_++;
    } else if (pattyMenu->step_4a4_ == 1) {
        func_ov003_021612c0(pattyMenu);
        pattyMenu->step_4a4_++;
    } else if (pattyMenu->step_4a4_ == 2) {
        if (BackgroundLoader::GetInstance()->GetNumQueuedTasks() > 0) {
            return;
        }
        int answer = UpdatePattyMenuYesNoChoice_ov003_02161344(pattyMenu);
        if (answer != -1) {
            if (answer != 1) {
                return;
            }
            CloseMenuLayoutWindows_0207fe44((struct MenuLayout_0207fe44*)menuLayout);
            gLeaveVisit = true;
            pattyMenu->state_4a3_ = 0x10;
            pattyMenu->step_4a4_ = 0;
        } else {
            pattyMenu->activeWindowId_488_ = 0x1a;
            pattyMenu->currentTextId_474_ = pattyMenu->menuCursorTextId_48a_ = 0xa9;
            menuLayout->cursorTextId_36_ = pattyMenu->menuCursorTextId_48a_;
            messageIds[0] = 0x22;
            messageIds[1] = 1;
            pattyMenu->state_4a3_ = 10;
            pattyMenu->step_4a4_ = 1;
            pattyMenu->flags_464_ |= 0x2000;
        }
    }
}

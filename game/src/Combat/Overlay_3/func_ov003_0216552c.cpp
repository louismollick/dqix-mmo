#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define RG(u, j) (j)
#else
#define RG(u, j) (u)
#endif

extern "C" unsigned char* GetNoticeQueue_020936f8(void);
extern "C" void func_ov003_021612c0(void* arg0);
extern "C" int UpdatePattyMenuYesNoChoice_ov003_02161344(void* pattyMenu);
extern "C" int CountCharactersOutsideParty_ov003_02160b84(void* arg0);
extern "C" int GetFollowCamera_020100f8(char* gameState);
struct Vector3i;
extern "C" void GetCameraOrbit_0202e7d4(unsigned char* camera, int* yaw, int* height, int* distance);
extern "C" void EndLocalWirelessSession_ov017_021c37a4(void);
struct Camera_0202e6a8;
extern "C" void func_0202e784(struct Camera_0202e6a8* arg0, int arg1);
struct Struct_0202e6c0;
extern "C" void SetCameraHeight_0202e6c0(struct Struct_0202e6c0* camera, int height);
struct Camera_0202e71c;
extern "C" void SetCameraDistance_0202e71c(struct Camera_0202e71c* camera, int distance);
struct MenuLayout_0207fe44;
extern "C" void CloseMenuLayoutWindows_0207fe44(struct MenuLayout_0207fe44* menuLayout);
extern "C" void StopNoticeQueue_020939fc(unsigned char* noticeQueue);

struct Struct_ov003_0216552c_3 {
    char unknown_0_[0x4];
    int eye_4_[3];
    int target_10_[3];
    char unknown_1c_[0x204];
    int orbitAngle_220_;
};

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
    unsigned char* noticeQueue = GetNoticeQueue_020936f8();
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
            if (CountCharactersOutsideParty_ov003_02160b84(pattyMenu) != 0) {
                pattyMenu->activeWindowId_488_ = 0x1a;
                pattyMenu->currentTextId_474_ = pattyMenu->menuCursorTextId_48a_ = 0xa9;
                menuLayout->cursorTextId_36_ = pattyMenu->menuCursorTextId_48a_;
                messageIds[0] = 0x2e;
                messageIds[1] = 1;
                pattyMenu->state_4a3_ = 10;
                pattyMenu->step_4a4_ = 1;
                pattyMenu->flags_464_ |= 0x2000;
            } else {
                int distance;
                int height;
                int yaw;
                int savedEye[3];
                int savedTarget[3];
                Struct_ov003_0216552c_3* camera = (Struct_ov003_0216552c_3*)GetFollowCamera_020100f8((char*)GameState::GetInstance());
                if (camera != NULL) {
                    *(Vector3i*)savedEye = *(Vector3i const*)camera->eye_4_;
                    *(Vector3i*)savedTarget = *(Vector3i const*)camera->target_10_;
                    GetCameraOrbit_0202e7d4((unsigned char*)camera, &yaw, &height, &distance);
                }
                EndLocalWirelessSession_ov017_021c37a4();
                if (camera != NULL) {
                    *(Vector3i*)camera->eye_4_ = *(Vector3i const*)savedEye;
                    *(Vector3i*)camera->target_10_ = *(Vector3i const*)savedTarget;
                    func_0202e784((struct Camera_0202e6a8*)camera, yaw);
                    SetCameraHeight_0202e6c0((struct Struct_0202e6c0*)camera, height);
                    SetCameraDistance_0202e71c((struct Camera_0202e71c*)camera, distance);
                    camera->orbitAngle_220_ = yaw;
                }
                CloseMenuLayoutWindows_0207fe44((struct MenuLayout_0207fe44*)menuLayout);
                messageIds[0] = 0x21;
                messageIds[1] = 1;
                pattyMenu->state_4a3_ = 10;
                pattyMenu->step_4a4_ = 0;
                StopNoticeQueue_020939fc(noticeQueue);
            }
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

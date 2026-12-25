#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "Resource/GameStrings.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
extern "C" void StartMessage_0204500c(void*, const char*, int);
extern char data_020f29cc;
#endif

extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4(void);
extern "C" void* GetMessageWindow_020421a0(void);
extern "C" void* func_0202ae18(void);
extern "C" char* GetFollowCamera_020100f8(char*);
extern "C" unsigned short* GetZone3D_02012fe4(void);
extern "C" void func_020d9a58(void* arg0);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" void SendGrottoInfo_ov017_021cf730(int recipientIndex, int areChestsMarkedOpened);
extern "C" void DisableCameraTurning_020a27b8(unsigned char* camera);
extern "C" void StopGesture_020531f0(void* gameObject);
struct Struct_02018300_3;
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3*, int);
extern "C" void func_020e11a4(void);
extern "C" void ClearMessageParams_02046380(void* window);
#if !defined(jpn)
extern "C" void StartMessage_0204500c(void* window, void* text, int arg2, int arg3);
#endif
extern "C" int GetMessageChoice_020457e0(void* window);
extern "C" void StartEvac_ov017_021ab860(short userObjectIndex, int isWholeParty);
extern "C" void DisableInputForDuration_020e1154(void* durationMs);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" void EndEvacOfferTask_020d9ab0(void* task);
extern "C" int func_0201b5d8(int arg0);

struct Struct_020d9870 {
    unsigned char unknown_0_;
    unsigned char unknown_1_;
    unsigned char unknown_2_[0x8 - 0x2];
    unsigned char step_8_;
};

// USA: UpdateEvacOfferTask_020d9870
extern "C" ARM void UpdateEvacOfferTask_020d9870(struct Struct_020d9870* task) {
#if defined(jpn)
    enum { Enum_020d9870_6578 = 0x17e2, Enum_020d9870_2456 = 0x868 };
#else
    enum { Enum_020d9870_6578 = 0x19b2, Enum_020d9870_2456 = 0x998 };
#endif
    GameState* gameState = GameState::GetInstance();
    GetGameResources();
    void* currentLeader = gameState->GetUnknownGameObject();
    void* messageWindow = GetMessageWindow_020421a0();
    FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
    void* wireless = func_0202ae18();
    char* camera = GetFollowCamera_020100f8((char*)gameState);
    unsigned short* zone = GetZone3D_02012fe4();

    if (IsLocalWirelessHostDisconnected_ov017_021959b4() != 0) {
        func_020d9a58(task);
        return;
    }

    if (task->step_8_ == 0) {
        if (IsLocalWirelessOn_0202b7d8((int*)wireless) != 0 && IsNotLocalWirelessGuest_0202c508(wireless) != 0) {
            SendGrottoInfo_ov017_021cf730(-1, 0);
        }
        DisableCameraTurning_020a27b8((unsigned char*)camera);
        task->step_8_ = 1;
    } else if (task->step_8_ == 1) {
        RequestSingleFontLoad_02094b30(fontLoader, 0x20e, 0);
        task->step_8_ = 2;
    } else if (task->step_8_ == 2) {
        if (UpdateFontLoad_02094b4c(fontLoader) != 0) {
            task->step_8_ = 3;
        }
    } else if (task->step_8_ == 3) {
        if (currentLeader != NULL) {
            StopGesture_020531f0(currentLeader);
            DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
        }
        func_020e11a4();
        ClearMessageParams_02046380(messageWindow);
#if defined(jpn)
        StartMessage_0204500c(messageWindow, &data_020f29cc, 0);
#else
        StartMessage_0204500c(messageWindow, (void*)((int)GetGameString((eGameString)(0x3e))), 0, 0xe3);
#endif
        *(unsigned char*)((char*)messageWindow + Enum_020d9870_6578) = 0;
        *(int*)((char*)messageWindow + Enum_020d9870_2456) = 1;
        task->step_8_ = 4;
    } else if (task->step_8_ == 4) {
        if (*(int*)((char*)messageWindow + Enum_020d9870_2456) == 0) {
            if (GetMessageChoice_020457e0(messageWindow) == 0) {
                StartEvac_ov017_021ab860(*(short*)((char*)currentLeader + 4), 1);
                DisableInputForDuration_020e1154((void*)0xbb8);
            }
            ResetMessageWindow_02043204((char*)messageWindow);
            task->step_8_ = 5;
        }
    } else if (task->step_8_ == 5) {
        EnablePlayerControl_020397c0(currentLeader);
        EndEvacOfferTask_020d9ab0(task);
    }

    if (func_0201b5d8(*zone) != 0) {
        return;
    }
    EndEvacOfferTask_020d9ab0(task);
}

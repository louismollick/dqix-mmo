#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameStrings.h"

#if defined(jpn)
enum { Enum_ov017_021a9454_92 = 0x28, Enum_ov017_021a9454_2456 = 0x868, Enum_ov017_021a9454_2464 = 0x870, Enum_ov017_021a9454_2482 = 0x7e2 };
#else
enum { Enum_ov017_021a9454_92 = 0x5c, Enum_ov017_021a9454_2456 = 0x998, Enum_ov017_021a9454_2464 = 0x9a0, Enum_ov017_021a9454_2482 = 0x9b2 };
#endif

struct Struct_0200ffc0;
struct Struct_0214e34c;
struct TimedMessageQueue_020d7aa0_2;

struct Struct_ov017_021a9454 {
    char unknown_0_[Enum_ov017_021a9454_92];
    char* pTextBuffer_5c_;
    char unknown_60_[Enum_ov017_021a9454_2456 - Enum_ov017_021a9454_92 - sizeof(char*)];
    int isOpen_998_;
    int unknown_99c_;
    int messageState_9a0_;
    char unknown_9a4_[0x1000 + Enum_ov017_021a9454_2482 - Enum_ov017_021a9454_2464 - sizeof(int)];
    unsigned char hasTextSound_19b2_;
};

struct Struct_ov017_021a9454_2 {
    unsigned char unknown_0_;
    unsigned char isFinished_1_;
    char unknown_2_[6];
    int step_8_;
    int destinationZoneId_c_;
    int isInsideBoatPrompt_10_;
};

struct Struct_ov017_021a9454_3 {
    short zoneId_0_;
    unsigned char isZoneChangeRequested_2_;
    unsigned char unknown_3_;
    unsigned char unknown_4_;
    unsigned char unknown_5_;
    unsigned char unknown_6_;
    unsigned char hasPosition_7_;
    unsigned char unknown_8_;
    unsigned char unknown_9_;
    unsigned char unknown_a_;
    signed char unknown_b_;
    unsigned char hasEntrySound_c_;
    char unknown_d_[3];
    Vector3i position_10_;
    short rotationY_1c_;
    short lastScriptedBattleId_1e_;
    int eventId_20_;
    int arrivalEventId_24_;
    int scriptedBattleId_28_;
    int battleZoneId_2c_;
    char unknown_30_[0x6c - 0x30];
    short unknown_6c_;
    char unknown_6e_[2];
};

extern "C" Struct_ov017_021a9454* GetMessageWindow_020421a0(void);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" struct Struct_0214e34c* GetTimedMessageQueue_020d7a50(void);
extern "C" void ClearTimedMessageQueue_020d7aa0(struct TimedMessageQueue_020d7aa0_2* queue);
extern "C" void* GetShip_0200ffc0(struct Struct_0200ffc0* gameState);
extern "C" void func_020a7f40(unsigned char* arg0);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
#if defined(jpn)
extern "C" void StartMessage_0204500c(void*, const char*, int);
extern char data_ov017_021d7c28;
extern char data_ov017_021d7c49;
#else
extern "C" void StartMessage_0204500c(void*, const char*, int, int);
#endif
extern "C" void SetCameraFlags_020a28a0(unsigned char* camera, unsigned char flags);
extern "C" void ClearCameraFlags_020a28b0(unsigned char* camera, int flags);
extern "C" int GetMessageChoice_020457e0(void* window);
extern "C" void* GetZoneEntry_0200fd0c(GameState* gameState);
extern "C" void VectorizedMemset(void*, int, int);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void func_020a7f34(unsigned char* arg0);

// USA: UpdateShipPromptTask_ov017_021a9454
extern "C" ARM void UpdateShipPromptTask_ov017_021a9454(Struct_ov017_021a9454_2* task) {
    GameState* gameState = GameState::GetInstance();
    Struct_ov017_021a9454* messageWindow = GetMessageWindow_020421a0();
    GetZone3D_02012fe4();
    int followCamera = GetFollowCamera_020100f8((char*)gameState);
    int step = task->step_8_;

    if (step == 0) {
        struct Struct_0214e34c* timedMessageQueue = GetTimedMessageQueue_020d7a50();
        ClearTimedMessageQueue_020d7aa0((struct TimedMessageQueue_020d7aa0_2*)timedMessageQueue);
        void* stoppedShip = GetShip_0200ffc0((struct Struct_0200ffc0*)gameState);
        func_020a7f40((unsigned char*)stoppedShip);

        int isInsideBoatPrompt = task->isInsideBoatPrompt_10_;
        char* textBuffer = messageWindow->pTextBuffer_5c_;
        if (isInsideBoatPrompt == 0) {
#if defined(jpn)
            sprintf(textBuffer, &data_ov017_021d7c28);
#else
            sprintf(textBuffer, (const char*)((int)GetGameString((eGameString)(0x3a))));
#endif
        } else {
#if defined(jpn)
            sprintf(textBuffer, &data_ov017_021d7c49);
#else
            sprintf(textBuffer, (const char*)((int)GetGameString((eGameString)(0x3b))));
#endif
            task->destinationZoneId_c_ = 0x170c;
        }
#if defined(jpn)
        StartMessage_0204500c(messageWindow, textBuffer, 0);
#else
        StartMessage_0204500c(messageWindow, textBuffer, 0, 0xe3);
#endif
        messageWindow->hasTextSound_19b2_ = 0;
        messageWindow->isOpen_998_ = 1;
        SetCameraFlags_020a28a0((unsigned char*)followCamera, 2);
        task->step_8_ = 1;
        return;
    }

    if (step != 1 || messageWindow->messageState_9a0_ != 0) return;

    ClearCameraFlags_020a28b0((unsigned char*)followCamera, 2);
    if (GetMessageChoice_020457e0(messageWindow) == 0) {
        GetShip_0200ffc0((struct Struct_0200ffc0*)gameState);
        Struct_ov017_021a9454_3* zoneEntry = (Struct_ov017_021a9454_3*)GetZoneEntry_0200fd0c(gameState);
        VectorizedMemset(zoneEntry, 0, sizeof(*zoneEntry));
        zoneEntry->unknown_4_ = 1;
        zoneEntry->unknown_8_ = 1;
        zoneEntry->unknown_9_ = 1;
        zoneEntry->unknown_b_ = -1;
        zoneEntry->eventId_20_ = -1;
        zoneEntry->arrivalEventId_24_ = -1;
        zoneEntry->scriptedBattleId_28_ = -1;
        zoneEntry->battleZoneId_2c_ = -1;
        zoneEntry->lastScriptedBattleId_1e_ = -1;
        zoneEntry->hasEntrySound_c_ = 0;
        zoneEntry->unknown_6c_ = -1;
        zoneEntry->zoneId_0_ = (short)task->destinationZoneId_c_;
        zoneEntry->isZoneChangeRequested_2_ = 1;
        zoneEntry->hasPosition_7_ = 1;

        if (task->isInsideBoatPrompt_10_ == 0) {
            zoneEntry->position_10_.x = 0x100000;
            zoneEntry->position_10_.y = 0;
            zoneEntry->position_10_.z = 0x100000;
            zoneEntry->rotationY_1c_ = 0;
        } else {
            zoneEntry->position_10_.x = 0x5f0a;
            zoneEntry->position_10_.y = 0x3614;
            zoneEntry->position_10_.z = 0x570;
            zoneEntry->rotationY_1c_ = 0x4b66;
        }
        ResetMessageWindow_02043204((char*)messageWindow);
        task->isFinished_1_ = 1;
        return;
    }

    ResetMessageWindow_02043204((char*)messageWindow);
    void* ship = GetShip_0200ffc0((struct Struct_0200ffc0*)gameState);
    func_020a7f34((unsigned char*)ship);
    task->isFinished_1_ = 1;
}

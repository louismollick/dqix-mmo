#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Grotto/Main/ActiveGrottoClass.h"
#include "Resource/Brightness.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif
struct Struct_02018300_3;
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
struct Struct_ov017_021bec00_3 {
#if defined(jpn)
    char unknown_0_[0x240c];
#else
    char unknown1_0_[0x23ec];
#endif
    ActiveGrottoClass activeGrotto_23ec_;
};
union Struct_ov017_021bec00_4 { struct { int x_0_, y_4_; }; long long xAndY_0_; };
struct Struct_ov017_021bec00_5 {
#if defined(jpn)
    char unknown_0_[0x7e8];
#else
    char unknown1_0_[0x918];
#endif
    short windowWidth_918_;
    char unknown_91a_[0x998-0x91a];
    int isOpen_998_;
    char unknown_99c_[4];
    int messageState_9a0_, lineCount_9a4_;
    char unknown_9a8_[0x1858-0x9a8];
    Struct_ov017_021bec00_4 textPosition_1858_;
#if defined(jpn)
    char unknown_1730_[0x17de - 0x1730];
#else
    char unknown_1860_[0x19ae - 0x1860];
#endif
    unsigned char nextPageMarkerCounter_19ae_, isNextPageMarkerVisible_19af_;
    char unknown_19b0_[8];
    unsigned char isTextCentered_19b8_;
};
struct Struct_ov017_021bec00 {
    unsigned short zoneId_0_;
    char unknown_2_[2];
    unsigned char unknown_4_;
    char unknown_5_[2];
    unsigned char hasPosition_7_, unknown_8_, unknown_9_;
    char unknown_a_;
    signed char unknown_b_;
    unsigned char hasEntrySound_c_;
    char unknown_d_[3];
    int positionX_10_, positionY_14_, positionZ_18_;
    short rotationY_1c_, lastScriptedBattleId_1e_;
    int unknown_20_[4];
    char unknown_30_[0x6c-0x30];
    short unknown_6c_;
    char unknown_6e_[2];
};
struct Struct_ov017_021bec00_2 {
    unsigned char unknown_0_, isFinished_1_;
    char unknown_2_[0x38-2];
    int step_38_;
    char unknown_3c_[4];
    int loadTaskId_40_;
    SafeAllocator allocator_44_;
    char stringList_58_[0xa4];
};
extern "C" void func_0202ae18();
extern "C" Struct_ov017_021bec00_3* GetZone3D_02012fe4();
extern "C" void VectorizedMemset(void*, int, unsigned int);
extern "C" int sprintf(char*, const char*, ...);
#if defined(jpn)
extern "C" void StartMessage_0204500c(Struct_ov017_021bec00_5*, char*, int);
#else
extern "C" void StartMessage_0204500c(Struct_ov017_021bec00_5*, char*, int, int);
#endif
#if defined(jpn)
extern "C" void SetMessageWindowRect_02042b98(Struct_ov017_021bec00_5*, int, int, int, int);
#else
extern "C" void SetMessageWindowRect_02042b98(Struct_ov017_021bec00_5*, int, int, int, int);
#endif
extern "C" void FreeGrottoPopupTaskMemory_ov017_021bef84(Struct_ov017_021bec00_2*);
extern "C" Struct_ov017_021bec00_5* GetMessageWindow_020421a0();
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3*, int);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion*, unsigned int);
extern "C" Struct_ov017_021bec00* GetZoneEntry_0200fd0c(GameState*);
extern "C" void ResetZoneLoadTask_ov017_0219e310(unsigned char*, int);
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2*, QueueNode_0201bdac*);
extern "C" void ResetMessageWindow_02043204(char*);
extern "C" void EnablePlayerControl_020397c0(void*);
extern AllocatorUnion gMainHeap_02114e20;
#if defined(jpn)
extern char gGrottoRuleStringPath_ov017_jpn_021d86ac[], gPopupNamePadWaitFormat_ov017_jpn_021d86c6[];
#else
extern char gGrottoRuleStringPath_ov017_021d7e98[], gPopupNamePadWaitFormat_ov017_021d7eb2[];
#endif
// USA: UpdateGrottoNamePopupTask_ov017_021bec00
extern "C" ARM void UpdateGrottoNamePopupTask_ov017_021bec00(Struct_ov017_021bec00_2* task) {
    GameState* gameState = GameState::GetInstance();
    func_0202ae18();
    GameResources* gameResources = GetGameResources();
    Struct_ov017_021bec00_5* messageWindow = GetMessageWindow_020421a0();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    ActiveGrottoClass* activeGrotto = &GetZone3D_02012fe4()->activeGrotto_23ec_;
    gameState->GetGrottoStruct();
    char text[0x100] = {};
    messageWindow->nextPageMarkerCounter_19ae_ = 0;
    if (task->step_38_ == 0) {
        DisablePlayerControl_020397cc((Struct_02018300_3*)gameState->GetUnknownGameObject(), 1);
        SetFlags04(gameResources, 0xc0);
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        RequestSingleFontLoad_02094b30(fontLoader, 0x203, 0);
        if (UpdateFontLoad_02094b4c(fontLoader)) {
            task->step_38_ = 1;
            task->allocator_44_.CreateTypeA(AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0xc00), 0xc00);
#if defined(jpn)
            task->loadTaskId_40_ = loader->QueueLoadFile(gGrottoRuleStringPath_ov017_jpn_021d86ac, 0);
#else
            task->loadTaskId_40_ = loader->QueueLoadFile(gGrottoRuleStringPath_ov017_021d7e98, 0);
#endif
        }
    } else if (task->step_38_ == 1) {
        if (loader->GetTaskStatus(task->loadTaskId_40_)) {
            void* fileData;
            unsigned int fileSize;
            loader->GetLoadedFileByID(task->loadTaskId_40_, &fileData, &fileSize);
            task->allocator_44_.Reset();
            ((StringList*)(&task->stringList_58_))->LoadFromMemory((SafeAllocator*)(&task->allocator_44_), (const void*)(fileData), fileSize);
            loader->RemoveTask(task->loadTaskId_40_);
            task->loadTaskId_40_ = -1;
            task->step_38_ = 2;
        }
    } else if (task->step_38_ == 2) {
        if (!IsBrightnessTransitionActive(gameResources)) {
            if ((unsigned char&)activeGrotto->unknown_260_[2]) {
                Struct_ov017_021bec00* zoneEntry = GetZoneEntry_0200fd0c(gameState);
                VectorizedMemset(zoneEntry, 0, 0x70);
                zoneEntry->unknown_4_ = 1;
                zoneEntry->unknown_8_ = 1;
                zoneEntry->unknown_9_ = 1;
                zoneEntry->unknown_b_ = -1;
                zoneEntry->unknown_20_[0] = -1;
                zoneEntry->unknown_20_[1] = -1;
                zoneEntry->unknown_20_[2] = -1;
                zoneEntry->unknown_20_[3] = -1;
                zoneEntry->lastScriptedBattleId_1e_ = -1;
                zoneEntry->hasEntrySound_c_ = 0;
                zoneEntry->unknown_6c_ = -1;
                zoneEntry->zoneId_0_ = (unsigned short&)activeGrotto->unknown_274_;
                Vector3fix position = *(Vector3fix*)&activeGrotto->unknown_264_[1];
                zoneEntry->positionX_10_ = position.x;
                zoneEntry->positionY_14_ = position.y;
                zoneEntry->positionZ_18_ = position.z;
                zoneEntry->rotationY_1c_ = 0x3244;
                zoneEntry->hasPosition_7_ = 1;
                Queue_0201bdac_2* queue;
                unsigned char* zoneLoadTask = (unsigned char*)gameResources->unknown_ptr_array_36fc[4];
                queue = (Queue_0201bdac_2*)gameResources->unknown_ptr_array_36fc[0];
                ResetZoneLoadTask_ov017_0219e310(zoneLoadTask, 0);
                AppendToQueue_020469b4(queue, (QueueNode_0201bdac*)zoneLoadTask);
                activeGrotto->unknown_260_[2] = 0;
                FreeGrottoPopupTaskMemory_ov017_021bef84(task);
                task->isFinished_1_ = 1;
            } else {
#if defined(jpn)
                sprintf(text, gPopupNamePadWaitFormat_ov017_jpn_021d86c6, activeGrotto->GetPopupName());
                StartMessage_0204500c(messageWindow, text, 0);
#else
                sprintf(text, gPopupNamePadWaitFormat_ov017_021d7eb2, activeGrotto->GetPopupName());
                StartMessage_0204500c(messageWindow, text, 0, 256);
#endif
                messageWindow->isTextCentered_19b8_ = 1;
                messageWindow->isNextPageMarkerVisible_19af_ = 0;
#if defined(jpn)
                SetMessageWindowRect_02042b98(messageWindow, (256-messageWindow->windowWidth_918_)/2, 64, messageWindow->windowWidth_918_, 30);
#else
                SetMessageWindowRect_02042b98(messageWindow, (256-messageWindow->windowWidth_918_)/2, 64, messageWindow->windowWidth_918_, 30);
#endif
                long long textPosition = messageWindow->textPosition_1858_.xAndY_0_;
                int textX = (int)textPosition;
                int textY = (int)(textPosition >> 32) + 3;
                messageWindow->textPosition_1858_.x_0_ = textX;
                messageWindow->textPosition_1858_.y_4_ = textY;
                messageWindow->lineCount_9a4_ = 1;
                messageWindow->isOpen_998_ = 1;
                task->step_38_ = 3;
            }
        }
    } else if (task->step_38_ == 3 && messageWindow->messageState_9a0_ == 0) {
        ResetMessageWindow_02043204((char*)messageWindow);
        EnablePlayerControl_020397c0(gameState->GetUnknownGameObject());
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        ClearLoadedFontSet_02094b38(fontLoader, 0x1f9);
        CancelFontLoad_02094ab0(fontLoader);
        FreeGrottoPopupTaskMemory_ov017_021bef84(task);
        task->isFinished_1_ = 1;
    }
}

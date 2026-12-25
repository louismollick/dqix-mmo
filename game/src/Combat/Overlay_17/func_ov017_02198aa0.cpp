#include <globaldefs.h>
#include "World/ZoneLifecycle.h"
#include "GameState/GameState.h"
#include "Resource/Brightness.h"
#include "Resource/MessageSystem.h"
#include "Combat/Main/CopyRecord0200fbb4.h"
#include "Input/Input.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ec84 func_0202e7f4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

struct Struct_0203402c;
struct Struct_02015ef4;
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
struct Struct_ov017_02198aa0 { int x_0_,y_4_,z_8_; };
struct Struct_ov017_02198aa0_2 { unsigned char unknown_0_[8]; signed char zoneIdOffset_8_; unsigned char unknown_9_[3]; int entranceZoneId_c_; Struct_ov017_02198aa0 entrancePosition_10_; };
struct Struct_ov017_02198aa0_3 { unsigned char kind_0_; unsigned char unknown_1_[19]; };
struct Struct_ov017_02198aa0_4 { unsigned short zoneId_0_; unsigned char unknown_2_[5]; unsigned char hasPosition_7_; unsigned char unknown_8_[4]; unsigned char hasEntrySound_c_; unsigned char unknown_d_[15]; unsigned short rotationY_1c_; };
extern "C" void* func_020100bc(GameState*);
extern "C" int GetMessageWindow_020421a0();
extern "C" void* func_0202ae18();
extern "C" void* GetZone3D_02012fe4();
extern "C" int IsPerformingGesture_020535c8(signed char*);
extern "C" int IsInPitfall_0203402c(Struct_0203402c*);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" int IsLocalWirelessGuest_0202c540(void*);
extern "C" void ResetInteractionPrompt_ov017_0219a674(unsigned char*);
extern "C" void SubmitInteractionPrompt_ov017_0219b33c(void*, Struct_ov017_02198aa0_3*);
extern "C" int func_0202ec84(void*, Struct_02015ef4*, int*, int*);
extern "C" void* GetZoneEntry_0200fd0c(GameState*);
extern "C" void InitZoneEntry_02070378(char*);
extern "C" void ResetZoneLoadTask_ov017_0219e310(unsigned char*, int);
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2*, QueueNode_0201bdac*);
extern "C" void ResetGrottoDiscoveryTask_ov017_021be0a0(unsigned char*);

// USA: UpdateGrottoSpotInteraction_ov017_02198aa0
extern "C" ARM void UpdateGrottoSpotInteraction_ov017_02198aa0(GameResources* gameResources) {
    GameState* gameState = GameState::GetInstance();
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    void* camera = func_020100bc(gameState);
    GameResources* globalResources = GetGameResources();
    MessageWindow_02021b84* messageWindow = (MessageWindow_02021b84*)GetMessageWindow_020421a0();
    void* wireless = func_0202ae18();
    void* zone = GetZone3D_02012fe4();
    GrottoStruct* grotto = gameState->GetGrottoStruct();
    unsigned char discoveryState = grotto->activeMapData.GetDiscoveryState();
    unsigned char mapType = grotto->activeMapData.GetMapType();
    unsigned char environ = grotto->activeEnviron;
    if (IsPerformingGesture_020535c8((signed char*)currentLeader) || !grotto->unknown_0[0]) return;
    if (((Struct_ov017_02198aa0_2*)grotto)->entranceZoneId_c_ != currentLeader->obj3D_.GetField06() || messageWindow->messageState_9a0_) return;
    if (IsBrightnessTransitionActive(globalResources)) return;
    if (IsInPitfall_0203402c((Struct_0203402c*)currentLeader)) return;
    if (discoveryState != 2 && discoveryState != 3 && IsLocalWirelessOn_0202b7d8((int*)wireless) && IsLocalWirelessGuest_0202c540(wireless)) return;
    Struct_ov017_02198aa0 entrancePosition = ((Struct_ov017_02198aa0_2*)grotto)->entrancePosition_10_;
    int isAtEntrance = 0;
    if (entrancePosition.x_0_ - 0x2666 < currentLeader->obj3D_.position_.x && currentLeader->obj3D_.position_.x < entrancePosition.x_0_ + 0x2666 &&
          entrancePosition.z_8_ - 0x2666 < currentLeader->obj3D_.position_.z && currentLeader->obj3D_.position_.z < entrancePosition.z_8_ + 0x2666 &&
          entrancePosition.y_4_ - 0x1000 < currentLeader->obj3D_.position_.y && currentLeader->obj3D_.position_.y < entrancePosition.y_4_ + 0x1000) isAtEntrance = 1;
    if (!isAtEntrance) return;
    Struct_ov017_02198aa0_3 prompt;
    ResetInteractionPrompt_ov017_0219a674((unsigned char*)&prompt);
    prompt.kind_0_ = 4;
    SubmitInteractionPrompt_ov017_0219b33c(gameResources, &prompt);
    int isConfirmed = 0;
    if (g_keyManager.TestKeysPressed(1)) isConfirmed = 1;
    int touchX = -1;
    int touchY = -1;
    if (g_touchInput.released_ && (unsigned int)g_touchInput.prevTimeHeld_ < 10) { touchX = g_touchInput.prevX_; touchY = g_touchInput.prevY_; }
    {
        int leaderScreenX, leaderScreenY;
        func_0202ec84(camera, (Struct_02015ef4*)&currentLeader->obj3D_.position_, &leaderScreenX, &leaderScreenY);
        if (touchX > 0x70 && touchX < 0x90 && touchY > 0x28 && touchY < 0x60) isConfirmed = 1;
        else if (leaderScreenX - 12 < touchX && touchX < leaderScreenX + 12 && leaderScreenY - 12 < touchY && touchY < leaderScreenY + 12) isConfirmed = 0;
    }
    if (!isConfirmed) return;
    if ((unsigned char)(discoveryState + 254) <= 1) {
        ClearMapBossDefeatOutsideGrotto_0201bfd4(static_cast<Zone3D*>(zone));
        Struct_ov017_02198aa0_4* zoneEntry = (Struct_ov017_02198aa0_4*)GetZoneEntry_0200fd0c(gameState);
        InitZoneEntry_02070378((char*)zoneEntry);
        zoneEntry->hasPosition_7_ = 1;
        zoneEntry->hasEntrySound_c_ = 1;
        if (mapType == 2) {
            switch (environ) {
            case 1: zoneEntry->zoneId_0_ = 0xa08d; break;
            case 2: zoneEntry->zoneId_0_ = 0xa0f1; break;
            case 3: zoneEntry->zoneId_0_ = 0xa155; break;
            case 4: zoneEntry->zoneId_0_ = 0xa1b9; break;
            case 5: zoneEntry->zoneId_0_ = 0xa21d; break;
            default: zoneEntry->zoneId_0_ = 0xa08d; break;
            }
            unsigned short zoneIdOffset = ((Struct_ov017_02198aa0_2*)grotto)->zoneIdOffset_8_;
            zoneEntry->zoneId_0_ += zoneIdOffset;
            zoneEntry->rotationY_1c_ = 0x323d;
        } else {
            zoneEntry->zoneId_0_ = 0x9c41;
        }
        SetZoneEntry_0200fcfc(gameState, zoneEntry);
        Queue_0201bdac_2* zoneLoadQueue = (Queue_0201bdac_2*)globalResources->unknown_ptr_array_36fc[0];
        unsigned char* zoneLoadTask = (unsigned char*)globalResources->unknown_ptr_array_36fc[4];
        ResetZoneLoadTask_ov017_0219e310(zoneLoadTask, 0);
        AppendToQueue_020469b4(zoneLoadQueue, (QueueNode_0201bdac*)zoneLoadTask);
    } else {
        Queue_0201bdac_2* discoveryQueue = (Queue_0201bdac_2*)gameResources->unknown_ptr_array_36fc[0];
        unsigned char* discoveryTask = (unsigned char*)globalResources->unknown_ptr_array_3afc[26];
        ResetGrottoDiscoveryTask_ov017_021be0a0(discoveryTask);
        AppendToQueue_020469b4(discoveryQueue, (QueueNode_0201bdac*)discoveryTask);
    }
}

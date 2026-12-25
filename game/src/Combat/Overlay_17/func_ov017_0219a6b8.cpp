#include <globaldefs.h>
#include "GameState/GameState.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "Input/Input.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02046708 func_02047528
#endif

struct GlobalFlags_02012de8;
struct QueueNode_02015438;
struct Struct_0200ffc0;
struct Struct_02018300_3;
struct Struct_0203402c;
extern "C" void* GetMessageWindow_020421a0();
extern "C" Zone3D* GetZone3D_02012fe4();
extern "C" GlobalFlags_02012de8* func_020d6c00();
extern "C" int IsQueueEmpty_02046b08(void**);
extern "C" int GetQueueHeadType_02046b24(QueueNode_02015438**);
extern "C" int func_02046708(GlobalFlags_02012de8*, unsigned int);
extern "C" unsigned char* GetShip_0200ffc0(Struct_0200ffc0*);
extern "C" int IsPerformingGesture_020535c8(signed char*);
extern "C" int IsInPitfall_0203402c(Struct_0203402c*);
extern "C" unsigned char IsOnLadder_02039d7c(char*);
extern "C" void __clear(void*, int);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3*, int);
extern "C" void func_020a7f40(unsigned char*);
extern "C" void func_020a7f34(unsigned char*);
extern "C" void EnablePlayerControl_020397c0(void*);

// USA: UpdateMenuIconTouch_ov017_0219a6b8
extern "C" ARM void UpdateMenuIconTouch_ov017_0219a6b8(GameResources* gameResources) {
    GameState* gameState = GameState::GetInstance();
    unsigned char* ship;
    GetMessageWindow_020421a0();
    unsigned short zoneId = GetZone3D_02012fe4()->currentZoneID_;
    GlobalFlags_02012de8* globalFlags = func_020d6c00();
    if (!IsQueueEmpty_02046b08((void**)gameResources->unknown_ptr_array_36fc[0])) return;
    if (GetQueueHeadType_02046b24((QueueNode_02015438**)(void**)gameResources->unknown_ptr_array_36fc[0]) == 2) return;
    if (func_02046708(globalFlags, 0x800)) return;
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    if (!currentLeader) return;
    ship = GetShip_0200ffc0((Struct_0200ffc0*)gameState);
    if (IsPerformingGesture_020535c8((signed char*)currentLeader)) return;
    if (g_keyManager.TestKeysHeld(2) && !gameResources->unknown_3658_[0]) return;
    if (IsInPitfall_0203402c((Struct_0203402c*)currentLeader)) return;
    if (IsOnLadder_02039d7c((char*)currentLeader)) return;
    if (zoneId == 0x2774) return;
    int spriteIndices[1];
    __clear(spriteIndices, sizeof(spriteIndices));
    for (int i = 0; i < 1; ++i) {
        int spriteIndex = spriteIndices[i];
        int width = 24;
        int height = 24;
        if (spriteIndex == 0) { width = 32; height = 32; }
        if (g_touchInput.pressed_) {
            int pressedX, pressedY;
            g_touchInput.GetTouchPoint(&pressedX, &pressedY);
            if (gameResources->unknown_3634_[spriteIndex] < pressedX && pressedX < gameResources->unknown_3634_[spriteIndex] + width && gameResources->unknown_3646_[spriteIndex] < pressedY && pressedY < gameResources->unknown_3646_[spriteIndex] + height) {
                DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
                if (ship && zoneId == 0x2710) func_020a7f40(ship);
                gameResources->unknown_3658_[spriteIndex] = 1;
            }
        } else if (g_touchInput.isRepeatValid_ && (g_touchInput.currentReading_.isHeld)) {
            int heldX, heldY;
            g_touchInput.GetTouchPoint(&heldX, &heldY);
            if (gameResources->unknown_3658_[spriteIndex] == 1) {
                if (!(gameResources->unknown_3634_[spriteIndex] < heldX && heldX < gameResources->unknown_3634_[spriteIndex] + width && gameResources->unknown_3646_[spriteIndex] < heldY && heldY < gameResources->unknown_3646_[spriteIndex] + height)) gameResources->unknown_3658_[spriteIndex] = 2;
            } else if (gameResources->unknown_3658_[spriteIndex] == 2) {
                int draggedX = (heldX - 12 + gameResources->unknown_3634_[spriteIndex]) / 2;
                int draggedY = (heldY - 12 + gameResources->unknown_3646_[spriteIndex]) / 2;
                if (draggedX < 0) draggedX = 0;
                if (256 - width < draggedX) draggedX = 256 - width;
                if (draggedY < 0) draggedY = 0;
                if (192 - height < draggedY) draggedY = 192 - height;
                gameResources->unknown_3634_[spriteIndex] = draggedX;
                gameResources->unknown_3646_[spriteIndex] = draggedY;
            }
        } else if (g_touchInput.released_) {
            if (gameResources->unknown_3658_[spriteIndex]) {
                EnablePlayerControl_020397c0(currentLeader);
                if (ship && zoneId == 0x2710) func_020a7f34(ship);
            }
            if (gameResources->unknown_3658_[spriteIndex] == 1) {
                gameResources->unknown_42e3_[1] = 1;
                EnablePlayerControl_020397c0(currentLeader);
                if (ship && zoneId == 0x2710) func_020a7f34(ship);
            }
            gameResources->unknown_3658_[spriteIndex] = 0;
        } else if (gameResources->unknown_3658_[spriteIndex]) {
            EnablePlayerControl_020397c0(currentLeader);
            if (ship && zoneId == 0x2710) func_020a7f34(ship);
            gameResources->unknown_3658_[spriteIndex] = 0;
        }
        if (gameResources->unknown_3658_[spriteIndex]) return;
    }
}

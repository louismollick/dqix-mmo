#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "GameState/GameState.h"
#include "Graphics/Vector.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "std_library_functions.h"
#include "Resource/GameResources.h"
#include "Resource/GameStrings.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_ov017_021c1af0 { unsigned char unknown_0_, isFinished_1_; char unknown_2_[6]; int step_8_, isStarflight_c_; };
struct Struct_ov017_021c1af0_2 {
    unsigned short zoneId_0_;
    unsigned char isZoneChangeRequested_2_;
    char unknown_3_[4];
    unsigned char hasPosition_7_;
    char unknown_8_[8];
    Vector3i position_10_;
    unsigned short rotationY_1c_;
};
struct QueueNode_0201bdac { char unknown_0_[8]; unsigned short eventId_8_; };
struct Queue_0201bdac_2;
struct Struct_02046574_2;
#if defined(jpn)
enum { Enum_ov017_021c1af0_92 = 0x28, Enum_ov017_021c1af0_2456 = 0x868, Enum_ov017_021c1af0_2464 = 0x870,
       Enum_ov017_021c1af0_6574 = 0x17de, Enum_ov017_021c1af0_6578 = 0x17e2 };
extern const char data_ov017_021d8730[];
extern const char data_ov017_021d876c[];
#else
enum { Enum_ov017_021c1af0_92 = 0x5c, Enum_ov017_021c1af0_2456 = 0x998, Enum_ov017_021c1af0_2464 = 0x9a0,
       Enum_ov017_021c1af0_6574 = 0x19ae, Enum_ov017_021c1af0_6578 = 0x19b2 };
#endif
struct Struct_02018300_3;
struct LocalWireless_0202c1a4;
extern "C" Zone3D* GetZone3D_02012fe4();
extern "C" int* func_0202ae18();
extern "C" Struct_02046574_2* GetMessageWindow_020421a0();
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3*, int);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4*);
extern "C" int SendPartyToTemple_ov017_0219ff58(GameResources*, int, int, int);
extern "C" Struct_ov017_021c1af0_2* GetZoneEntry_0200fd0c(GameState*);
extern "C" void InitZoneEntry_02070378(char*);
extern "C" void ResetEventTask_ov017_021baedc(QueueNode_0201bdac*, int);
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2*, QueueNode_0201bdac*);
extern "C" void SetStarflightStop_ov017_021d1c2c(unsigned char, unsigned short);
extern "C" void SendStarflightDestination_ov017_021d1dc0(unsigned short, int, int*, int, int);
extern "C" void SetMessageString_02046574(Struct_02046574_2*, int, char*);
extern "C" void StartMessage_0204500c(void*, const char*, int
#if !defined(jpn)
    , int
#endif
);
extern "C" int TestRealmOfTheMightyFlags_02011b50(void*, int);
extern "C" void QueueRealmOfTheMightyMenuTask_ov017_0219c520();
extern "C" void ResetMessageWindow_02043204(char*);
extern "C" void EnablePlayerControl_020397c0(void*);

// USA: UpdateVehicleDepartureTask_ov017_021c1af0
extern "C" ARM void UpdateVehicleDepartureTask_ov017_021c1af0(Struct_ov017_021c1af0* task) {
    GameState* gameState = GameState::GetInstance();
    Zone3D* zone = GetZone3D_02012fe4();
    if (task->step_8_ == 0) {
        DisablePlayerControl_020397cc((Struct_02018300_3*)gameState->GetProtagonist(), 1);
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        RequestSingleFontLoad_02094b30(fontLoader, 0x204, 0);
        if (UpdateFontLoad_02094b4c(fontLoader)) task->step_8_ = 1;
    } else if (task->step_8_ == 1) {
        Struct_02046574_2* messageWindow = GetMessageWindow_020421a0();
        int* wireless = func_0202ae18();
        if (!IsLocalWirelessOn_0202b7d8(wireless) || (IsLocalWirelessOn_0202b7d8(wireless) && GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless) == 0)) {
            GameResources* gameResources = GetGameResources();
            Queue_0201bdac_2* queue = static_cast<Queue_0201bdac_2*>(gameResources->unknown_ptr_array_36fc[0]);
            QueueNode_0201bdac* eventTask = static_cast<QueueNode_0201bdac*>(gameResources->unknown_ptr_array_371c[6]);
            if (SendPartyToTemple_ov017_0219ff58(gameResources, 1, 0, 0)) {
                task->step_8_ = 2;
                return;
            }
            gameState->GetProtagonist();
            Struct_ov017_021c1af0_2* zoneEntry = GetZoneEntry_0200fd0c(gameState);
            if (task->isStarflight_c_ == 0) {
                InitZoneEntry_02070378((char*)zoneEntry);
                zoneEntry->isZoneChangeRequested_2_ = 1;
                zoneEntry->hasPosition_7_ = 1;
                zoneEntry->zoneId_0_ = 0x2710;
                zoneEntry->position_10_ = (*reinterpret_cast<Vector3i*>(zone->unk_276c + 0x8));
                zoneEntry->rotationY_1c_ = (*reinterpret_cast<int*>(zone->unk_276c + 0x14));
            } else if ((*reinterpret_cast<unsigned short*>(zone->unk_276c + 0x48)) == 3) {
                ResetEventTask_ov017_021baedc(eventTask, 1);
                eventTask->eventId_8_ = 0x7345;
                (*reinterpret_cast<unsigned char*>(zone->unk_276c + 0xb3)) = 1;
                AppendToQueue_020469b4(queue, eventTask);
                SetStarflightStop_ov017_021d1c2c(0, 1);
                int position[3];
                SendStarflightDestination_ov017_021d1dc0(0, 0, position, 0x7345, 0);
            } else {
                InitZoneEntry_02070378((char*)zoneEntry);
                zoneEntry->isZoneChangeRequested_2_ = 1;
                zoneEntry->hasPosition_7_ = 1;
                zoneEntry->zoneId_0_ = 0x2774;
                zoneEntry->position_10_ = (*reinterpret_cast<Vector3i*>(zone->unk_276c + 0x4c));
                zoneEntry->rotationY_1c_ = (*reinterpret_cast<int*>(zone->unk_276c + 0x58));
            }
            task->step_8_ = 2;
        } else {
            char* textBuffer = (*reinterpret_cast<char**>(reinterpret_cast<char*>(messageWindow) + Enum_ov017_021c1af0_92));
#if defined(jpn)
            if (task->isStarflight_c_ == 0) sprintf(textBuffer, data_ov017_021d8730, gameState->GetUnknownGameObject()->baseStats_->unk);
            else sprintf(textBuffer, data_ov017_021d876c, gameState->GetUnknownGameObject()->baseStats_->unk);
            StartMessage_0204500c(messageWindow, textBuffer, 0);
#else
            if (task->isStarflight_c_ == 0) sprintf(textBuffer, GetGameString((eGameString)(0x3c)));
            else sprintf(textBuffer, GetGameString((eGameString)(0x3d)));
            SetMessageString_02046574(messageWindow, 0, (char*)gameState->GetUnknownGameObject()->baseStats_);
            StartMessage_0204500c(messageWindow, textBuffer, 0, 0xe3);
#endif
            (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(messageWindow) + Enum_ov017_021c1af0_6578)) = 0;
            (*reinterpret_cast<int*>(reinterpret_cast<char*>(messageWindow) + Enum_ov017_021c1af0_2456)) = 1;
            task->step_8_ = 3;
        }
    } else if (task->step_8_ == 2) {
        if (TestRealmOfTheMightyFlags_02011b50(gameState, 1)) {
            QueueRealmOfTheMightyMenuTask_ov017_0219c520();
        }
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        ClearLoadedFontSet_02094b38(fontLoader, 0x1f9);
        CancelFontLoad_02094ab0(fontLoader);
        task->isFinished_1_ = 1;
    } else if (task->step_8_ == 3) {
        Struct_02046574_2* messageWindow = GetMessageWindow_020421a0();
        (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(messageWindow) + Enum_ov017_021c1af0_6574)) = 0;
        if (!(*reinterpret_cast<int*>(reinterpret_cast<char*>(messageWindow) + Enum_ov017_021c1af0_2464))) {
            ResetMessageWindow_02043204((char*)messageWindow);
            EnablePlayerControl_020397c0(gameState->GetProtagonist());
            FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
            ClearLoadedFontSet_02094b38(fontLoader, 0x204);
            CancelFontLoad_02094ab0(fontLoader);
            task->isFinished_1_ = 1;
        }
    }
}

#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

struct Struct_ov017_021cd748_6 { char unknown_0_[4]; unsigned short unknown_4_; unsigned short unknown_6_; unsigned short unknown_8_; unsigned short unknown_a_; short unknown_c_; short unknown_e_; short unknown_10_; };
struct Struct_ov017_021d1e50 { unsigned short zoneId_0_; char unknown_2_[5]; unsigned char hasPosition_7_; char unknown_8_[8]; Vector3i position_10_; unsigned short rotationY_1c_; char unknown_1e_[0x43]; unsigned char isStarflightArrival_61_; };
struct Struct_ov017_021d1e50_2 {
    unsigned short currentZoneID_0_;
#if defined(jpn)
    char unknown_2_[0x27f6];
#else
    char unknown1_2_[0x27b6];
#endif
    Vector3i starflightPosition_27b8_;
};
struct Queue_0201bdac_2;
struct QueueNode_0201bdac { char unknown_0_[8]; };
struct Struct_ov017_021d1e50_3 : QueueNode_0201bdac {
    unsigned short eventId_8_;
#if defined(jpn)
    char unknown_a_[0xf7];
#else
    char unknown1_a_[0xfb];
#endif
    unsigned char unknown_105_;
};
struct LocalWireless_0202c1a4;
extern "C" int GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4*);
extern "C" int IsQueueEmpty_02046b08(void**);
extern "C" Struct_ov017_021d1e50_2* GetZone3D_02012fe4();
extern "C" void ResetEventTask_ov017_021baedc(Struct_ov017_021d1e50_3*, int);
extern "C" void func_ov017_021bbbf8(void*, unsigned short);
extern "C" int GetStoryChapter_0201079c(char*);
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2*, QueueNode_0201bdac*);
extern "C" void* GetZoneEntry_0200fd0c(GameState*);
extern "C" void InitZoneEntry_02070378(char*);
extern "C" void SetZoneEntry_0200fcfc(void*, const void*);
extern "C" void ResetZoneLoadTask_ov017_0219e310(unsigned char*, int);
extern "C" void QueueArrivalEffectTask_ov017_021a65c4(void*, unsigned char, int);

// USA: HandleStarflightDestinationPacket_ov017_021d1e50
extern "C" ARM void HandleStarflightDestinationPacket_ov017_021d1e50(int senderIndex, Struct_ov017_021cd748_6* packet, GameState* gameState, GameResources* gameResources, LocalWireless_0202c1a4* wireless) {
    Struct_ov017_021d1e50* zoneEntry;
    int isFieldStop;
    int currentZoneID;
    int eventId;
    Queue_0201bdac_2* taskQueue;
    Struct_ov017_021d1e50_3* eventTask;
    if (!GetOwnProtagonistObjectIndex_0202c1a4(wireless)) return;
    taskQueue = (Queue_0201bdac_2*)gameResources->unknown_ptr_array_36fc[0];
    if (!IsQueueEmpty_02046b08((void**)taskQueue)) return;
    Struct_ov017_021d1e50_2* zone = GetZone3D_02012fe4();
    currentZoneID = zone->currentZoneID_0_;
    if (currentZoneID != 0x1901 && currentZoneID != 0x1902 && currentZoneID != 0x1903 && currentZoneID != 0x1904) return;
    if (packet->unknown_8_ || packet->unknown_a_) {
        eventTask = (Struct_ov017_021d1e50_3*)gameResources->unknown_ptr_array_371c[6];
        ResetEventTask_ov017_021baedc(eventTask, 1);
        eventId = packet->unknown_8_;
        int secondEventId = packet->unknown_a_;
        if (!eventId) { eventId = secondEventId; secondEventId = 0; }
        eventTask->eventId_8_ = eventId;
        func_ov017_021bbbf8(eventTask, secondEventId);
        if (GetStoryChapter_0201079c((char*)gameState) >= 0x13 && eventId == 0x7345 && (unsigned int)(currentZoneID - 0x1901) <= 3) eventTask->unknown_105_ = 1;
        AppendToQueue_020469b4(taskQueue, eventTask);
    } else {
        zoneEntry = (Struct_ov017_021d1e50*)GetZoneEntry_0200fd0c(gameState);
        InitZoneEntry_02070378((char*)zoneEntry);
        isFieldStop = 1;
        zoneEntry->hasPosition_7_ = 1;
        if (packet->unknown_4_) {
            switch (packet->unknown_4_) {
            case 1:
                zoneEntry->zoneId_0_ = 0x1198;
                isFieldStop = 0;
                zoneEntry->rotationY_1c_ = 0;
                zoneEntry->position_10_.x = -0xd000;
                zoneEntry->position_10_.y = 0x4333;
                zoneEntry->position_10_.z = -0xd000;
                break;
            case 2:
                zoneEntry->zoneId_0_ = 0x4e27;
                zoneEntry->rotationY_1c_ = 0;
                zoneEntry->position_10_.x = -0x2b000;
                zoneEntry->position_10_.y = 0x14cc;
                zoneEntry->position_10_.z = -0x22000;
                break;
            case 4:
                zoneEntry->zoneId_0_ = 0x4e42;
                zoneEntry->rotationY_1c_ = 0;
                zoneEntry->position_10_.x = 0x4000;
                zoneEntry->position_10_.y = 0x14cc;
                zoneEntry->position_10_.z = 0x41000;
                break;
            case 3:
                zoneEntry->zoneId_0_ = 0x10cd;
                zoneEntry->rotationY_1c_ = 0x3244;
                isFieldStop = 0;
                zoneEntry->position_10_.x = 0;
                zoneEntry->position_10_.y = -0x6ccc;
                zoneEntry->position_10_.z = 0;
                break;
            case 5:
                zoneEntry->zoneId_0_ = 0x1130;
                zoneEntry->rotationY_1c_ = 0x3244;
                isFieldStop = 0;
                zoneEntry->position_10_.x = 0;
                zoneEntry->position_10_.y = -0x5ccc;
                zoneEntry->position_10_.z = 0x1000;
                break;
            }
            SetZoneEntry_0200fcfc(gameState, zoneEntry);
            unsigned char* zoneLoadTask = (unsigned char*)gameResources->unknown_ptr_array_36fc[4];
            ResetZoneLoadTask_ov017_0219e310(zoneLoadTask, 0);
            AppendToQueue_020469b4(taskQueue, (QueueNode_0201bdac*)zoneLoadTask);
            if (isFieldStop) QueueArrivalEffectTask_ov017_021a65c4(gameResources, 1, 0);
        } else if (packet->unknown_6_) {
            zoneEntry->isStarflightArrival_61_ = 1;
            zoneEntry->zoneId_0_ = packet->unknown_6_;
            zoneEntry->rotationY_1c_ = 0;
            zoneEntry->position_10_.x = 0x100000;
            zoneEntry->position_10_.y = 0;
            zoneEntry->position_10_.z = 0x100000;
            Vector3i starflightPosition;
            starflightPosition.x = packet->unknown_c_ << 7;
            starflightPosition.y = packet->unknown_e_ << 7;
            starflightPosition.z = packet->unknown_10_ << 7;
            zone->starflightPosition_27b8_ = starflightPosition;
            SetZoneEntry_0200fcfc(gameState, zoneEntry);
            unsigned char* zoneLoadTask = (unsigned char*)gameResources->unknown_ptr_array_36fc[4];
            ResetZoneLoadTask_ov017_0219e310(zoneLoadTask, 0);
            AppendToQueue_020469b4(taskQueue, (QueueNode_0201bdac*)zoneLoadTask);
            QueueArrivalEffectTask_ov017_021a65c4(gameResources, isFieldStop, 0);
        }
    }
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}

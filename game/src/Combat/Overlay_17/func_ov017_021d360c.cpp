#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Struct_020341e0;
struct Vector3s;
void Vector3fix16Copy(Vector3s*, Vector3s const*);

struct Struct_ov017_021d360c {
    unsigned char eventKind_0_;
    unsigned char diggerObjectIndex_1_;
    unsigned short zoneIdOrObjectIndex_2_;
    unsigned char pitPosition_4_[6];
    unsigned char unknown_a_[6];
};

struct Struct_ov017_021d360c_2 {
    unsigned char kind_0_;
    unsigned char unknown_1_[3];
    struct Struct_ov017_021d360c body_4_;
};

// USA: SendPitfallEvent_ov017_021d360c
extern "C" ARM void SendPitfallEvent_ov017_021d360c(int eventKind, int diggerObjectIndex, int zoneIdOrObjectIndex, int pitPosition) {
    void* packetQueue = func_0202ae24();
    struct Struct_ov017_021d360c_2 packet;
    struct Struct_ov017_021d360c* body = &packet.body_4_;

    if (eventKind != 1) goto sendEvent;
    {
        int isPartyMember = (unsigned int)zoneIdOrObjectIndex <= 3;
        if (isPartyMember) goto sendEvent;
    }
    {
        GameObject* fieldMonster = GameState::GetInstance()->GetMaybeFieldMonsterByIndex(zoneIdOrObjectIndex);
        if (fieldMonster == 0) return;
        unsigned short fieldMonsterId = *(unsigned short*)((char*)fieldMonster + 0x100 + 0x6a);
        zoneIdOrObjectIndex = (unsigned short)(fieldMonsterId + 4);
    }

sendEvent:
    packet.kind_0_ = 0xb6;
    body->eventKind_0_ = (unsigned char)eventKind;
    body->diggerObjectIndex_1_ = (unsigned char)diggerObjectIndex;
    body->zoneIdOrObjectIndex_2_ = (unsigned short)zoneIdOrObjectIndex;
    Vector3fix16Copy((Vector3s*)body->pitPosition_4_, (Vector3s const*)&pitPosition);

    QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
}

#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Vector.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_020340d4;
struct Struct_020340c4;
struct Struct_020340b4;
struct Struct_0203402c;

extern "C" void* func_0202ae18(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" void SendPitfallEvent_ov017_021d360c(int eventKind, int diggerObjectIndex, int zoneIdOrObjectIndex, Vector3s pitPosition);

struct Struct_ov017_021c2380 {
    unsigned short zoneId_0_;
    Vector3s position_2_;
};

extern "C" Struct_ov017_021c2380* GetPitfallZoneIdAndPosition_020120a0(char* gameState, unsigned int diggerObjectIndex);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" int func_020340d4(Struct_020340d4* arg0);
extern "C" void func_020340c4(Struct_020340c4* arg0);
extern "C" void func_020340b4(Struct_020340b4* arg0);
extern "C" int IsInPitfall_0203402c(Struct_0203402c* gameObject);
extern "C" void func_02034044(unsigned char* arg0, int arg1);
extern "C" unsigned char IsOnLadder_02039d7c(char* object);
extern "C" void EnablePlayerControl_020397c0(void* object);

// USA: TryDropObjectIntoPitfall_ov017_021c2380
extern "C" ARM int TryDropObjectIntoPitfall_ov017_021c2380(int diggerObjectIndex, int objectIndex) {
    GameState* gameState = GameState::GetInstance();
    void* wireless = func_0202ae18();
    Struct_ov017_021c2380* pit = GetPitfallZoneIdAndPosition_020120a0((char*)gameState, diggerObjectIndex);
    if (pit == NULL) {
        return 0;
    }
    if (pit->zoneId_0_ == 0) {
        return 0;
    }

    GameObject* object = gameState->GetMaybeWanderingMonsterByIndex(objectIndex);
    GameObject* partyMember = gameState->GetPartyMemberByIndex(objectIndex);
    if (object == NULL) {
        return 0;
    }

    int hasNotLeftOwnPit = 0;
    if (diggerObjectIndex == GetProtagonistObjectIndex_020100a8(gameState) && func_020340d4((Struct_020340d4*)object)) {
        hasNotLeftOwnPit = func_020340d4((Struct_020340d4*)object);
        func_020340c4((Struct_020340c4*)object);
    }
    if (IsInPitfall_0203402c((Struct_0203402c*)object)) {
        return 0;
    }
    if (partyMember != NULL && IsOnLadder_02039d7c((char*)partyMember)) {
        return 0;
    }
    if (pit->zoneId_0_ != object->obj3D_.GetField06()) {
        return 0;
    }

    Vector3fix pitPosition;
    pitPosition.x = pit->position_2_.x << 4;
    pitPosition.y = pit->position_2_.y << 4;
    pitPosition.z = pit->position_2_.z << 4;
    Vector3fix objectPosition = object->obj3D_.position_;
    if (fix32abs(pitPosition.x - objectPosition.x) > 0x800) {
        return 0;
    }
    if (fix32abs(pitPosition.y - objectPosition.y) > 0x800) {
        return 0;
    }
    if (fix32abs(pitPosition.z - objectPosition.z) > 0x800) {
        return 0;
    }
    if (Vector3fix_Distance(&pitPosition, &objectPosition) > 0x800) {
        return 0;
    }
    if (hasNotLeftOwnPit) {
        func_020340b4((Struct_020340b4*)object);
        return 0;
    }

    if (IsNotLocalWirelessGuest_0202c508(wireless)) {
        func_02034044((unsigned char*)object, 5000);
        if (partyMember != NULL) {
            EnablePlayerControl_020397c0(partyMember);
        }
    }
    Vector3s zeroPosition = {0};
    SendPitfallEvent_ov017_021d360c(1, (unsigned char)diggerObjectIndex, (unsigned short)objectIndex, zeroPosition);
    pit->zoneId_0_ = 0;
    return 1;
}

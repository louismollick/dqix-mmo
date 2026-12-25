#if defined(jpn)
enum { Enum_ov017_021c3e18_32608 = 0x7c8c };
#else
enum { Enum_ov017_021c3e18_32608 = 0x7f60 };
#endif

#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_ov017_021b8468 func_ov017_021b8978
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_ov017_021c3e18 {
    int unknown_0_;
    int unknown_4_;
    int unknown_8_;
};

struct Struct_ov017_021c3e18_2 {
    unsigned char unknown_0_[0xf78];
    unsigned char memberObjectIndices_f78_[4];
    unsigned char memberCount_f7c_;
};

struct Struct_ov017_021c3e18_3 {
    unsigned char unknown_0_[3];
    unsigned char isRunning_3_;
};

extern "C" unsigned short* GetZone3D_02012fe4(void);
extern "C" void* func_0202ae18(void);
extern "C" unsigned char GetOwnPartyLeaderObjectIndex_020100b0(GameState* gameState);
extern "C" void func_ov017_021c3f68(struct Struct_ov017_021c3e18* arg0, int arg1, int arg2, int arg3);
extern "C" void* func_ov017_021b8468(void* arg0);
extern "C" void* func_ov000_021677d8(void* arg0, int arg1);
extern "C" void SendPartyMemberPosition_ov017_021d2ad0(short, int, int, int, unsigned char);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);

// USA: SendPartyPositions_ov017_021c3e18
extern "C" ARM void SendPartyPositions_ov017_021c3e18(unsigned char isMoveInstant) {
    unsigned short* zone = GetZone3D_02012fe4();
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    Struct_ov017_021c3e18_2* party = (Struct_ov017_021c3e18_2*)GetParty_02010828(gameState);
    Struct_ov017_021c3e18_3* battleManager = (Struct_ov017_021c3e18_3*)gameResources->unknown_ptr_3718;
    void* wireless = func_0202ae18();
    unsigned char ownLeaderObjectIndex = GetOwnPartyLeaderObjectIndex_020100b0(gameState);
    for (int i = 0; i < party->memberCount_f7c_; i++) {
        unsigned char memberObjectIndex = party->memberObjectIndices_f78_[i];
        if (memberObjectIndex == ownLeaderObjectIndex) {
            continue;
        }
        GameObject* member = gameState->GetPartyMemberByIndex(memberObjectIndex);
        if (member == NULL) {
            continue;
        }
        Vector3i position = member->obj3D_.position_;
        if (*zone == 10000) {
            func_ov017_021c3f68((Struct_ov017_021c3e18*)&position, 0xff000, 0, 0xff000);
        }
        if (battleManager->isRunning_3_ != 0) {
            void* battleScene = func_ov017_021b8468(battleManager);
            if (battleScene != NULL) {
                position = *(Vector3i*)func_ov000_021677d8(battleScene, memberObjectIndex);
            }
        }
        SendPartyMemberPosition_ov017_021d2ad0(member->obj3D_.unknown_4_, position.x, position.y, position.z, isMoveInstant);
    }
    if (IsNotLocalWirelessGuest_0202c508(wireless)) {
        Vector3i companionPosition = *(Vector3i*)((char*)gameState + Enum_ov017_021c3e18_32608);
        SendPartyMemberPosition_ov017_021d2ad0(0xce, companionPosition.x, companionPosition.y, companionPosition.z, isMoveInstant);
    }
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}

#include <globaldefs.h>
#include "Combat/ActorAction.h"
#include "GameState/GameState.h"
#include "World/Object3D.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif


struct ActiveZone_020fdd44;

struct Struct_ov017_0219dac4 {
    Object3D obj3D_0_;
    char unknown_ac_[0xc2 - 0xac];
    unsigned char flags_c2_;
#if defined(jpn)
    char unknown_c3_[0x150 - 0xc3];
#else
    char unknown1_c3_[0x15c - 0xc3];
#endif
    int battleStartZoneId_15c_;
};

extern "C" void _ZN8Object3D10SetField06Et(Object3D* arg0, int arg1);
extern "C" void* func_0202ae18(void);
extern "C" struct ActiveZone_020fdd44* GetActiveZones_02027ca4(void);
extern "C" unsigned short* GetZone3D_02012fe4(void);
extern "C" void* func_0205ec34(void);
extern "C" int func_02053ed0(void* arg0);
extern "C" GameObject* GetCompanionByIndex_0200ff58(GameState* gameState, int index);
extern "C" int GetLeaderObjectIndex_020546a8(void* companion);
extern "C" void ReviveMembersOnZoneEntry_ov017_0219cdc0(unsigned short zoneId, int isOwnParty, signed char memberIndex);
extern "C" void ClearPitfallTime_0203409c(unsigned char* gameObject);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" void RequestGuestReloadCheck_ov017_021a01bc(unsigned char* gameResources);
extern "C" void SendDayTimer_ov017_021cdaa0(void);

// USA: MoveMemberToZone_ov017_0219dac4
extern "C" ARM void MoveMemberToZone_ov017_0219dac4(unsigned char* gameResources, int memberIndex, int zoneId) {
    GameState* gameState = GameState::GetInstance();
    void* wireless = func_0202ae18();
    GetActiveZones_02027ca4();
    unsigned short* zone = GetZone3D_02012fe4();
    Struct_ov017_0219dac4* member = (Struct_ov017_0219dac4*)gameState->GetPartyMemberByIndex(memberIndex);
    func_0205ec34();
    if (member == NULL) {
        return;
    }

    unsigned short previousZoneId = member->obj3D_0_.GetField06();
    if (zoneId == 10000) {
        zoneId = 5900;
    } else if (zoneId == 10100) {
        zoneId = 6401;
    }

    if (member->battleStartZoneId_15c_ != -1 && func_02053ed0(member) != 3) {
        member->battleStartZoneId_15c_ = zoneId;
        for (int i = 0; i < 4; i++) {
            Struct_ov017_0219dac4* battleCompanion = (Struct_ov017_0219dac4*)GetCompanionByIndex_0200ff58(gameState, i);
            if (battleCompanion != NULL && memberIndex == GetLeaderObjectIndex_020546a8(battleCompanion)) {
                battleCompanion->battleStartZoneId_15c_ = zoneId;
            }
        }
    }

    _ZN8Object3D10SetField06Et(&member->obj3D_0_, zoneId);
    ReviveMembersOnZoneEntry_ov017_0219cdc0(zoneId, 0, memberIndex);
    member->obj3D_0_.SetInheritedAlpha(31);
    member->flags_c2_ &= ~0x40;
    ClearPitfallTime_0203409c((unsigned char*)member);
    ResetLadderAction_02038508(GetLadderAction_020399a8(member));

    for (int i = 0; i < 4; i++) {
        Struct_ov017_0219dac4* companion = (Struct_ov017_0219dac4*)GetCompanionByIndex_0200ff58(gameState, i);
        if (companion != NULL && memberIndex == GetLeaderObjectIndex_020546a8(companion)) {
            _ZN8Object3D10SetField06Et(&companion->obj3D_0_, zoneId);
            companion->flags_c2_ &= ~0x40;
        }
    }

    if (IsLocalWirelessGuest_0202c540(wireless) && memberIndex == 0 && zoneId == *zone && previousZoneId != zoneId) {
        RequestGuestReloadCheck_ov017_021a01bc(gameResources);
    }
    if (zoneId == *zone && IsNotLocalWirelessGuest_0202c508(wireless)) {
        SendDayTimer_ov017_021cdaa0();
    }
}

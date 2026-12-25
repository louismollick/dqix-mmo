#include <globaldefs.h>
#include "GameState/GameState.h"
#include "NitroSDK/Matrix.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_02039d84;
struct Struct_02033834;
struct Struct_ov017_021bd704 {
    unsigned char unknown_0_[5];
    unsigned char hasPosition_5_;
    unsigned char unknown_6_[4];
    unsigned short eventId_a_;
    unsigned char unknown_c_[0x44 - 0xc];
    unsigned short flags_44_;
    unsigned short unknown_46_;
    Vector3fix position_48_;
    short facing_54_;
};
struct Struct_ov017_021bd704_2 {
    unsigned char unknown_0_[0xf78];
    unsigned char memberObjectIndices_f78_[4];
    unsigned char memberCount_f7c_;
};
extern "C" void* func_0202ae18();
extern "C" unsigned char GetOwnPartyLeaderObjectIndex_020100b0(GameState*);
extern "C" int IsNotLocalWirelessGuest_0202c508(void*);
extern "C" void SetFadeInOnMove_02039d48(unsigned char*);
int fix32sin(int);
int fix32cos(int);
extern "C" unsigned char IsOnLadder_02039d7c(char*);
extern "C" void StopLadderAction_02039d84(Struct_02039d84*);
extern "C" void SendStopLadderAction_ov017_021d440c(int);
extern "C" void SetFacingInstantly_02033874(Struct_02033834*, int);
extern "C" void ResetFollowTrail_02039d24(unsigned char*);
extern "C" void SendPartyPositions_ov017_021c3e18(int);

// USA: PlacePartyAfterEvent_ov017_021bd704
extern "C" ARM void PlacePartyAfterEvent_ov017_021bd704(Struct_ov017_021bd704* eventEntry) {
    GameState* gameState = GameState::GetInstance();
    void* wireless = func_0202ae18();
    int isPartyRegrouped = (eventEntry->flags_44_ & 0x40) != 0;
    int isFormationSkipped = (eventEntry->flags_44_ & 0x1000) != 0 && eventEntry->hasPosition_5_ != 0;
    if (eventEntry->hasPosition_5_ == 0 && !isPartyRegrouped && !isFormationSkipped) return;
    Vector3fix position = eventEntry->position_48_;
    int facing = eventEntry->facing_54_;
    if (eventEntry->hasPosition_5_ == 0 && isPartyRegrouped) {
        position = gameState->GetUnknownGameObject()->obj3D_.position_;
        facing = gameState->GetUnknownGameObject()->obj3D_.rotation_.y;
    }
    Struct_ov017_021bd704_2* party = (Struct_ov017_021bd704_2*)GetParty_02010828(gameState);
    if (party != 0) {
        for (int i = 0; i < party->memberCount_f7c_; i++) {
            int memberIndex = party->memberObjectIndices_f78_[i];
            GameObject* member = gameState->GetPartyMemberByIndex(memberIndex);
            if (member == 0) continue;
            if (IsNotLocalWirelessGuest_0202c508(wireless)) {
                int memberObjectIndex = member->obj3D_.unknown_4_;
                if (memberObjectIndex != GetOwnPartyLeaderObjectIndex_020100b0(gameState) && isPartyRegrouped) {
                    member->obj3D_.SetInheritedAlpha(0);
                    SetFadeInOnMove_02039d48((unsigned char*)member);
                }
            } else if (eventEntry->hasPosition_5_ && !isFormationSkipped) {
                if (memberIndex == 1) {
                    int sideOffset = FIX32_MULTIPLY(fix32sin(facing), 0x800);
                    int backOffset = FIX32_MULTIPLY(fix32cos(facing), -0x1333);
                    position.z += backOffset - sideOffset;
                    sideOffset = FIX32_MULTIPLY(fix32cos(facing), 0x800);
                    backOffset = FIX32_MULTIPLY(fix32sin(facing), -0x1333);
                    position.x += backOffset + sideOffset;
                } else if (memberIndex == 2) {
                    int oppositeSideOffset = FIX32_MULTIPLY(fix32sin(facing), -0x800);
                    int fartherBackOffset = FIX32_MULTIPLY(fix32cos(facing), -0x1800);
                    position.z += fartherBackOffset - oppositeSideOffset;
                    oppositeSideOffset = FIX32_MULTIPLY(fix32cos(facing), -0x800);
                    fartherBackOffset = FIX32_MULTIPLY(fix32sin(facing), -0x1800);
                    position.x += fartherBackOffset + oppositeSideOffset;
                } else if (memberIndex == 3) {
                    int rearOffsetZ = FIX32_MULTIPLY(fix32cos(facing), -0x1ccc);
                    position.z += rearOffsetZ;
                    int rearOffsetX = FIX32_MULTIPLY(fix32sin(facing), -0x1ccc);
                    position.x += rearOffsetX;
                }
            }
            if (eventEntry->eventId_a_ != 8100 && IsOnLadder_02039d7c((char*)member)) {
                StopLadderAction_02039d84((Struct_02039d84*)member);
                SendStopLadderAction_ov017_021d440c(-1);
            }
            member->obj3D_.position_ = position;
            SetFacingInstantly_02033874((Struct_02033834*)member, facing);
            member->obj3D_.EnableFlag(0x4000000);
            ResetFollowTrail_02039d24((unsigned char*)member);
        }
    }
    if (IsNotLocalWirelessGuest_0202c508(wireless)) SendPartyPositions_ov017_021c3e18(0);
}

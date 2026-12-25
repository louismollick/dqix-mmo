#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct LocalWireless_0202b2f0;

struct Struct_020dc920 {
    unsigned char unknown_0_0_ : 5;
    unsigned char isInBattle_0_5_ : 1;
    unsigned char unknown_0_6_ : 2;
};

extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" int func_0202be08(struct LocalWireless_0202b2f0* arg0, int arg1);
extern "C" int func_0202be70(struct LocalWireless_0202b2f0* arg0, int arg1);
extern "C" int func_0202bed8(struct LocalWireless_0202b2f0* arg0, int arg1);
extern "C" char* GetCompanionByIndex_0200ff58(GameState* gameState, int index);
extern "C" int GetLeaderObjectIndex_020546a8(void* companion);

// USA: IsPartyMemberReachable_020dc920
extern "C" ARM int IsPartyMemberReachable_020dc920(int memberIndex, int isWirelessStatusChecked, int isPairedZoneAllowed, int isBenediction) {
    GameState* gameState = GameState::GetInstance();
    GameObject* protagonist = gameState->GetProtagonist();
    struct LocalWireless_0202b2f0* wireless = (struct LocalWireless_0202b2f0*)func_0202ae18();
    if (protagonist != NULL) {
        GameObject* partyMember = gameState->GetPartyMemberByIndex(memberIndex);
        if (partyMember != NULL) {
            if (IsLocalWirelessOn_0202b7d8((int*)wireless) && isBenediction) {
                int playerObjectIndex = memberIndex;
                if (partyMember->obj3D_.unknown_0_ & 0x1000)
                    playerObjectIndex = 0;
                if (playerObjectIndex != GetProtagonistObjectIndex_020100a8(gameState)) {
                    if (!func_0202be70(wireless, playerObjectIndex))
                        return 0;
                }
            }
            if (isWirelessStatusChecked != 0 && memberIndex != GetProtagonistObjectIndex_020100a8(gameState)) {
                if (func_0202be08(wireless, memberIndex))
                    return 0;
                char* companion = GetCompanionByIndex_0200ff58(gameState, memberIndex);
                if (companion != NULL) {
                    int leaderObjectIndex = GetLeaderObjectIndex_020546a8(companion);
                    if (func_0202be08(wireless, leaderObjectIndex)) {
                        if (leaderObjectIndex != GetProtagonistObjectIndex_020100a8(gameState))
                            return 0;
                    }
                }
                if (func_0202bed8(wireless, memberIndex))
                    return 0;
                companion = GetCompanionByIndex_0200ff58(gameState, memberIndex);
                if (companion != NULL) {
                    int leaderObjectIndex = GetLeaderObjectIndex_020546a8(companion);
                    if (func_0202bed8(wireless, leaderObjectIndex)) {
                        if (leaderObjectIndex != GetProtagonistObjectIndex_020100a8(gameState))
                            return 0;
                    }
                }
            }
            int isSameZone = 0;
            if (protagonist->obj3D_.GetField06() == partyMember->obj3D_.GetField06()) {
                isSameZone = 1;
            } else if (isPairedZoneAllowed != 0 && ((protagonist->obj3D_.GetField06() == 10000 && partyMember->obj3D_.GetField06() == 5900) ||
                                  (protagonist->obj3D_.GetField06() == 5900 && partyMember->obj3D_.GetField06() == 10000))) {
                isSameZone = 1;
            } else if (isPairedZoneAllowed != 0 && ((protagonist->obj3D_.GetField06() == 10100 && partyMember->obj3D_.GetField06() == 6401) ||
                                  (protagonist->obj3D_.GetField06() == 6401 && partyMember->obj3D_.GetField06() == 10100))) {
                isSameZone = 1;
            }
            if (isSameZone != 0) {
                if (((struct Struct_020dc920*)((unsigned char*)protagonist + 0xc2))->isInBattle_0_5_)
                    return ((struct Struct_020dc920*)((unsigned char*)partyMember + 0xc2))->isInBattle_0_5_ != 0;
                return ((struct Struct_020dc920*)((unsigned char*)partyMember + 0xc2))->isInBattle_0_5_ == 0;
            }
        }
    }
    return 0;
}

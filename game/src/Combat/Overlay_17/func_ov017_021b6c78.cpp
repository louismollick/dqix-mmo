#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

extern "C" void func_02087628(char* arg0);

extern "C" unsigned char GetOwnPartyOrder_02011494(char* gameState, void* outOwnPartyOrder);

extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);

extern "C" void __clear(void* arg0, int arg1);

extern "C" void* func_02053c6c(unsigned char* arg0);

extern "C" signed char func_ov017_021b6c2c(int arg0, int arg1);

struct Struct_02087510;
extern "C" int func_02087510(Struct_02087510* arg0, char arg1, void* arg2);

#define GetCombatantAtField0x3ac _Z24GetCombatantAtField0x3acP9GameState

struct Struct_02018300_3;
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3* object, int standStill);

// USA: MoveOwnMembersToPattyList_ov017_021b6c78
extern "C" ARM void MoveOwnMembersToPattyList_ov017_021b6c78(void) {
    GameState* gameState = GameState::GetInstance();
    void* party = GetParty_02010828(gameState);
    func_02087628((char*)party);

    if (*((unsigned char*)party + 0xf7c) <= 1) {
        return;
    }

    char ownPartyOrder[4];
    char heldItems[0x10];
    unsigned char memberCount = GetOwnPartyOrder_02011494((char*)gameState, ownPartyOrder);

    for (unsigned char i = 0; i < memberCount; i = (unsigned char)(i + 1)) {
        char memberIndex = ownPartyOrder[i];
        if (memberIndex != GetProtagonistObjectIndex_020100a8(gameState)) {
            __clear(heldItems, 0x10);
            GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
            if (partyMemberBase) {
                unsigned char* memberData = (unsigned char*)func_02053c6c((unsigned char*)partyMemberBase);
                memcpy(heldItems, memberData + 0x54 + 0x400, 0x10);
            }
            signed char pattyMemberId = func_ov017_021b6c2c(memberIndex, 1);
            if (pattyMemberId >= 0) {
                func_02087510((Struct_02087510*)party, pattyMemberId, heldItems);
            }
        }
    }

    GameObject* protagonist = gameState->GetProtagonist();
    if (protagonist) {
        DisablePlayerControl_020397cc((Struct_02018300_3*)protagonist, 1);
    }
}

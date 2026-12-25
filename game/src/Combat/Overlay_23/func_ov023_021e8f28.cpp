#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" unsigned char GetOwnPartyOrder_02011494(char* gameState, void* outOwnPartyOrder);
extern "C" void* __clear(void* arg0, int arg1);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);

// USA: GetScriptPartyMember_ov023_021e8f28
extern "C" ARM GameObject* GetScriptPartyMember_ov023_021e8f28(int memberRef) {
    GameState* gameState = GameState::GetInstance();
    GameObject* member = 0;
    if (memberRef >= 0) {
        int isPartyIndex = (memberRef >= 0) && (memberRef <= 3);
        if (isPartyIndex) {
            member = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberRef);
        }
    } else {
        if (memberRef == -1) {
            int protagonistIndex = GetProtagonistObjectIndex_020100a8(gameState);
            member = GetPartyMemberBaseByIndex_0200ff1c(gameState, protagonistIndex);
        } else {
            unsigned char partyOrder[4];
            __clear(partyOrder, 4);
            unsigned char orderCount = GetOwnPartyOrder_02011494((char*)gameState, partyOrder);
            int orderIndex = -1 - memberRef;
            if (orderIndex < orderCount) {
                member = GetPartyMemberBaseByIndex_0200ff1c(gameState, partyOrder[orderIndex]);
            }
        }
    }
    return member;
}

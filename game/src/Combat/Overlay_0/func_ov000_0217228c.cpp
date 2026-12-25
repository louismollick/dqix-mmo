#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" unsigned char GetPartyOrder_020114ec(char* gameState, void* outPartyOrder);
extern "C" unsigned char GetOwnPartyOrder_02011494(char* gameState, void* outOwnPartyOrder);
extern "C" void __clear(void* arg0, int arg1);
extern "C" void* FindPartyMemberPanel_ov000_02161318(void* battleUI, int memberIndex);
extern "C" int IsPanelShown_ov000_0217f5dc(void* panel);

struct Struct_ov000_0217228c {
    unsigned char unknown_0_[0x6c];
    unsigned char panelOrder_6c_[4];
    signed char partyOrder_70_[4];
    unsigned char unknown_74_[5];
    unsigned char lineUpMemberCount_79_;
};

// USA: RefreshPartyMemberPanelOrder_ov000_0217228c
extern "C" ARM void RefreshPartyMemberPanelOrder_ov000_0217228c(struct Struct_ov000_0217228c* battleUI) {
    GameState* gameState = GameState::GetInstance();
    unsigned char partyOrder[4];
    int memberCount = GetPartyOrder_020114ec((char*)gameState, partyOrder);
    unsigned char isListed[4];
    __clear(isListed, 4);
    for (int i = 0; i < memberCount; i++) {
        battleUI->panelOrder_6c_[i] = partyOrder[i];
        isListed[partyOrder[i]] = 1;
    }
    for (; memberCount < 4; memberCount++) {
        for (int i = 0; i < 4; i++) {
            if (isListed[i] == 0) {
                battleUI->panelOrder_6c_[memberCount] = i;
                isListed[i] = 1;
                break;
            }
        }
    }
#if defined(jpn)
    signed char ownPartyOrder[4];
#else
    unsigned char ownPartyOrder[4];
#endif
    unsigned char lineUpMemberCount = 0;
    int ownMemberCount = GetOwnPartyOrder_02011494((char*)gameState, ownPartyOrder);
    for (int i = 0; i < 4; i++) {
#if defined(jpn)
        if (i < ownMemberCount) {
            battleUI->partyOrder_70_[i] = ownPartyOrder[i];
        } else {
            battleUI->partyOrder_70_[i] = -1;
        }
#else
        battleUI->partyOrder_70_[i] = -1;
        if (i < ownMemberCount) {
            battleUI->partyOrder_70_[i] = ownPartyOrder[i];
        }
#endif
        void* panel = FindPartyMemberPanel_ov000_02161318(battleUI, battleUI->partyOrder_70_[i]);
        if (panel != NULL && IsPanelShown_ov000_0217f5dc(panel) != 0) {
            lineUpMemberCount++;
        }
    }
    battleUI->lineUpMemberCount_79_ = lineUpMemberCount;
}

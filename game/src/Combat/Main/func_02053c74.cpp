#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_020c9be0 func_020cb6ac
#endif

extern "C" void* FindPartyMemberDataByIndex_020108f0(void* gameState, int memberIndex);
extern "C" void* FindFreePartyMemberData_02010954(char* gameState);
extern "C" void AttachPartyMemberData_02053c4c(char* member, char* memberData);
extern "C" void func_020c9be0(void);

// USA: AssignPartyMemberData_02053c74
extern "C" ARM void AssignPartyMemberData_02053c74(char* member, int memberIndex) {
    GameState* gameState = GameState::GetInstance();
    char* memberData = (char*)FindPartyMemberDataByIndex_020108f0(gameState, memberIndex);
    if (!memberData) {
        memberData = (char*)FindFreePartyMemberData_02010954((char*)gameState);
        if (memberData) {
            *(short*)(memberData + 0x568) = memberIndex;
        } else {
            func_020c9be0();
        }
    }
    AttachPartyMemberData_02053c4c(member, memberData);
}

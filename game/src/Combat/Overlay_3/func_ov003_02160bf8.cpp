#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: FindPattyMemberById_ov003_02160bf8
extern "C" ARM void* FindPattyMemberById_ov003_02160bf8(void* unused, int id) {
    signed char* pattyMembers;
    unsigned char* partyCursor;
    unsigned char i;
    if (id < 0) {
        return 0;
    }
    partyCursor = (unsigned char*)GetParty_02010828(GameState::GetInstance());
    pattyMembers = (signed char*)partyCursor + 0xf80;
    partyCursor += 0x2000;
    i = 0;
    while (i < partyCursor[0xc8c]) {
        signed char* pattyMember = pattyMembers + i * 0x23c;
        int pattyMemberId = (*pattyMember << 26) >> 26;
        if (id == pattyMemberId) {
            return pattyMember;
        }
        i = (unsigned char)(i + 1);
    }
    return 0;
}

#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_ov000_0217fb98 { char unknown_0_[0xf78]; unsigned char memberObjectIndex_f78_; };

extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" void* FindPartyMemberPanel_ov000_02161318(void*, unsigned char);
extern "C" int func_ov000_0217f464(void* arg0);

// USA: IsAnyPartyMemberCommandPending_ov000_0217fb98
extern "C" ARM int IsAnyPartyMemberCommandPending_ov000_0217fb98(void* battleUI) {
    int isPending = 0;
    unsigned char* party = (unsigned char*)GetParty_02010828(GameState::GetInstance());
    unsigned char memberCount = party[0xf7c];
    unsigned char i;
    for (i = 0; i < memberCount; i++) {
        struct Struct_ov000_0217fb98* memberEntry = (struct Struct_ov000_0217fb98*)(party + i);
        void* panel = FindPartyMemberPanel_ov000_02161318(battleUI, memberEntry->memberObjectIndex_f78_);
        if (panel != NULL) {
            isPending |= func_ov000_0217f464(panel);
        }
    }
    return isPending;
}

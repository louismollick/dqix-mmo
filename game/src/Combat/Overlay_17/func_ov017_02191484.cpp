#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

struct PartyMember_0205faf4_11;
extern "C" int IsNPCCompanion_02061bd8(struct PartyMember_0205faf4_11* partyMember);
extern "C" void RemovePartyMember_ov017_02190264(void* gameResources, int memberIndex);
extern "C" void ClearGameObjectByIndex_0200fd48(GameState* gameState, int index);
extern "C" void* GetParty_02010828(GameState* gameState);

// USA: RemoveNPCCompanions_ov017_02191484
extern "C" ARM void RemoveNPCCompanions_ov017_02191484(unsigned char* gameResources) {
#if defined(jpn)
 enum {Enum_ov017_02191484_2976=0x980};
#else
 enum {Enum_ov017_02191484_2976=0xba0};
#endif
    GameState* gameState = GameState::GetInstance();
    int fetchedGameResources = ((int)GetGameResources());
    for (int i = 0; i < 4; i++) {
        GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, i);
        if (partyMember) {
            if (IsNPCCompanion_02061bd8((struct PartyMember_0205faf4_11*)partyMember)) {
                RemovePartyMember_ov017_02190264((void*)fetchedGameResources, i);
            }
        }
    }
    ClearGameObjectByIndex_0200fd48(gameState, 0xce);
    unsigned char* party = (unsigned char*)GetParty_02010828(gameState);
    party[0xf7d] = 0;
    unsigned char* companionLoadTask = *(unsigned char**)(gameResources + 0x3000 + Enum_ov017_02191484_2976);
    companionLoadTask[0xb] = 0;
}

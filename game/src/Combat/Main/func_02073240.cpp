#include <globaldefs.h>

#include "GameState/GameState.h"
#include "Resource/GameResources.h"

extern "C" void ApplyPartyMemberPartColors_020730e0(int memberIndex, int partIndex);
extern "C" void TintPartyMemberPalettes_ov017_0218fcf8(int gameResources, int memberIndex, int color);

extern short data_020e8846[];

// USA: RefreshPartyMemberColors_02073240
extern "C" ARM void RefreshPartyMemberColors_02073240(int memberIndex) {
    GameState* gameState = GameState::GetInstance();
    GameObject* partyMember = gameState->GetGameObjectByIndex(memberIndex);
    if (!partyMember) return;

    short partIndex;
    int i = 0;
    while ((partIndex = data_020e8846[i]) >= 0) {
        ApplyPartyMemberPartColors_020730e0(memberIndex, partIndex);
        i++;
    }

    if (*(unsigned short*)((char*)partyMember + 0x9c) == 0) return;

    int gameResources = (int)GetGameResources();
    TintPartyMemberPalettes_ov017_0218fcf8(gameResources, memberIndex, *(unsigned short*)((char*)partyMember + 0x9c));
}

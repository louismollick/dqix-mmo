#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov000_02163928_30524 = 0x792c, Enum_ov000_02163928_30528 = 0x7930 };
#else
enum { Enum_ov000_02163928_30524 = 0x773c, Enum_ov000_02163928_30528 = 0x7740 };
#endif
#include "GameState/GameState.h"

extern char gStartAnimationName_ov000_021838df[];

// USA: UpdateDelayedStartAnimations_ov000_02163928
extern "C" ARM void UpdateDelayedStartAnimations_ov000_02163928(char* battleScene) {
    GameState* gameState = GameState::GetInstance();
    int i;
    for (i = 0; i < 4; i++) {
        signed char partyMemberIndex = *(signed char*)(battleScene + Enum_ov000_02163928_30524 + i);
        if (partyMemberIndex < 0) continue;
        int delay = *(unsigned char*)(battleScene + Enum_ov000_02163928_30528 + i);
        delay--;
        if (delay <= 0) {
            *(signed char*)(battleScene + Enum_ov000_02163928_30524 + i) = -1;
            GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, partyMemberIndex);
            if (partyMember != 0) {
                partyMember->obj3D_.MaybeSetRegularAnimation((char const*)gStartAnimationName_ov000_021838df, 1);
            }
        } else {
            *(unsigned char*)(battleScene + Enum_ov000_02163928_30528 + i) = delay;
        }
    }
}

#include <globaldefs.h>
#include "Combat/CombatantRecovery.h"

// USA: RevivePartyMemberFromCoffin_02053fe4
extern "C" ARM void RevivePartyMemberFromCoffin_02053fe4(GameObject* gameObject, int hp, int isPartyOrderRebuildAllowed) {
    RevivePartyMember_02048150(gameObject, hp, isPartyOrderRebuildAllowed);
    Struct_020236dc_2* partyMember = (Struct_020236dc_2*)gameObject;
    partyMember->memberFlags_18c_ &= ~1U;
}

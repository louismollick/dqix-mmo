#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_020243b8;

// USA: IsMarkerMemberVisible_020243b8
extern "C" ARM int IsMarkerMemberVisible_020243b8(void* subScreenDisplay, int memberIndex) {
    if (memberIndex < 0) {
        return 1;
    }
    GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), memberIndex);
    if (partyMember == NULL) {
        return 1;
    }
    if (((Object3D*)((struct Struct_020243b8*)partyMember))->GetInheritedAlpha() == 0) {
        return 0;
    }
    if (((Object3D*)((unsigned char*)partyMember))->GetAlphaScaleFactor() == 0) {
        return 0;
    }
    return ((Object3D*)((unsigned char*)partyMember))->IsVisible() != 0;
}

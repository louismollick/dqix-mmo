#include <globaldefs.h>
#include "GameState/GameState.h"


// USA: IsAbbeyMemberCursed_ov003_02155f88
extern "C" ARM int IsAbbeyMemberCursed_ov003_02155f88(void* abbey, int memberIndex) {
	GameObject* member = GameState::GetInstance()->GetPartyMemberByIndex(memberIndex);
	int isCursed = 1;
	if (member != NULL) {
		int* statusFlags = *(int**)((char*)member + 0x130);
		isCursed = (*statusFlags & 4) != 0;
	}
	return isCursed;
}

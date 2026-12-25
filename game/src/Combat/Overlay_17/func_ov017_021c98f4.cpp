#include <globaldefs.h>
#include "GameState/GameState.h"

struct PartyMember_02053f7c_3;
extern "C" void SetPartyMemberBattleId_02053f7c(PartyMember_02053f7c_3* member, unsigned short battleId, int isForced);

// USA: ClearPartyBattleId_ov017_021c98f4
extern "C" ARM void ClearPartyBattleId_ov017_021c98f4(int battleId, int isForced) {
#if defined(jpn)
 enum {Enum_ov017_021c98f4_434=0x1a6};
#else
 enum {Enum_ov017_021c98f4_434=0x1b2};
#endif
	GameState* gameState = GameState::GetInstance();
	int i;
	for (i = 0; i < 4; i++) {
		GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(gameState, i);
		if (!member) {
			continue;
		}
		unsigned short memberBattleId = *(unsigned short*)((char*)member + Enum_ov017_021c98f4_434);
		if (battleId != memberBattleId) {
			continue;
		}
		SetPartyMemberBattleId_02053f7c((struct PartyMember_02053f7c_3*)member, 0, isForced);
	}
}

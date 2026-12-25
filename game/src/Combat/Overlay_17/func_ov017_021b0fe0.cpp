#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_ov017_021b8468 func_ov017_021b8978
#endif

#if defined(jpn)
enum { Enum_ov017_021b0fe0_1788 = 0x4ec, Enum_ov017_021b0fe0_1816 = 0x508, Enum_ov017_021b0fe0_1096 = 0x488 };
#else
enum { Enum_ov017_021b0fe0_1788 = 0x6fc, Enum_ov017_021b0fe0_1816 = 0x718, Enum_ov017_021b0fe0_1096 = 0x448 };
#endif

extern "C" void func_ov017_021c45b4(int arg0);
extern "C" void func_ov017_021cc97c(int arg0);
extern "C" void SendObjectPosition_ov017_021cee78(int objectIndex, unsigned char isFacingInstant);
extern "C" void func_ov017_021ce32c(int arg0);

extern "C" void func_ov017_021c41fc(int arg0, int arg1);
extern "C" void SendPartyMemberBodyAppearance_ov017_021c4418(int memberIndex, int recipientIndex);
extern "C" void SendPartyMemberEquippedItems_ov017_021c3fb4(int memberIndex, int requestModelLoad);
extern "C" void func_ov017_021ce704(int arg0);
extern "C" void QueuePartyMemberSeedBonusesPacket_ov017_021cf078(int memberIndex, unsigned char vocation, int recalculateStats);
extern "C" void func_ov017_021cc730(int arg0, int arg1, int arg2, int arg3);
extern "C" void func_ov017_021cca5c(int arg0, int arg1);
extern "C" void func_ov017_021ccb58(int arg0, int arg1);
extern "C" void QueuePartyMemberSkillPointsPackets_ov017_021ccc34(int memberIndex);
extern "C" void func_ov017_021ccdac(int arg0);
extern "C" void func_ov017_021ccfd0(int arg0);
extern "C" void SendPartyMemberHeldItems_ov017_021cff8c(int memberIndex, int isForced);
extern "C" void func_ov017_021d0e00(int arg0);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);
extern "C" void func_ov017_021d25f4(int arg0);
extern "C" void* func_ov017_021b8468(void* arg0);
extern "C" void SendPartyMemberPanelStats_ov000_0217616c(void* panel);

extern "C" void* GetBattleUI_ov000_02160f08(void* battleScene);

struct Party_02048150;
extern "C" int IsInParty_02086ef0(Party_02048150* party, int objectIndex);

struct Queue_02038598_5;
extern "C" int IsTypeInQueue_02046b60(struct Queue_02038598_5* queue, int type);

// USA: SendPartyMemberDetails_ov017_021b0fe0
extern "C" ARM void SendPartyMemberDetails_ov017_021b0fe0(int memberIndex) {
	func_ov017_021c41fc(memberIndex, -1);
	func_ov017_021c45b4(memberIndex);
	SendPartyMemberBodyAppearance_ov017_021c4418(memberIndex, -1);
	SendPartyMemberEquippedItems_ov017_021c3fb4(memberIndex, 0);
	func_ov017_021ce704(memberIndex);

	for (int i = 0; i < 0xd; i++) {
		QueuePartyMemberSeedBonusesPacket_ov017_021cf078(memberIndex, (unsigned char)i, 0);
	}

	func_ov017_021cc730(memberIndex, 1, 1, 1);
	func_ov017_021cc97c(memberIndex);
	func_ov017_021cca5c(memberIndex, 0);
	func_ov017_021cca5c(memberIndex, 1);
	func_ov017_021ccb58(memberIndex, 1);
	func_ov017_021ccb58(memberIndex, 4);
	func_ov017_021ccb58(memberIndex, 7);
	func_ov017_021ccb58(memberIndex, 0xa);
	QueuePartyMemberSkillPointsPackets_ov017_021ccc34(memberIndex);
	func_ov017_021ccdac(memberIndex);
	func_ov017_021ccfd0(memberIndex);
	SendPartyMemberHeldItems_ov017_021cff8c(memberIndex, 1);
	func_ov017_021ce32c(memberIndex);
	SendObjectPosition_ov017_021cee78(memberIndex, 0);
	func_ov017_021d0e00(memberIndex);
	QueuePartyMemberStatusPacket_ov017_021c9e00(memberIndex, 1, 0, 1);
	func_ov017_021d25f4(memberIndex & 0xff);

	if (!IsInParty_02086ef0((Party_02048150*)GetParty_02010828(GameState::GetInstance()), memberIndex)) {
		return;
	}

	int gameResources = ((int)GetGameResources());
	struct Queue_02038598_5* queue = *(struct Queue_02038598_5**)((char*)gameResources + 0x3000 + Enum_ov017_021b0fe0_1788);
	if (!IsTypeInQueue_02046b60(queue, 0xa)) {
		return;
	}

	void* battleManager = *(void**)((char*)gameResources + 0x3000 + Enum_ov017_021b0fe0_1816);
	void* battleScene = func_ov017_021b8468(battleManager);
	void* panel = GetBattleUI_ov000_02160f08(battleScene);

	int isMemberIndexInRange = (memberIndex >= 0 && memberIndex <= 3) ? 1 : 0;

	if (isMemberIndexInRange) {
		for (int i = 0; i < 4; i++) {
			int panelOffset = i * Enum_ov017_021b0fe0_1096;
			int panelMemberIndex = *(int*)((char*)panel + panelOffset + 0x9a4);
			if (memberIndex == panelMemberIndex) {
				panel = (char*)panel + 0x958 + panelOffset;
				goto lookupDone;
			}
		}
	}
	panel = 0;
lookupDone:
	SendPartyMemberPanelStats_ov000_0217616c(panel);
}

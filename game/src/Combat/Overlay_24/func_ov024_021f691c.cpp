#include <globaldefs.h>

extern "C" void* GetBattleScene_ov000_02160130(void);
extern "C" void* GetBattleUI_ov000_02160f08(void* battleScene);
extern "C" void* FindPartyMemberPanel_ov024_021f69b4(char* battleUI, int memberIndex);
extern "C" void* GetPanelItem_ov000_02171b9c(void* panel, int itemIndex);

struct Struct_ov024_021f691c {
	unsigned short actionId_0_;
	signed char itemIndex_2_;
	char unknown_3_;
	float score_4_;
	char unknown_8_[2];
	unsigned char targetGroup_a_;
	unsigned char targetIndex_b_;
};

struct Struct_ov024_021f691c_2 { unsigned short actionId_0_; unsigned char targetIndex_2_; unsigned char targetGroup_3_; };

struct Struct_ov024_021f691c_3 {
	char unknown_0_[0x18];
	short itemId_18_;
	char unknown_1a_[8];
	signed char itemIndex_22_;
	char unknown_23_[9];
	short itemId_2c_;
};

// USA: SetCommandFromRankedAction_ov024_021f691c
extern "C" ARM int SetCommandFromRankedAction_ov024_021f691c(struct Struct_ov024_021f691c* rankedAction, unsigned short* chosenActionId, struct Struct_ov024_021f691c_2* command, int memberIndex) {
	if (rankedAction->score_4_ > 0.0f) {
		unsigned short actionId = rankedAction->actionId_0_;
		if (rankedAction->itemIndex_2_ >= 0) {
			void* battleScene = GetBattleScene_ov000_02160130();
			void* battleUI = GetBattleUI_ov000_02160f08(battleScene);
			struct Struct_ov024_021f691c_3* panel = (struct Struct_ov024_021f691c_3*)FindPartyMemberPanel_ov024_021f69b4((char*)battleUI, memberIndex);
			if (panel) {
				panel->itemIndex_22_ = rankedAction->itemIndex_2_;
				struct Struct_ov024_021f691c_3* panelItem = (struct Struct_ov024_021f691c_3*)GetPanelItem_ov000_02171b9c(panel, rankedAction->itemIndex_2_);
				if (panelItem) {
					panel->itemId_2c_ = panelItem->itemId_18_;
				}
			}
		}
		command->actionId_0_ = actionId;
		*chosenActionId = actionId;
		if (rankedAction->targetGroup_a_ != 0xff) command->targetGroup_3_ = rankedAction->targetGroup_a_;
		if (rankedAction->targetIndex_b_ != 0xff) command->targetIndex_2_ = rankedAction->targetIndex_b_;
		return 1;
	}
	return 0;
}

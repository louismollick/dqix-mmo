#include <globaldefs.h>

struct Struct_ov024_021e9b24_2 {
	unsigned int firstMessageId_0_0_ : 10;
	unsigned int secondMessageId_1_2_ : 10;
	unsigned int thirdMessageId_2_4_ : 10;
	unsigned int unknown_3_6_ : 2;
};

struct Struct_ov024_021e9b24 {
	char unknown_0_[0x20];
	struct Struct_ov024_021e9b24_2 messageIds_20_;
	struct Struct_ov024_021e9b24_2 resultMessageIds_24_;
};

extern "C" unsigned short SelectPartyOrEnemyMessage_ov024_021da644(int combatantIndex, int partyMessageId, int enemyMessageId);

// USA: SelectActionOutcomeMessage_ov024_021e9b24
extern "C" ARM unsigned short SelectActionOutcomeMessage_ov024_021e9b24(void* actionRunner, int targetIndex, struct Struct_ov024_021e9b24* action, int isIneffective) {
	if (isIneffective != 0) {
		return SelectPartyOrEnemyMessage_ov024_021da644(targetIndex, action->resultMessageIds_24_.secondMessageId_1_2_, action->resultMessageIds_24_.thirdMessageId_2_4_);
	} else {
		return SelectPartyOrEnemyMessage_ov024_021da644(targetIndex, action->messageIds_20_.thirdMessageId_2_4_, action->resultMessageIds_24_.firstMessageId_0_0_);
	}
}

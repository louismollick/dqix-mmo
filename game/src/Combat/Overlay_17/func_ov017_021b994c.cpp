#include <globaldefs.h>

struct Struct_02061c04_11 {
	char unknown_0_[0x12c];
	unsigned int npcId_12c_;
	unsigned char isWaitingForReplies_130_;
	unsigned char replyCount_131_;
	unsigned char acceptedReplyCount_132_;
	char unknown_133_[0x136 - 0x133];
	unsigned char isReplyResultHandled_136_;
};

// USA: ResetTalkNPCAndReplies_ov017_021b994c
extern "C" ARM void ResetTalkNPCAndReplies_ov017_021b994c(Struct_02061c04_11* talkTask) {
	talkTask->npcId_12c_ = -1;
	talkTask->isWaitingForReplies_130_ = 0;
	talkTask->replyCount_131_ = 0;
	talkTask->acceptedReplyCount_132_ = 0;
	talkTask->isReplyResultHandled_136_ = 0;
}

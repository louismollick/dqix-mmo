#include <globaldefs.h>

struct Struct_ov017_0218e674 { unsigned char unknown_0_[2]; unsigned char isQueued_2_; unsigned char isRunning_3_; unsigned char unknown_4_[
#if defined(jpn)
0x92
#else
0x96
#endif
]; unsigned char isBattleTransitionQueued_9a_; };

// USA: IsEventTaskActive_ov017_021bd3a4
extern "C" ARM int IsEventTaskActive_ov017_021bd3a4(Struct_ov017_0218e674* eventTask) {
	if (eventTask->isRunning_3_ == 0) {
		if (eventTask->isQueued_2_ == 0 || eventTask->isBattleTransitionQueued_9a_ == 0) {
			goto ret0;
		}
	}
	return 1;
ret0:
	return 0;
}

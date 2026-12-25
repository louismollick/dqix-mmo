#include <globaldefs.h>

struct Struct_ov023_021f2e6c_2 { char unknown_0_[0x64]; int pendingScriptEntry_64_; int runningScriptEntry_68_; };

// USA: IsQuestBattleScriptIdle_ov023_021f3a8c
extern "C" ARM int IsQuestBattleScriptIdle_ov023_021f3a8c(struct Struct_ov023_021f2e6c_2* script) {
	return script->pendingScriptEntry_64_ == -1 && script->runningScriptEntry_68_ == -1;
}

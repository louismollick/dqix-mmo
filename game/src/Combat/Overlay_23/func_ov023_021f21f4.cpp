#include <globaldefs.h>

struct Struct_ov023_021f1868_10 { char unknown_0_[0x60]; int pendingScriptEntry_60_; int runningScriptEntry_64_; };

// USA: IsSelectionScriptIdle_ov023_021f21f4
extern "C" ARM int IsSelectionScriptIdle_ov023_021f21f4(struct Struct_ov023_021f1868_10* script) {
	int hasNoPendingEntry = script->pendingScriptEntry_60_ == -1;
	int hasNoRunningEntry = script->runningScriptEntry_64_ == -1;
	return (hasNoPendingEntry & hasNoRunningEntry) != 0;
}

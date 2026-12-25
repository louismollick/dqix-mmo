#include <globaldefs.h>

// USA: IsSelectionScriptIdle_ov002_02168c00
extern "C" ARM int IsSelectionScriptIdle_ov002_02168c00(unsigned char* script) {
    int hasNoPendingEntry = (*(int*)(script + 0x60) == -1);
    int hasNoRunningEntry = (*(int*)(script + 0x64) == -1);
    return (hasNoPendingEntry & hasNoRunningEntry) != 0;
}

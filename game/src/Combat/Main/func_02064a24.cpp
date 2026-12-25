#include <globaldefs.h>
struct Struct_02064a08;

extern "C" int RunTrigger_020649b0(void*, int, void*);

// USA: RunBattleLostTrigger_02064a24
extern "C" ARM int RunBattleLostTrigger_02064a24(void* flagManager, Struct_02064a08* triggerResult) {
    *(int*)((char*)flagManager + 0x498) = 0;
    return RunTrigger_020649b0(flagManager, 0x10, (void*)triggerResult);
}

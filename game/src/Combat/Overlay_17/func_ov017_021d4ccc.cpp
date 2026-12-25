#include <globaldefs.h>

extern "C" void RunScriptInstructions_ov017_021d4e38(void* scriptVM);

// USA: ResumeScript_ov017_021d4ccc
extern "C" ARM void ResumeScript_ov017_021d4ccc(void* scriptVM) {
	if (*(int*)((char*)scriptVM + 0x38))
		RunScriptInstructions_ov017_021d4e38(scriptVM);
}

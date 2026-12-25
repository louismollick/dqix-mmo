#include <globaldefs.h>

extern "C" void RunScriptInstructions_ov017_021d4e38(void* scriptVM, void* code);

// USA: ResumeScript_ov017_021d4ccc
extern "C" ARM void ResumeScript_ov017_021d4ccc(void* scriptVM) {
	void* code = *(void**)((char*)scriptVM + 0x38);
	if (code)
		RunScriptInstructions_ov017_021d4e38(scriptVM, code);
}

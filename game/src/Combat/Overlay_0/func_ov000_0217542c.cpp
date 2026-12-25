#include <globaldefs.h>

// USA: HasCursorFrame_ov000_0217542c
extern "C" ARM int HasCursorFrame_ov000_0217542c(void* battleUI) {
	return *(int*)((char*)battleUI + 0x118) == 2;
}

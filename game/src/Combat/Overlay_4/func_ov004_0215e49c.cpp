#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

extern "C" void* FindMenuObject_ov004_0215e47c(void* menu, int id);
extern "C" int func_ov023_021f6f10(void);

// USA: SetMenuTextLabelStringId_ov004_0215e49c
extern "C" ARM void SetMenuTextLabelStringId_ov004_0215e49c(void* menu, int id, int stringId) {
	char* label = (char*)FindMenuObject_ov004_0215e47c(menu, id);
	if (label == NULL) {
		return;
	}
	int type = func_ov023_021f6f10();
	if (type == 8) {
		*(short*)(label + 0x38) = stringId;
	}
}

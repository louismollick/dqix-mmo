#include <globaldefs.h>

// USA: SetEquipMenuState_ov023_021e33a0
extern "C" ARM void SetEquipMenuState_ov023_021e33a0(char* equipMenu, signed char state) {
#if defined(jpn)
	*(signed char*)(equipMenu + 0x4e3) = *(signed char*)(equipMenu + 0x400 + 0xe2);
	*(signed char*)(equipMenu + 0x4e2) = state;
#else
	*(signed char*)(equipMenu + 0x4e7) = *(signed char*)(equipMenu + 0x400 + 0xe6);
	*(signed char*)(equipMenu + 0x4e6) = state;
#endif
}

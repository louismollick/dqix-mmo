#include <globaldefs.h>

// USA: SetEquipMenuState_ov023_021e33a0
extern "C" ARM void SetEquipMenuState_ov023_021e33a0(char* equipMenu, signed char state) {
	*(signed char*)(equipMenu + 0x4e7) = *(signed char*)(equipMenu + 0x400 + 0xe6);
	*(signed char*)(equipMenu + 0x4e6) = state;
}

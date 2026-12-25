#include <globaldefs.h>

extern int data_ov017_021d83ec;
extern "C" void CopyKrakPotMenuToVRAM_ov006_02158478(int);

// USA: CopyKrakPotTaskToVRAM_ov017_021b1d04
extern "C" ARM void CopyKrakPotTaskToVRAM_ov017_021b1d04(void*) {
	if (data_ov017_021d83ec != 0) {
		CopyKrakPotMenuToVRAM_ov006_02158478(data_ov017_021d83ec);
	}
}

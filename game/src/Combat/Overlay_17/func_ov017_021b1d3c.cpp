#include <globaldefs.h>

// USA: SetKrakPotTaskIsOpenedFromRecordsMenu_ov017_021b1d3c
extern "C" ARM void SetKrakPotTaskIsOpenedFromRecordsMenu_ov017_021b1d3c(void* task, int isOpenedFromRecordsMenu) {
	((char*)task)[0x49] = isOpenedFromRecordsMenu;
}

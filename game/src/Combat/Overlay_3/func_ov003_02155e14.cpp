#include <globaldefs.h>

// USA: GetVocationItemIds_ov003_02155e14
extern "C" ARM int GetVocationItemIds_ov003_02155e14(int itemIdTable, int vocation) {
	if (vocation <= 0 || vocation >= 0xd) {
		return 0;
	}
	return itemIdTable + (vocation - 1) * 0x10;
}

#include <globaldefs.h>

extern "C" void AddMenuTextLabel_ov004_0216afb0(void* menu, int id, int heapId, int windowId, int stringId, int x, int y, int fontSize, int isEnabled);
extern "C" void PlaceTitleWifiIcon_ov004_0216b390(void* menu, int labelId, int iconYIndex);
extern unsigned char data_ov004_02171034;

// USA: AddTitleMenuLabels_ov004_0216b498
extern "C" ARM void AddTitleMenuLabels_ov004_0216b498(void* menu, int layout, int iconYIndex) {
	int isEnabled = 1;
	switch (layout) {
	case 0:
		AddMenuTextLabel_ov004_0216afb0(menu, 0x32, 1, 0xd2, 0x23, 0xc, 6, 0xa, isEnabled);
		AddMenuTextLabel_ov004_0216afb0(menu, 0x33, 1, 0xd2, 0x35, 0xc, 0x13, 0xa, 1);
		AddMenuTextLabel_ov004_0216afb0(menu, 0x34, 1, 0xd2, 0x3c, 0xc, 0x20, 0xa, 1);
		break;
	case 1:
		if (iconYIndex == 0) {
			if (((unsigned char*)&data_ov004_02171034)[3] == 5) isEnabled = 0;
			AddMenuTextLabel_ov004_0216afb0(menu, 0x32, 1, 0xd2, 2, 0xc, 6, 0xa, isEnabled);
			AddMenuTextLabel_ov004_0216afb0(menu, 0x33, 1, 0xd2, 3, 0xc, 0x13, 0xa, 1);
			AddMenuTextLabel_ov004_0216afb0(menu, 0x34, 1, 0xd2, 0x3c, 0xc, 0x20, 0xa, 1);
			PlaceTitleWifiIcon_ov004_0216b390(menu, 0x34, iconYIndex);
		} else {
			if (((unsigned char*)&data_ov004_02171034)[3] == 5) isEnabled = 0;
			AddMenuTextLabel_ov004_0216afb0(menu, 0x32, 1, 0xd2, 2, 0xc, 6, 0xa, isEnabled);
			AddMenuTextLabel_ov004_0216afb0(menu, 0x33, 1, 0xd2, 3, 0xc, 0x13, 0xa, 1);
			AddMenuTextLabel_ov004_0216afb0(menu, 0x34, 1, 0xd2, 0x3c, 0xc, 0x20, 0xa, 1);
			PlaceTitleWifiIcon_ov004_0216b390(menu, 0x34, iconYIndex);
		}
		break;
	case 2:
		AddMenuTextLabel_ov004_0216afb0(menu, 0x32, 1, 0xd2, isEnabled, 0xc, 8, 0xa, isEnabled);
		AddMenuTextLabel_ov004_0216afb0(menu, 0x33, 1, 0xd2, 0x3c, 0xc, 0x16, 0xa, 1);
		PlaceTitleWifiIcon_ov004_0216b390(menu, 0x33, 3);
		break;
	case 3:
		AddMenuTextLabel_ov004_0216afb0(menu, 0x32, 1, 0xd2, 2, 0xc, 7, 0xa, isEnabled);
		break;
	}
}

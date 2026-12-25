#include <globaldefs.h>

// USA: GetAppearancePartItemIds_ov023_021e5fdc
extern "C" ARM void GetAppearancePartItemIds_ov023_021e5fdc(void *memberIndex, short *partItemIds, short *appearance) {
	partItemIds[0] = appearance[0];
	partItemIds[1] = appearance[1];
	partItemIds[2] = appearance[2];
	partItemIds[3] = appearance[3];
	partItemIds[4] = appearance[3];
	partItemIds[5] = appearance[4];
	partItemIds[6] = appearance[5];
	partItemIds[7] = appearance[6];
	partItemIds[8] = appearance[7];
	partItemIds[9] = appearance[8];
	if (partItemIds[0] < 0) partItemIds[0] = 0x3e8;
	if (partItemIds[6] < 0) partItemIds[6] = 0x3e2;
	if (partItemIds[1] < 0) partItemIds[1] = 0x1f41;
	if (partItemIds[5] < 0) {
		partItemIds[5] = appearance[0xb];
		if (partItemIds[5] < 0) partItemIds[5] = 0x1f4a;
	}
}

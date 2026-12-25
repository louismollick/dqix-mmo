#define R(j,u) (u)
#include <globaldefs.h>

extern "C" void RequestItemInfoPanelItem_ov023_021dcba4(void* panel, int itemId);
extern "C" void SetItemInfoPanelItem_ov023_021dcae0(void* panel, int itemId);

// USA: ShowSelectedEquipItemInfo_ov005_021551fc
extern "C" ARM void ShowSelectedEquipItemInfo_ov005_021551fc(char* equipMenuUI, int memberIndex, int isRestart) {
	signed char selectedCell = *(signed char*)(equipMenuUI + 0x3d00 + R(0x33,0xbb));
	short itemId = *(short*)(equipMenuUI + selectedCell * 0x1c + 0x2d00 + R(0x8,0x90));
	*(unsigned char*)(equipMenuUI + 0x1000 + R(0x936,0x9be)) = memberIndex;
	unsigned short* panelFlags = (unsigned short*)(equipMenuUI + 0x1900 + R(0x30,0xb8));
	*panelFlags = *panelFlags | 0x80;
	if (isRestart != 0) {
		RequestItemInfoPanelItem_ov023_021dcba4(equipMenuUI + R(0x1240,0x1244), itemId);
	} else {
		SetItemInfoPanelItem_ov023_021dcae0(equipMenuUI + R(0x1240,0x1244), itemId);
	}
}

#if defined(jpn)
#define R(j,u) (j)
#define func_ov012_02189d68 func_ov012_0218a804
#define data_ov009_0218ac04 data_ov009_0218bb6c
#define data_ov013_02187d94 data_ov013_02188cd0
#define func_ov012_0218432c func_ov012_021853a0
#define func_ov012_0218adac func_ov012_0218bba0
#else
#define R(j,u) (u)
#endif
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

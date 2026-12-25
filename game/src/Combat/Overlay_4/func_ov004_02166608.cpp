#include <globaldefs.h>

extern "C" void SetMenuTextLabelStringId_ov023_021f645c(void* menu, int id, unsigned short stringId, int colorIndex);
extern "C" int func_ov023_021f6680(void* arg0, int arg1);

struct Struct_ov004_02166608 {
	char unknown_0_[0x50];
	unsigned char unknown_50_0_ : 6;
	unsigned char isExtraQuestList_50_6_ : 1;
	unsigned char isSortedByStatus_50_7_ : 1;
};
extern struct Struct_ov004_02166608* gQuestList_ov004_0217101c;

#if defined(jpn)
enum { Enum_ov004_02166608_0 = 1 };
#else
enum { Enum_ov004_02166608_0 = 0 };
#endif

// USA: RefreshQuestListModeLabels_ov004_02166608
extern "C" ARM void RefreshQuestListModeLabels_ov004_02166608(void* menu) {
	struct Struct_ov004_02166608* questList = (&gQuestList_ov004_0217101c)[Enum_ov004_02166608_0];
	SetMenuTextLabelStringId_ov023_021f645c(menu, 0xaa, questList->isExtraQuestList_50_6_ + 1, 0xf);
	func_ov023_021f6680(menu, 0x15);
	SetMenuTextLabelStringId_ov023_021f645c(menu, 0xa0, questList->isSortedByStatus_50_7_ + 3, 0xf);
	func_ov023_021f6680(menu, 0x16);
}

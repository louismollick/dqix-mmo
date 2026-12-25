#include <globaldefs.h>

struct Struct_ov014_021874f8 {
	struct Struct_ov014_021874f8* pNextItem_0_;
};

struct Struct_ov014_02186bc8_3 {
	char unknown_0_[0xb8];
	struct Struct_ov014_021874f8* pFirstListItem_b8_;
};

// USA: CountDefeatedMonsterListItems_ov014_021874f8
extern "C" ARM short CountDefeatedMonsterListItems_ov014_021874f8(struct Struct_ov014_02186bc8_3* defeatedMonsterList) {
	struct Struct_ov014_021874f8* listItem = defeatedMonsterList->pFirstListItem_b8_;
	short itemCount = 0;
	while (listItem) {
		itemCount++;
		listItem = listItem->pNextItem_0_;
	}
	return itemCount;
}

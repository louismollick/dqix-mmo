#include <globaldefs.h>

struct ItemSortList_ov002_0215505c_2 {
	unsigned int unknown_0_;
	unsigned int pEntries_4_;
	unsigned short entryCount_8_;
	unsigned short capacity_a_;
};

// USA: ClearItemSortList_ov023_021e1318
extern "C" ARM void ClearItemSortList_ov023_021e1318(struct ItemSortList_ov002_0215505c_2 *sortList) {
	sortList->unknown_0_ = 0;
	sortList->pEntries_4_ = 0;
	sortList->entryCount_8_ = 0;
	sortList->capacity_a_ = 0;
}

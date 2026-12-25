#include <globaldefs.h>

struct Struct_ov004_021546c0 {
	short category_0_;
	short subcategory_2_;
	unsigned char totalCount_4_;
	unsigned char collectedCount_5_;
};

// USA: GetWardrobeCompletionCounts_ov004_021546c0
extern "C" ARM void GetWardrobeCompletionCounts_ov004_021546c0(Struct_ov004_021546c0* categoryEntries, int category, int subcategory, unsigned char* totalCount, unsigned char* collectedCount) {
	unsigned char i;
	for (i = 0; i < 20; i++) {
		Struct_ov004_021546c0* entry = &categoryEntries[i];
		short entryCategory = entry->category_0_;
		if (entryCategory == category && entry->subcategory_2_ == subcategory) {
			*totalCount = entry->totalCount_4_;
			*collectedCount = entry->collectedCount_5_;
			return;
		}
	}
}

#include <globaldefs.h>
#include "std_library_functions.h"

struct Struct_ov023_021f222c_2 {
	unsigned int id_0_0_ : 9;
	unsigned int maleNameSortIndex_1_1_ : 9;
	unsigned int femaleNameSortIndex_2_2_ : 9;
	unsigned int category_3_3_ : 3;
	unsigned int plateType_3_6_ : 2;
};

union Struct_ov023_021f222c {
	struct Struct_ov023_021f222c_2 unknown_0_;
	unsigned int unknown1_0_;
};

struct Struct_ov023_021f1868_11 {
	union Struct_ov023_021f222c unknown_0_;
	void *pText_4_;
	int pNext_8_;
	char name_c_[0x38];
#if defined(jpn)
	char textBuffer_44_[0x118];
#else
	char textBuffer_44_[0x200];
#endif
};

// USA: InitAccoladeEntry_ov023_021f222c
extern "C" ARM void InitAccoladeEntry_ov023_021f222c(struct Struct_ov023_021f1868_11 *entry) {
	entry->unknown_0_.unknown_0_.id_0_0_ = 0;
	entry->unknown_0_.unknown_0_.maleNameSortIndex_1_1_ = 0;
	entry->unknown_0_.unknown_0_.femaleNameSortIndex_2_2_ = 0;
	entry->unknown_0_.unknown_0_.category_3_3_ = 0;
	entry->unknown_0_.unknown_0_.plateType_3_6_ = 0;
	entry->pText_4_ = 0;
	entry->pNext_8_ = 0;
	memset(entry->name_c_, 0, sizeof(entry->name_c_));
	memset(entry->textBuffer_44_, 0, sizeof(entry->textBuffer_44_));
	entry->pText_4_ = entry->textBuffer_44_;
}

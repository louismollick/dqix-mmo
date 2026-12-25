#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"

struct Struct_ov016_0218e020 {
	unsigned int unknown_0_[6]; // 0x0..0x17
	struct Struct_ov016_0218e020* pNext_18_; // 0x18
};

struct Struct_ov016_0218de60 {
	struct Struct_ov016_0218e020* pFirstEntry_0_; // 0x0
	unsigned int entryCount_4_;             // 0x4
	SafeAllocator* pAllocator_8_;       // 0x8
};

// USA: AppendMovieEntry_ov016_0218e020
extern "C" ARM void AppendMovieEntry_ov016_0218e020(Struct_ov016_0218de60* list, void* entry) {
	if (list->pAllocator_8_ == NULL)
		return;
	struct Struct_ov016_0218e020* newEntry = (struct Struct_ov016_0218e020*)list->pAllocator_8_->Allocate(0x1c);
	if (newEntry == NULL)
		return;
	memcpy(newEntry, entry, 0x1c);
	newEntry->pNext_18_ = NULL;
	{
		struct Struct_ov016_0218e020* lastEntry = list->pFirstEntry_0_;
		struct Struct_ov016_0218e020* nextEntry;
		if (lastEntry == NULL)
			goto setHead;
		goto testFirst;
	advance:
		lastEntry = nextEntry;
	testFirst:
		nextEntry = lastEntry->pNext_18_;
		if (nextEntry != NULL)
			goto advance;
		lastEntry->pNext_18_ = newEntry;
		goto after;
	setHead:
		list->pFirstEntry_0_ = newEntry;
	after:
		;
	}
	list->entryCount_4_++;
}

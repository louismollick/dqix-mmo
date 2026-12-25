#include <globaldefs.h>

struct Struct_ov016_0218b5c4_5 {
	char unknown_0_[0x18];
	Struct_ov016_0218b5c4_5* pNext_18_;
};

// USA: GetMovieEntryByIndex_ov016_0218e14c
extern "C" ARM void* GetMovieEntryByIndex_ov016_0218e14c(Struct_ov016_0218b5c4_5** list, int index) {
	Struct_ov016_0218b5c4_5* entry = *list;
	while (index > 0) {
		if (entry == NULL) return NULL;
		entry = entry->pNext_18_;
		index--;
	}
	return entry;
}

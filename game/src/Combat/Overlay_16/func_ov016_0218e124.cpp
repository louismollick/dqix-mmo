#include <globaldefs.h>

struct Struct_ov016_0218b5c4_6 {
	unsigned short id_0_;
	char unknown_2_[0x18 - 2];
	Struct_ov016_0218b5c4_6* pNext_18_;
};

// USA: FindMovieEntryById_ov016_0218e124
extern "C" ARM void* FindMovieEntryById_ov016_0218e124(Struct_ov016_0218b5c4_6** list, int id) {
	Struct_ov016_0218b5c4_6* entry = *list;
	while (entry) {
		if (entry->id_0_ == id) return entry;
		entry = entry->pNext_18_;
	}
	return NULL;
}

#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"

#if defined(jpn)
enum { Enum_ov004_0215502c_20 = 19 };
#else
enum { Enum_ov004_0215502c_20 = 20 };
#endif

struct WardrobeMenuCallbacks_ov004_0216fa8c {
	unsigned int unknown_0_[Enum_ov004_0215502c_20];
};

extern WardrobeMenuCallbacks_ov004_0216fa8c gWardrobeMenuCallbacks_ov004_0216fa8c;

extern "C" int SetMenuCallbacks_ov011_02184a24(int, void*, int);

// USA: SetupWardrobeMenu_ov004_0215502c
extern "C" ARM int SetupWardrobeMenu_ov004_0215502c(SafeAllocator* allocator, int menu) {
	WardrobeMenuCallbacks_ov004_0216fa8c callbackTemplate = gWardrobeMenuCallbacks_ov004_0216fa8c;
	void* callbacks = allocator->Allocate(sizeof(WardrobeMenuCallbacks_ov004_0216fa8c));
	memcpy(callbacks, &callbackTemplate, sizeof(WardrobeMenuCallbacks_ov004_0216fa8c));
	return SetMenuCallbacks_ov011_02184a24(menu, callbacks, Enum_ov004_0215502c_20);
}

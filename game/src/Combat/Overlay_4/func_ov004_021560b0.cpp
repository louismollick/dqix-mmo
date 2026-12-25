#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"

#if defined(jpn)
enum { Enum_ov004_021560b0_14 = 13 };
#else
enum { Enum_ov004_021560b0_14 = 14 };
#endif

extern char gItemListMenuCallbacks_ov004_02170360[Enum_ov004_021560b0_14 * 4];

extern "C" int SetMenuCallbacks_ov011_02184a24(int, void*, int);

// USA: SetupItemListMenu_ov004_021560b0
extern "C" ARM int SetupItemListMenu_ov004_021560b0(SafeAllocator* allocator, int menu) {
    void* callbacks = allocator->Allocate(Enum_ov004_021560b0_14 * 4);
    memcpy(callbacks, gItemListMenuCallbacks_ov004_02170360, Enum_ov004_021560b0_14 * 4);
    return SetMenuCallbacks_ov011_02184a24(menu, callbacks, Enum_ov004_021560b0_14);
}

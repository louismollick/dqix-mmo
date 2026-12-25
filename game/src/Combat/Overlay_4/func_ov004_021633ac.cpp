#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov004_021633ac_96 = 0x5c, Enum_ov004_021633ac_24 = 0x17 };
#else
enum { Enum_ov004_021633ac_96 = 0x60, Enum_ov004_021633ac_24 = 0x18 };
#endif

#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"

extern "C" void SetMenuCallbacks_ov011_02184a24(void* menu, void* callbacks, int callbackCount);
extern unsigned char gAttributesMenuCallbacks_ov004_02170444;

// USA: SetupAttributesMenu_ov004_021633ac
extern "C" ARM void SetupAttributesMenu_ov004_021633ac(SafeAllocator* allocator, void* menu) {
    void* callbacks = allocator->Allocate(Enum_ov004_021633ac_96);
    memcpy(callbacks, &gAttributesMenuCallbacks_ov004_02170444, Enum_ov004_021633ac_96);
    SetMenuCallbacks_ov011_02184a24(menu, callbacks, Enum_ov004_021633ac_24);
}

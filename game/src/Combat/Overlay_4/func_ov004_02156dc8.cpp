#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"

#if defined(jpn)
enum { Enum_ov004_02156dc8_8 = 7 };
#else
enum { Enum_ov004_02156dc8_8 = 8 };
#endif

struct AccoladesMenuCallbacks_ov004_0216faec { unsigned int unknown_0_[Enum_ov004_02156dc8_8]; };

extern AccoladesMenuCallbacks_ov004_0216faec gAccoladesMenuCallbacks_ov004_0216faec;

extern "C" int SetMenuCallbacks_ov011_02184a24(int, void*, int);

// USA: SetupAccoladesMenu_ov004_02156dc8
extern "C" ARM int SetupAccoladesMenu_ov004_02156dc8(SafeAllocator* allocator, int menu) {
    AccoladesMenuCallbacks_ov004_0216faec callbackTemplate = gAccoladesMenuCallbacks_ov004_0216faec;
    void* callbacks = allocator->Allocate(sizeof(AccoladesMenuCallbacks_ov004_0216faec));
    memcpy(callbacks, &callbackTemplate, sizeof(AccoladesMenuCallbacks_ov004_0216faec));
    return SetMenuCallbacks_ov011_02184a24(menu, callbacks, Enum_ov004_02156dc8_8);
}

#include <globaldefs.h>
#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"

struct TitleMenuCallbacks_ov004_0217018c { unsigned int unknown_0_[0xd8 / 4]; };
extern struct TitleMenuCallbacks_ov004_0217018c gTitleMenuCallbacks_ov004_0217018c;
extern "C" void SetMenuCallbacks_ov011_02184a24(void*, void*, int);

// USA: SetupTitleMenu_ov004_0216e9cc
extern "C" ARM void SetupTitleMenu_ov004_0216e9cc(SafeAllocator* allocator, void* menu) {
    struct TitleMenuCallbacks_ov004_0217018c callbackTemplate = gTitleMenuCallbacks_ov004_0217018c;
    void* callbacks = allocator->Allocate(0xd8);
    memcpy(callbacks, &callbackTemplate, 0xd8);
    SetMenuCallbacks_ov011_02184a24(menu, callbacks, 0x36);
}

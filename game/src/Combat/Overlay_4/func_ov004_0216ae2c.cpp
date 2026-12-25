#include <globaldefs.h>
#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"

#if defined(jpn)
enum { Enum_ov004_0216ae2c_7 = 6 };
#else
enum { Enum_ov004_0216ae2c_7 = 7 };
#endif

struct StorySoFarMenuCallbacks_ov004_02170154 { unsigned int unknown_0_[Enum_ov004_0216ae2c_7]; };
extern struct StorySoFarMenuCallbacks_ov004_02170154 gStorySoFarMenuCallbacks_ov004_02170154;
extern "C" void SetMenuCallbacks_ov011_02184a24(void*, void*, int);
extern "C" void SetMenuHostDisconnectedHandler_ov011_02184c28(void*, void*);
extern "C" void func_ov004_0216acf8(void);

// USA: SetupStorySoFarMenu_ov004_0216ae2c
extern "C" ARM void SetupStorySoFarMenu_ov004_0216ae2c(SafeAllocator* allocator, void* menu) {
    struct StorySoFarMenuCallbacks_ov004_02170154 callbackTemplate = gStorySoFarMenuCallbacks_ov004_02170154;
    void* callbacks = allocator->Allocate(sizeof(StorySoFarMenuCallbacks_ov004_02170154));
    memcpy(callbacks, &callbackTemplate, sizeof(StorySoFarMenuCallbacks_ov004_02170154));
    SetMenuCallbacks_ov011_02184a24(menu, callbacks, Enum_ov004_0216ae2c_7);
#if !defined(jpn)
    SetMenuHostDisconnectedHandler_ov011_02184c28(menu, (void*)func_ov004_0216acf8);
#endif
}

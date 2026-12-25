#include <globaldefs.h>
#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"

#if defined(jpn)
enum { Enum_ov004_02165df4_38 = 36 };
#else
enum { Enum_ov004_02165df4_38 = 38 };
#endif

struct TreasureMapMenuCallbacks_ov004_0216ff00 { unsigned int unknown_0_[Enum_ov004_02165df4_38]; };
extern struct TreasureMapMenuCallbacks_ov004_0216ff00 gTreasureMapMenuCallbacks_ov004_0216ff00;
extern "C" void SetMenuCallbacks_ov011_02184a24(void*, void*, int);
extern "C" void SetMenuHostDisconnectedHandler_ov011_02184c28(void*, void*);
extern "C" void func_ov004_02165be4(void);

// USA: SetupTreasureMapMenu_ov004_02165df4
extern "C" ARM void SetupTreasureMapMenu_ov004_02165df4(SafeAllocator* allocator, void* menu) {
    struct TreasureMapMenuCallbacks_ov004_0216ff00 callbackTemplate = gTreasureMapMenuCallbacks_ov004_0216ff00;
    void* callbacks = allocator->Allocate(sizeof(TreasureMapMenuCallbacks_ov004_0216ff00));
    memcpy(callbacks, &callbackTemplate, sizeof(TreasureMapMenuCallbacks_ov004_0216ff00));
    SetMenuCallbacks_ov011_02184a24(menu, callbacks, Enum_ov004_02165df4_38);
    SetMenuHostDisconnectedHandler_ov011_02184c28(menu, (void*)func_ov004_02165be4);
}

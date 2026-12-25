#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov017_0219e008_2824 = 0x8f8 };
#else
enum { Enum_ov017_0219e008_2824 = 0xb08 };
#endif

// USA: GetAllocatorLayout_ov017_0219e008
extern "C" ARM int GetAllocatorLayout_ov017_0219e008(void* gameResources) {
    return *(int*)((char*)gameResources + 0x2000 + Enum_ov017_0219e008_2824);
}

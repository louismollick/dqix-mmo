#include <globaldefs.h>
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


#if defined(jpn)
enum { Enum_020ae4ec_17496 = 0x41a8 };
#else
enum { Enum_020ae4ec_17496 = 0x4458 };
#endif

extern "C" void* func_0205ec34(void);
extern "C" void SetFlag_0206df6c(void*, unsigned char*, int, int);
extern "C" void func_ov017_021cdb00(int, int, int, int);

// USA: SetAndSendEventFlag_020ae4ec
extern "C" ARM void SetAndSendEventFlag_020ae4ec(int eventFlagIndex, int isSet) {
    void* flagManager = func_0205ec34();
    SetFlag_0206df6c(flagManager, (unsigned char*)flagManager + 0x8c, eventFlagIndex + 0x33e, isSet);
    void* gameResources = GetGameResources();
    if (*(int*)((char*)gameResources + Enum_020ae4ec_17496) == 0) return;
    func_ov017_021cdb00(7, eventFlagIndex, isSet, -1);
}

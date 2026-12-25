#include <globaldefs.h>
#if defined(jpn)
#define IS_JPN 1
#else
#define IS_JPN 0
#endif


#if defined(jpn)
extern "C" void SetMessageWindowRect_02042b98(void*, int, int, int, int);
#else
extern "C" void SetMessageWindowRect_02042b98(void*, int, int, int, int);
#endif

// USA: SetMessageWindowBottomLayout_02042b3c
extern "C" ARM void SetMessageWindowBottomLayout_02042b3c(void* messageWindow) {
    *(int*)((char*)messageWindow + (IS_JPN ? 0x1730 : 0x1860)) = 0xc;
    *(int*)((char*)messageWindow + (IS_JPN ? 0x1734 : 0x1864)) = 0x10;
    #if defined(jpn)
    SetMessageWindowRect_02042b98(messageWindow, 0xc, 0x90, 0x100, 0x30);
#else
    SetMessageWindowRect_02042b98(messageWindow, 2, 0x92, 0xfc, 0x4a);
#endif
    *(unsigned char*)((char*)messageWindow + (IS_JPN ? 0x17e2 : 0x19b2)) = 0;
    *(unsigned char*)((char*)messageWindow + (IS_JPN ? 0x17e1 : 0x19b1)) = 0;
    *(unsigned char*)((char*)messageWindow + (IS_JPN ? 0x1789 : 0x195b)) |= 2;
}

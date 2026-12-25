#include <globaldefs.h>
#define IS_JPN 0


extern "C" void SetMessageWindowRect_02042b98(void*, int, int, int, int);

// USA: SetMessageWindowBottomLayout_02042b3c
extern "C" ARM void SetMessageWindowBottomLayout_02042b3c(void* messageWindow) {
    *(int*)((char*)messageWindow + (IS_JPN ? 0x1730 : 0x1860)) = 0xc;
    *(int*)((char*)messageWindow + (IS_JPN ? 0x1734 : 0x1864)) = 0x10;
    SetMessageWindowRect_02042b98(messageWindow, 2, 0x92, 0xfc, 0x4a);
    *(unsigned char*)((char*)messageWindow + (IS_JPN ? 0x17e2 : 0x19b2)) = 0;
    *(unsigned char*)((char*)messageWindow + (IS_JPN ? 0x17e1 : 0x19b1)) = 0;
    *(unsigned char*)((char*)messageWindow + (IS_JPN ? 0x1789 : 0x195b)) |= 2;
}

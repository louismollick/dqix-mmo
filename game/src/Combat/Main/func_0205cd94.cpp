#include <globaldefs.h>

enum { Enum_0205cd94_6624 = 0x19e0, Enum_0205cd94_7712 = 0x1e20 };
extern "C" void SetMessageWindowFrameRect_02042b10(void*, void*);

extern "C" int GetMessageWindow_020421a0();
extern "C" int IsWindowFrameExpanded_0205cd6c(unsigned char* frame);
extern "C" void ResetMessageWindowFrameRect_02042b1c(unsigned char* messageWindow);

// USA: func_0205cd94
extern "C" ARM void func_0205cd94(unsigned char* arg0) {
    unsigned char* var0 = (unsigned char*)GetMessageWindow_020421a0();
    SetMessageWindowFrameRect_02042b10((void*)(var0), (void*)(arg0 + 0xb4));
    if (IsWindowFrameExpanded_0205cd6c(var0 + Enum_0205cd94_6624) == 0) {
        *(int*)((char*)*(int**)(var0 + Enum_0205cd94_7712) + 0x8) = 2;
        *(int*)((char*)*(int**)(var0 + Enum_0205cd94_7712) + 0x14) = 0x1000;
    }
    ResetMessageWindowFrameRect_02042b1c(var0);
}

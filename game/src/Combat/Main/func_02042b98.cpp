#include <globaldefs.h>

struct Struct_02042b98_3;
extern "C" void SetWindowFramePosition_02042c24(struct Struct_02042b98_3* frame, int x, int y);

struct Struct_02042b98;
extern "C" void SetWindowFrameSize_02042c3c(struct Struct_02042b98* frame, int width, int height);

struct Struct_02042b98_2;
extern "C" void SetTextBounds_02042c54(struct Struct_02042b98_2* bounds, int left, int top, int right, int bottom);

#if defined(jpn)
enum { Enum_02042b98_2448 = 0x860, Enum_02042b98_6624 = 0x1804, Enum_02042b98_6232 = 0x1728, Enum_02042b98_6236 = 0x172c, Enum_02042b98_6216 = 0x1718 };
#else
enum { Enum_02042b98_2448 = 0x990, Enum_02042b98_6624 = 0x19e0, Enum_02042b98_6232 = 0x1858, Enum_02042b98_6236 = 0x185c, Enum_02042b98_6216 = 0x1848 };
#endif

// USA: SetMessageWindowRect_02042b98
extern "C" ARM void SetMessageWindowRect_02042b98(void* window, int x, int y, int width, int height) {
    char* windowBytes = (char*)window;
    *(int*)(windowBytes + Enum_02042b98_2448) = x + (width >> 1);
    SetWindowFramePosition_02042c24((struct Struct_02042b98_3*)(windowBytes + Enum_02042b98_6624), (short)x, (short)y);
    SetWindowFrameSize_02042c3c((struct Struct_02042b98*)(windowBytes + Enum_02042b98_6624), (short)width, (short)height);
    *(int*)(windowBytes + Enum_02042b98_6232) = x;
    *(int*)(windowBytes + Enum_02042b98_6236) = y + 8;
    SetTextBounds_02042c54((struct Struct_02042b98_2*)(windowBytes + Enum_02042b98_6216), x, y + 8, x + width, y + height);
}

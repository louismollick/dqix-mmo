#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov003_0215c924_956 = 0x3d4 };
enum { Enum_ov003_0215c924_1012 = 0x40c };
enum { Enum_ov003_0215c924_1013 = 0x40d };
enum { Enum_ov003_0215c924_152 = 0xb0 };
enum { Enum_ov003_0215c924_156 = 0xb4 };
enum { Enum_ov003_0215c924_954 = 0x3d2 };
#else
enum { Enum_ov003_0215c924_956 = 0x3bc };
enum { Enum_ov003_0215c924_1012 = 0x3f4 };
enum { Enum_ov003_0215c924_1013 = 0x3f5 };
enum { Enum_ov003_0215c924_152 = 0x98 };
enum { Enum_ov003_0215c924_156 = 0x9c };
enum { Enum_ov003_0215c924_954 = 0x3ba };
#endif

extern "C" void UpdateInnFontLoad_ov003_0215dc20(void* inn);

struct Struct_ov003_0215c924;
extern "C" int UpdateInnJingleWait_ov003_0215e27c(struct Struct_ov003_0215c924* inn, int ticks);

struct Struct_ov003_0215c924_2;
extern "C" void func_ov003_0215e3fc(struct Struct_ov003_0215c924_2* arg0);

struct TextWindowManager_0205d81c;
struct TextWindow_0205d0e0;
extern "C" struct TextWindow_0205d0e0* GetCursorTextWindow_0205d8c4(struct TextWindowManager_0205d81c* windowManager);
extern "C" int IsTextWindowReady_0204c7cc(unsigned char* textWindow);
extern "C" void SetMenuCursorTouchedIndex_0205bc24(void* cursor, int index);
extern "C" int UpdateTextWindowManager_0205d0e0(void* windowManager, int ticks);

typedef void (*Type_ov003_0215c924)(void*, int);
struct Struct_ov003_0217fe94 {
    Type_ov003_0215c924 handlerAddress_0_;
    int objectOffsetAndVirtualBit_4_;
};
extern struct Struct_ov003_0217fe94 gInnStateHandlers_ov003_0217fe94[];

// USA: UpdateInn_ov003_0215c924
extern "C" ARM int UpdateInn_ov003_0215c924(unsigned char* inn, int ticks) {
    if (inn[Enum_ov003_0215c924_956] == 5) {
        return 1;
    }

    UpdateInnFontLoad_ov003_0215dc20(inn);

    if (UpdateInnJingleWait_ov003_0215e27c((struct Struct_ov003_0215c924*)inn, ticks) != 0) {
        return 0;
    }

    if (inn[Enum_ov003_0215c924_1012] != 0 && inn[Enum_ov003_0215c924_1013] == 0) {
        func_ov003_0215e3fc((struct Struct_ov003_0215c924_2*)inn);
        return 0;
    }

    if (inn[Enum_ov003_0215c924_956] != 0) {
        struct TextWindow_0205d0e0* cursorWindow = GetCursorTextWindow_0205d8c4((struct TextWindowManager_0205d81c*)(inn + Enum_ov003_0215c924_152));
        if (cursorWindow != 0 && IsTextWindowReady_0204c7cc((unsigned char*)cursorWindow) != 0 && (*((unsigned char*)cursorWindow + 0xc5) & 2) == 0) {
            SetMenuCursorTouchedIndex_0205bc24(inn + Enum_ov003_0215c924_156, -1);
        }
        inn[Enum_ov003_0215c924_954] = (unsigned char)UpdateTextWindowManager_0205d0e0(inn + Enum_ov003_0215c924_152, ticks);
    }

    unsigned char state = inn[Enum_ov003_0215c924_956];
    if (gInnStateHandlers_ov003_0217fe94[state].handlerAddress_0_ != 0) {
        struct Struct_ov003_0217fe94* stateMethod = &gInnStateHandlers_ov003_0217fe94[state];
        void* adjustedThis = inn + (stateMethod->objectOffsetAndVirtualBit_4_ >> 1);
        Type_ov003_0215c924 stateFunction;
        if (stateMethod->objectOffsetAndVirtualBit_4_ & 1) {
            stateFunction = *(Type_ov003_0215c924*)(*(int*)adjustedThis + (int)stateMethod->handlerAddress_0_);
        } else {
            stateFunction = stateMethod->handlerAddress_0_;
        }
        stateFunction(adjustedThis, ticks);
    }
    return 0;
}

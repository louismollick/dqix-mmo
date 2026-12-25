#include "Combat/TryApplyElemFields.h"
#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov003_0215db2c_2400 = 0x800 };
enum { Enum_ov003_0215db2c_954 = 0x3d2 };
enum { Enum_ov003_0215db2c_955 = 0x3d3 };
enum { Enum_ov003_0215db2c_124 = 0x94 };
enum { Enum_ov003_0215db2c_328 = 0x160 };
enum { Enum_ov003_0215db2c_152 = 0xb0 };
#else
enum { Enum_ov003_0215db2c_2400 = 0x960 };
enum { Enum_ov003_0215db2c_954 = 0x3ba };
enum { Enum_ov003_0215db2c_955 = 0x3bb };
enum { Enum_ov003_0215db2c_124 = 0x7c };
enum { Enum_ov003_0215db2c_328 = 0x148 };
enum { Enum_ov003_0215db2c_152 = 0x98 };
#endif

#include "std_library_functions.h"
#include "Input/Input.h"

struct TextWindowManager_0205d5d0;
#if defined(jpn)
#endif
#if !defined(jpn)
#endif
extern "C" void BuildInnMenuText_ov003_0215e13c(char* inn, char* buffer, int hasFrame);
extern "C" void BuildInnGoldText_ov003_0215de6c(char* inn, void* buffer);

struct Struct_ov003_0215db2c {
    char unknown_0_[0x30];
    int touchedIndex_30_;
};

struct Struct_ov003_0215db2c_2 {
    int unknown_0_;
    struct Struct_ov003_0215db2c unknown_4_[1];
};

static inline struct Struct_ov003_0215db2c* inline_ov003_0215db2c(struct Struct_ov003_0215db2c_2* arg0) { SDK_NULL_ASSERT(arg0); return arg0->unknown_4_; }

// USA: RefreshInnWindowText_ov003_0215db2c
extern "C" ARM void RefreshInnWindowText_ov003_0215db2c(char* inn) {
    unsigned char cursorChange = *(unsigned char*)(inn + Enum_ov003_0215db2c_954);
    if (cursorChange != 0) {
        int hasFrame = 0;
        if (cursorChange == 2 && g_touchInput.isRepeatValid_ != 0 && g_touchInput.currentReading_.isHeld != 0) {
            if (inline_ov003_0215db2c((struct Struct_ov003_0215db2c_2*)(inn + Enum_ov003_0215db2c_152))->touchedIndex_30_ < 0) {
                return;
            }
            hasFrame = 1;
        }
        memset(*(void**)(inn + Enum_ov003_0215db2c_124), 0, Enum_ov003_0215db2c_2400);
        unsigned char cursorWindowId = *(unsigned char*)(inn + Enum_ov003_0215db2c_328);
        if (cursorWindowId == 1) {
            BuildInnMenuText_ov003_0215e13c(inn, *(char**)(inn + Enum_ov003_0215db2c_124), hasFrame);
        }
        if (cursorWindowId != 0) {
#if defined(jpn)
            SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)(inn + Enum_ov003_0215db2c_152), cursorWindowId, *(int*)(inn + Enum_ov003_0215db2c_124), 1);
#else
            SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)(inn + Enum_ov003_0215db2c_152), cursorWindowId, *(int*)(inn + Enum_ov003_0215db2c_124), 1, 0);
#endif
        }
    }
    if (*(unsigned char*)(inn + Enum_ov003_0215db2c_955) != 0) {
        memset(*(void**)(inn + Enum_ov003_0215db2c_124), 0, Enum_ov003_0215db2c_2400);
        BuildInnGoldText_ov003_0215de6c(inn, *(void**)(inn + Enum_ov003_0215db2c_124));
#if defined(jpn)
        SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)(inn + Enum_ov003_0215db2c_152), 0, *(int*)(inn + Enum_ov003_0215db2c_124), 1);
#else
        SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)(inn + Enum_ov003_0215db2c_152), 0, *(int*)(inn + Enum_ov003_0215db2c_124), 1, 0);
#endif
        *(unsigned char*)(inn + Enum_ov003_0215db2c_955) = 0;
    }
}

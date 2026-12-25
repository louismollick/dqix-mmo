#include "Combat/TryApplyElemFields.h"
#include <globaldefs.h>

#if defined(jpn)
#define REGION_OFFSET_0 0x28
#define REGION_OFFSET_1 0x800
#else
#define REGION_OFFSET_0 0x5c
#define REGION_OFFSET_1 0x960
#endif

#include "std_library_functions.h"

extern "C" int GetMessageWindow_020421a0();
extern "C" void func_ov000_02176500(void* arg0, void* arg1, int arg2);

struct TextWindowManager_0205d5d0;
// USA: RefreshPanelCommandMenuText_ov000_02176498
extern "C" ARM void RefreshPanelCommandMenuText_ov000_02176498(void* panel, int hasFrame) {
    if (*(void**)((char*)panel + 0x38) != 0) {
        void* text = *(void**)(GetMessageWindow_020421a0() + REGION_OFFSET_0);
        memset(text, 0, REGION_OFFSET_1);
        func_ov000_02176500(panel, text, hasFrame);
#if defined(jpn)
        SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)*(void**)((char*)panel + 0x38), 0xd, (int)text, 1);
#else
        SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)*(void**)((char*)panel + 0x38), 0xd, (int)text, 1, 0);
#endif
    }
}

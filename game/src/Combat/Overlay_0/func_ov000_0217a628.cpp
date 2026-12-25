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
extern "C" void BuildPartyEnemyTargetListText_ov000_0217a688(void* battleUI, int panel, int enemyTargetCount, void* text);
struct TextWindowManager_0205d5d0;
// USA: func_ov000_0217a628
extern "C" ARM void func_ov000_0217a628(void* arg0, int arg1, int arg2) {
    if (arg1 == 0) return;
    void* var0 = *(void**)(GetMessageWindow_020421a0() + REGION_OFFSET_0);
    memset(var0, 0, REGION_OFFSET_1);
    BuildPartyEnemyTargetListText_ov000_0217a688(arg0, arg1, arg2, var0);
#if defined(jpn)
    SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)((char*)arg0 + 0x188), 0x19, (int)var0, 1);
#else
    SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)((char*)arg0 + 0x188), 0x19, (int)var0, 1, 0);
#endif
}

#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov025_021e62c8_12 = 0x4 };
#else
enum { Enum_ov025_021e62c8_12 = 0xc };
#endif

extern "C" void* GetBattleScene_ov000_02160130(void);
extern "C" int func_ov000_02162954(void* arg0);
extern "C" int IsResultDisplayListEmpty_ov025_021ed0fc(void* resultDisplays);
extern int data_ov025_021ef988;

// USA: RunBACTWaitForResultDisplaysCommand_ov025_021e62c8
extern "C" ARM int RunBACTWaitForResultDisplaysCommand_ov025_021e62c8(void) {
    void* state = *(void**)((char*)&data_ov025_021ef988 + Enum_ov025_021e62c8_12);
    if (!IsResultDisplayListEmpty_ov025_021ed0fc((char*)state + 0x22c)) return 0;
    void* battleScene = GetBattleScene_ov000_02160130();
    int var2 = func_ov000_02162954(battleScene);
    return var2 == 0;
}

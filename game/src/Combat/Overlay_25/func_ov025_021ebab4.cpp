#include <globaldefs.h>

extern "C" void func_ov025_021ebb24(void* arg0);
extern "C" void* GetBattleScene_ov000_02160130(void);
extern "C" void ResetBattleSceneDeferredCalls_ov025_021dcd5c(void* battleScene);
extern "C" void func_ov025_021dcd98(char* arg0);

// USA: ClearResultDisplays_ov025_021ebab4
extern "C" ARM void ClearResultDisplays_ov025_021ebab4(char* resultDisplays) {
    for (int i = 0; i < 0xc; i++) {
        func_ov025_021ebb24(resultDisplays + (i << 6));
    }
    resultDisplays[0x300] = 0;
    *(unsigned short*)(resultDisplays + 0x302) = 0;
    *(unsigned short*)(resultDisplays + 0x304) = 0;
    resultDisplays[0x301] = 0;
    resultDisplays[0x306] = 0;
    void* battleScene = GetBattleScene_ov000_02160130();
    ResetBattleSceneDeferredCalls_ov025_021dcd5c(battleScene);
    func_ov025_021dcd98((char*)battleScene);
    *(int*)(resultDisplays + 0x308) = 0;
    *(int*)(resultDisplays + 0x30c) = 0;
    resultDisplays[0x310] = 1;
    resultDisplays[0x311] = 0;
}

#include <globaldefs.h>

struct Struct_ov017_021a4368_3;
struct Struct_ov003_0217eef4;
struct Struct_ov017_021a4368_4;
struct Struct_ov003_0217f248;
struct Struct_ov017_021a4368;
struct Struct_020dae80;
extern "C" void CopyTeleportTaskToVRAM_ov017_021adc44(void*);
extern "C" void func_ov017_021a18a4(void*);
extern "C" void func_ov017_021b9928(char*);
extern "C" void CopyBattleManagerToVRAM_ov017_021b8450(void*);
extern "C" void CopyFieldMenuTaskToVRAM_ov017_021a5954(void*);
extern "C" void func_ov017_021bae98(void*);
extern "C" void CopyChurchTaskToVRAM_ov017_021babe0(void*);
extern "C" void func_ov003_0217e598(int*);
extern "C" void func_ov017_021bb8f0(char*);
extern "C" void func_ov017_021b2f2c(void*);
extern "C" void func_ov017_021b6b74(struct Struct_ov017_021a4368_3*);
extern "C" void CopyCompanionCreationTaskToVRAM_ov003_0217eef4(struct Struct_ov003_0217eef4*);
extern "C" void func_ov017_021aaec8(char*);
extern "C" void func_ov017_021acd00(void*);
extern "C" void func_ov017_021afabc(struct Struct_ov017_021a4368_4*);
extern "C" void func_ov017_021c0550(void*);
extern "C" void CopyBattleRecordsTaskToVRAM_ov017_021c1220(void*);
extern "C" void CopyInnReceptionTaskToVRAM_ov003_0217f248(struct Struct_ov003_0217f248*);
extern "C" void CopyKrakPotTaskToVRAM_ov017_021b1d04(void*);
extern "C" void func_ov017_021b1f9c(void*);
extern "C" void CopyMenuTaskToVRAM_ov017_021b2368(void*);
extern "C" void func_ov017_021c166c(void*);
extern "C" void func_ov017_021c19e0(void*);
extern "C" void func_ov017_021be3b4(void*);
extern "C" void func_ov017_021a9fec(void*);
extern "C" void CopyGrottoPopupTaskToVRAM_ov017_021bef4c(void*);
extern "C" void func_ov017_021bf360(void*);
extern "C" void func_ov017_021c1dfc(void*);
extern "C" void func_ov017_021a925c(char*);
extern "C" void func_ov017_021a9638(void*);
extern "C" void func_ov017_021a99b0(struct Struct_ov017_021a4368*);
extern "C" void func_ov017_021a79ac(char*);
extern "C" void func_020d844c(void*);
extern "C" void func_020dae80(struct Struct_020dae80*);

struct Struct_ov017_021a4368_2 {
    signed char unknown_0_;
    unsigned char unknown_1_;
};

// USA: func_ov017_021a4368
extern "C" ARM void func_ov017_021a4368(void* arg0, Struct_ov017_021a4368_2* arg1) {
    if (!arg1 || arg1->unknown_1_) return;
    switch (arg1->unknown_0_) {
    case 1: CopyTeleportTaskToVRAM_ov017_021adc44(arg1); return;
    case 2: func_ov017_021a18a4(arg1); return;
    case 5: func_ov017_021b9928((char*)arg1); return;
    case 10: CopyBattleManagerToVRAM_ov017_021b8450(arg1); return;
    case 12: CopyFieldMenuTaskToVRAM_ov017_021a5954(arg1); return;
    case 15: func_ov017_021bae98(arg1); return;
    case 16: CopyChurchTaskToVRAM_ov017_021babe0(arg1); return;
    case 17: func_ov003_0217e598((int*)arg1); return;
    case 4: func_ov017_021bb8f0((char*)arg1); return;
    case 18: func_ov017_021b2f2c(arg1); return;
    case 23: func_ov017_021b6b74((Struct_ov017_021a4368_3*)arg1); return;
    case 24: CopyCompanionCreationTaskToVRAM_ov003_0217eef4((Struct_ov003_0217eef4*)arg1); return;
    case 26: func_ov017_021aaec8((char*)arg1); return;
    case 31: func_ov017_021acd00(arg1); return;
    case 38: func_ov017_021afabc((Struct_ov017_021a4368_4*)arg1); return;
    case 40: func_ov017_021c0550(arg1); return;
    case 41: CopyBattleRecordsTaskToVRAM_ov017_021c1220(arg1); return;
    case 42: CopyInnReceptionTaskToVRAM_ov003_0217f248((Struct_ov003_0217f248*)arg1); return;
    case 43: CopyKrakPotTaskToVRAM_ov017_021b1d04(arg1); return;
    case 44: func_ov017_021b1f9c(arg1); return;
    case 45: CopyMenuTaskToVRAM_ov017_021b2368(arg1); return;
    case 46: func_ov017_021c166c(arg1); return;
    case 47: func_ov017_021c19e0(arg1); return;
    case 51: func_ov017_021be3b4(arg1); return;
    case 59: func_ov017_021a9fec(arg1); return;
    case 52: CopyGrottoPopupTaskToVRAM_ov017_021bef4c(arg1); return;
    case 53: func_ov017_021bf360(arg1); return;
    case 55: func_ov017_021c1dfc(arg1); return;
    case 56: func_ov017_021a925c((char*)arg1); return;
    case 57: func_ov017_021a9638(arg1); return;
    case 58: func_ov017_021a99b0((Struct_ov017_021a4368*)arg1); return;
    case 63: func_ov017_021a79ac((char*)arg1); return;
    case 67: func_020d844c(arg1); return;
    case 75: func_020dae80((Struct_020dae80*)arg1); return;
    }
}

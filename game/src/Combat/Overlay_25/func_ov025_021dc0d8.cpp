#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov025_021dc0d8_668 = 0x218, Enum_ov025_021dc0d8_22865 = 0x5b41 };
#else
enum { Enum_ov025_021dc0d8_668 = 0x29c, Enum_ov025_021dc0d8_22865 = 0x5951 };
#endif

struct BattleAction_ov000_0215440c_2;
struct ActionActor_ov000_02160094;

extern "C" void* GetCurrentBattleAction_ov000_02160f20(void* battleScene);
extern "C" struct ActionActor_ov000_02160094* GetActionActor_ov000_02160094(struct BattleAction_ov000_0215440c_2* action, int index);
extern "C" int GetUnwinnableBattleKind_ov000_0215fc60(char* battle);
extern "C" void func_ov025_021dfce0(void* arg0);
extern "C" int PlanCombatantDestinations_ov025_021dffac(void* battleScene);
extern "C" void PlanCombatantPaths_ov025_021e0638(void* battleScene);

struct Struct_ov025_021dc0d8 {
    unsigned char unknown_0_0_ : 1;
    unsigned char unknown_0_1_ : 1;
    unsigned char unknown_0_2_ : 1;
    unsigned char unknown_0_3_ : 1;
    unsigned char unknown_0_4_ : 1;
    unsigned char unknown_0_5_ : 1;
    unsigned char unknown_0_6_ : 1;
    unsigned char unknown_0_7_ : 1;
};

// USA: func_ov025_021dc0d8
extern "C" ARM void func_ov025_021dc0d8(void* arg0) {
    void* var0 = *(void**)((char*)arg0 + Enum_ov025_021dc0d8_668);
    void* var1 = GetCurrentBattleAction_ov000_02160f20(arg0);
    func_ov025_021dfce0(arg0);
    if (GetUnwinnableBattleKind_ov000_0215fc60((char*)var0) != 0) {
        struct ActionActor_ov000_02160094* var2 = GetActionActor_ov000_02160094((struct BattleAction_ov000_0215440c_2*)var1, 0);
        if (var2 != NULL) {
            if (*(unsigned short*)((char*)var2 + 0x20) == 0) {
                return;
            }
        }
    }
    {
        int var3 = PlanCombatantDestinations_ov025_021dffac(arg0);
        unsigned char var4 = (unsigned char)var3;
        struct Struct_ov025_021dc0d8* var5 = (struct Struct_ov025_021dc0d8*)((char*)arg0 + Enum_ov025_021dc0d8_22865);
        var5->unknown_0_2_ = var4;
        if (var5->unknown_0_2_ != 1) {
            return;
        }
    }
    PlanCombatantPaths_ov025_021e0638(arg0);
}

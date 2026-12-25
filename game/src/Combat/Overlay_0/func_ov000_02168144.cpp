#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/FormationPosition.h"

extern "C" int CollectCombatantIndices_ov000_02153e40(void* battle, short* indices, int maxCount, int filterFlags);
extern "C" int GetCombatantCell_020493a4(unsigned char* combatant);
extern "C" void SetCombatantCellPosition_02049bd4(unsigned char* combatant, int* cellPosition);

struct Struct_ov000_021830f0 { unsigned int unknown_0_[3]; };
extern struct Struct_ov000_021830f0 gInitialCombatantCellPosition_ov000_021830f0;

static inline CellPosition_02048cf0 inline_02048e2c_2(const int& arg0) {
    return GetCellPosition_ov000_0216f74c(const_cast<int*>(&arg0));
}

// USA: func_ov000_02168144
extern "C" ARM void func_ov000_02168144(unsigned char* arg0) {
    GameState* var0 = GameState::GetInstance();
    short var1[12];
#if defined(jpn)
    enum { Enum_ov000_02168144_668 = 0x218 };
#else
    enum { Enum_ov000_02168144_668 = 0x29c };
#endif
    int var2 = CollectCombatantIndices_ov000_02153e40(*(void**)(arg0 + Enum_ov000_02168144_668), var1, 0xc, 0);
    int var3;
    for (var3 = 0; var3 < var2; var3++) {
        GameObject* var4 = var0->GetCombatantByIndex(var1[var3]);
        if (var4 != 0) {
            CellPosition_02048cf0 var5 = inline_02048e2c_2(GetCombatantCell_020493a4((unsigned char*)var4));
            struct Struct_ov000_021830f0 var6 = gInitialCombatantCellPosition_ov000_021830f0;
            var6.unknown_0_[0] = var5.x_0_;
            var6.unknown_0_[2] = var5.z_4_;
            SetCombatantCellPosition_02049bd4((unsigned char*)var4, (int*)&var6);
        }
    }
}

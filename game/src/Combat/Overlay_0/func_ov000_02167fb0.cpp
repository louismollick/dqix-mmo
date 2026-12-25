#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/FormationPosition.h"

#if defined(jpn)
#define data_ov000_02183198 data_ov000_02184244
#define data_ov000_021831d8 data_ov000_02184284
#define data_ov000_021830d8 data_ov000_02184184
#endif
extern "C" int CollectCombatantIndices_ov000_02153e40(void* battle, short* indices, int maxCount, int filterFlags);
extern "C" void SetVector3fixComponents_ov000_02167b54(int* vec, int x, int y, int z);
extern "C" int GetCombatantCell_020493a4(unsigned char* combatant);
extern "C" void SetCombatantCell_02049390(unsigned char* combatant, unsigned char cell);
extern "C" void SetCombatantCellPosition_02049bd4(unsigned char* combatant, int* cellPosition);
extern "C" void func_02049c60(unsigned char* arg0, int* arg1);

struct Struct_ov000_021830d8 { int unknown_0_[3]; };
extern struct Struct_ov000_021830d8 data_ov000_021830d8;
extern int data_ov000_02183198[16];
extern int data_ov000_021831d8[16];

struct Struct_ov000_02167fb0 {
#if defined(jpn)
    char unknown_0_[0x218];
#else
    char unknown1_0_[0x29c];
#endif
    void* unknown_29c_;
};

// USA: func_ov000_02167fb0
extern "C" ARM void func_ov000_02167fb0(struct Struct_ov000_02167fb0* arg0, GameObject* arg1) {
    if (arg1 == NULL) {
        return;
    }
    GameState* var0 = GameState::GetInstance();
    short var1[0x10];
    int var2 = CollectCombatantIndices_ov000_02153e40(arg0->unknown_29c_, var1, 0x10, 0);
    int var3[3];
    int* var4;
    int var5 = (arg1->obj3D_.unknown_4_ >= 0 && arg1->obj3D_.unknown_4_ <= 3) ? 1 : 0;
    if (var5) {
        var4 = data_ov000_02183198;
        SetVector3fixComponents_ov000_02167b54(var3, 0, 0x3244, 0);
    } else {
        int var6 = (arg1->obj3D_.unknown_4_ >= 0xc0 && arg1->obj3D_.unknown_4_ <= 0xc7) ? 1 : 0;
        if (!var6) {
            return;
        }
        var4 = data_ov000_021831d8;
        SetVector3fixComponents_ov000_02167b54(var3, 0, 0, 0);
    }
    for (int var7 = 0; var7 < 0x10; var7++) {
        int var8 = var4[var7];
        int var9 = 0;
        for (int var10 = 0; var10 < var2; var10++) {
            GameObject* var11 = var0->GetCombatantByIndex(var1[var10]);
            if (var11 != NULL && var8 == GetCombatantCell_020493a4((unsigned char*)var11)) {
                var9 = 1;
                break;
            }
        }
        if (!var9) {
            struct CellPosition_02048cf0 var12 = GetCellPosition_ov000_0216f74c(&var8);
            SetCombatantCell_02049390((unsigned char*)arg1, var8 & 0xff);
            struct Struct_ov000_021830d8 var13 = data_ov000_021830d8;
            var13.unknown_0_[0] = var12.x_0_;
            var13.unknown_0_[2] = var12.z_4_;
            SetCombatantCellPosition_02049bd4((unsigned char*)arg1, var13.unknown_0_);
            func_02049c60((unsigned char*)arg1, var3);
            return;
        }
    }
}

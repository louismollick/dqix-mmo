#include "Combat/FormationPosition.h"
#include <globaldefs.h>

struct Struct_02048e2c_2 {
    char unknown_0_[0x10];
    int unknown_10_[3];
    char unknown_1c_[0x4];
    unsigned int flags_20_;
    unsigned char pathCells_24_[0x10];
    unsigned char pathCellCount_34_;
    char unknown_35_[0x3];
    int pathProgress_38_;
    unsigned short pathSpeedScale_3c_;
    char unknown_3e_[0x2];
    int pathStart_40_[3];
};

struct Struct_02048e2c {
    char unknown_0_[0x13c];
    Struct_02048e2c_2 *pBattleState_13c_;
    Struct_02048e2c_2 *inline_02048e2c() const { return pBattleState_13c_; }
};

static inline CellPosition_02048cf0 inline_02048e2c_2(const int &arg0) {
    return GetCellPosition_ov000_0216f74c(const_cast<int *>(&arg0));
}

// USA: func_02048e2c
extern "C" ARM void func_02048e2c(Struct_02048e2c *arg0) {
    if (arg0->pBattleState_13c_ == 0) {
        return;
    }

    {
        Struct_02048e2c_2 *var0  = arg0->pBattleState_13c_;
        unsigned char var1 = var0->pathCells_24_[0];
        int var2;
        int var3 = 1;
        var2      = var3;
        while (var2 < arg0->pBattleState_13c_->pathCellCount_34_) {
            const unsigned char *var4 = var0->pathCells_24_;
            var4 += var2;
            unsigned char var5 = *var4;
            if (var1 != var5) {
                arg0->inline_02048e2c()->pathCells_24_[var3] = var5;
                var0                               = arg0->pBattleState_13c_;
                var3++;
                var1 = var0->pathCells_24_[var2];
            }
            var2++;
        }
        var0->pathCellCount_34_ = var3;
    }

    if (arg0->pBattleState_13c_->pathCellCount_34_ <= 1) {
        arg0->pBattleState_13c_->pathCellCount_34_ = 0;
        return;
    }

    for (;;) {
        CellPosition_02048cf0 var6 = inline_02048e2c_2(arg0->pBattleState_13c_->pathCells_24_[1]);
        int var7                  = var6.x_0_;
        int var8                  = var6.z_4_;
        if (arg0->pBattleState_13c_->pathStart_40_[0] == var7 && arg0->pBattleState_13c_->pathStart_40_[2] == var8) {
            arg0->pBattleState_13c_->pathCellCount_34_--;
            if (arg0->pBattleState_13c_->pathCellCount_34_ <= 1) {
                arg0->pBattleState_13c_->pathCellCount_34_ = 0;
                return;
            }
            for (int var9 = 1; var9 < arg0->pBattleState_13c_->pathCellCount_34_; var9++) {
                arg0->pBattleState_13c_->pathCells_24_[var9] = arg0->pBattleState_13c_->pathCells_24_[var9 + 1];
            }
        } else {
            arg0->pBattleState_13c_->flags_20_ |= 0x10;
            return;
        }
    }
}

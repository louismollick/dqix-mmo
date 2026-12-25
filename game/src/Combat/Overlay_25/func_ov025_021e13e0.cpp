#include <globaldefs.h>

struct Struct_ov025_021e13e0_3 {
    char unknown_0_[0x10];
    unsigned int unknown_10_;
};

struct Struct_ov025_021e13e0 {
    unsigned short unknown_0_;
    char unknown_2_[0x146];
    Struct_ov025_021e13e0_3* unknown_148_;
};

struct Struct_ov025_021e13e0_2 {
    unsigned char unknown_0_;
    unsigned char cellMark_1_;
    char unknown_2_[6];
    Struct_ov025_021e13e0* pCombatant_8_;
};

extern "C" unsigned int GetCombatantCell_020493a4(unsigned char*);
extern "C" unsigned int GetCombatantReservedCell_020493ec(unsigned char*);
extern "C" void MarkSurroundingCells_ov025_021e12f8(unsigned char* cellMap, int cell, int cellMark, unsigned char ringCount, int firstRing, int currentRing);

static inline void inline_ov025_021e13e0(unsigned char* arg0, unsigned int arg1, unsigned char arg2) {
    if (arg1 < 0x51) {
        arg0[arg1] = arg2;
    }
}

// USA: func_ov025_021e13e0
extern "C" ARM void func_ov025_021e13e0(unsigned char* arg0, Struct_ov025_021e13e0_2* arg1) {
    if (arg1 == 0 || arg1->pCombatant_8_ == 0) {
        return;
    }
    unsigned int var0 = GetCombatantCell_020493a4((unsigned char*)arg1->pCombatant_8_);
    if (var0 < 0x51) {
        inline_ov025_021e13e0(arg0, var0, arg1->cellMark_1_);
    }
    var0 = GetCombatantReservedCell_020493ec((unsigned char*)arg1->pCombatant_8_);
    if (var0 < 0x51) {
        inline_ov025_021e13e0(arg0, var0, arg1->cellMark_1_);
    }
    Struct_ov025_021e13e0* var1 = arg1->pCombatant_8_;
    if (!(var1->unknown_0_ & 0x400) || var1->unknown_148_ == 0) {
        return;
    }
    unsigned int var2 = (var1->unknown_148_->unknown_10_ << 1) >> 30;
    if (var2 == 0) {
        return;
    }
    MarkSurroundingCells_ov025_021e12f8(arg0, var0, arg1->cellMark_1_, var2, 0, 0);
}

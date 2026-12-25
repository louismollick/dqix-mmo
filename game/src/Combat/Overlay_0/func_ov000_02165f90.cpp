#include <globaldefs.h>

struct Struct_ov000_02165f90 { char unknown_0_[8]; };

struct Struct_ov000_02165f90_2 {
    unsigned short monsterId_0_;
    Struct_ov000_02165f90 enemySlots_2_;
    unsigned char enemyCounts_a_;
    unsigned char unknown_b_;
    unsigned char nextActionSlot_c_;
    Struct_ov000_02165f90 replacedEnemySlots_d_;
    unsigned char replacedEnemyCount_15_;
    unsigned char unknown_16_;
    unsigned char unknown_17_;
};

// USA: func_ov000_02165f90
extern "C" ARM void func_ov000_02165f90(struct Struct_ov000_02165f90_2* arg0, struct Struct_ov000_02165f90_2* arg1) {
    arg0->monsterId_0_ = arg1->monsterId_0_;
    arg0->enemySlots_2_ = arg1->enemySlots_2_;
    arg0->enemyCounts_a_ = arg1->enemyCounts_a_;
    arg0->unknown_b_ = arg1->unknown_b_;
    arg0->nextActionSlot_c_ = arg1->nextActionSlot_c_;
    arg0->replacedEnemySlots_d_ = arg1->replacedEnemySlots_d_;
    arg0->replacedEnemyCount_15_ = arg1->replacedEnemyCount_15_;
    arg0->unknown_16_ = arg1->unknown_16_;
    arg0->unknown_17_ = arg1->unknown_17_;
}

#include <globaldefs.h>

struct Struct_ov017_021d2d00 {
    unsigned char messageKind_0_;
    unsigned char recoveryKind_1_;
    unsigned char extraRecoveryKind_2_;
    signed char unknown_3_;
    unsigned char memberObjectIndex_4_;
    unsigned char memberObjectIndex_5_;
    unsigned char memberObjectIndex_6_;
    signed char memberCount_7_;
    unsigned short recoveryAmounts_8_;
    unsigned short recoveryAmounts_a_;
    unsigned short recoveryAmounts_c_;
    signed char senderIndex_e_;
};

// USA: func_ov017_021d2d00
extern "C" ARM void func_ov017_021d2d00(Struct_ov017_021d2d00* arg0, Struct_ov017_021d2d00* arg1) {
    arg0->messageKind_0_ = arg1->messageKind_0_;
    arg0->recoveryKind_1_ = arg1->recoveryKind_1_;
    arg0->extraRecoveryKind_2_ = arg1->extraRecoveryKind_2_;
    arg0->unknown_3_ = arg1->unknown_3_;
    arg0->memberObjectIndex_4_ = arg1->memberObjectIndex_4_;
    arg0->memberObjectIndex_5_ = arg1->memberObjectIndex_5_;
    arg0->memberObjectIndex_6_ = arg1->memberObjectIndex_6_;
    arg0->memberCount_7_ = arg1->memberCount_7_;
    arg0->recoveryAmounts_8_ = arg1->recoveryAmounts_8_;
    arg0->recoveryAmounts_a_ = arg1->recoveryAmounts_a_;
    arg0->recoveryAmounts_c_ = arg1->recoveryAmounts_c_;
    arg0->senderIndex_e_ = arg1->senderIndex_e_;
}

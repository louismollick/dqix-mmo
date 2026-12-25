#include <globaldefs.h>

struct Struct_02013018 {
    unsigned short id_0_;
    unsigned short flags_2_;
    signed char alpha_4_0_ : 7;
    signed char unknown_4_7_ : 1;
    char unknown_5_;
    unsigned short rotation_6_;
    unsigned int positionX_8_;
    unsigned int positionY_c_;
    unsigned int positionZ_10_;
    unsigned int scaleX_14_;
    unsigned int scaleY_18_;
    unsigned int scaleZ_1c_;
    unsigned int pPlacement_20_;
    unsigned int pResource_24_;
    unsigned int pParent_28_;
    unsigned int pFirstChild_2c_;
    unsigned int pNextSibling_30_;
    unsigned short unknown_34_;
    unsigned short unknown_36_;
    unsigned short currentRotation_38_;
    char unknown_3a_[0x54 - 0x3a];
    unsigned int pObject3D_54_;
    unsigned int lowerMarginX_58_;
    unsigned int lowerMarginY_5c_;
    unsigned int lowerMarginZ_60_;
    unsigned int upperMarginX_64_;
    unsigned int upperMarginY_68_;
    unsigned int upperMarginZ_6c_;
};

// USA: func_02013018
extern "C" ARM void func_02013018(struct Struct_02013018 *arg0) {
    arg0->id_0_ = 0xffff;
    arg0->flags_2_ = 0;
    arg0->alpha_4_0_ = 0x1f;
    arg0->unknown_4_7_ = 0;
    arg0->pPlacement_20_ = 0;
    arg0->pResource_24_ = 0;
    arg0->positionX_8_ = 0;
    arg0->positionY_c_ = 0;
    arg0->positionZ_10_ = 0;
    arg0->rotation_6_ = 0;
    arg0->scaleX_14_ = 0x1000;
    arg0->scaleY_18_ = 0x1000;
    arg0->scaleZ_1c_ = 0x1000;
    arg0->pParent_28_ = 0;
    arg0->pFirstChild_2c_ = 0;
    arg0->pNextSibling_30_ = 0;
    arg0->pObject3D_54_ = 0;
    arg0->unknown_34_ = 0;
    arg0->unknown_36_ = 0;
    arg0->currentRotation_38_ = 0;
    arg0->lowerMarginX_58_ = 0;
    arg0->lowerMarginY_5c_ = 0;
    arg0->lowerMarginZ_60_ = 0;
    arg0->upperMarginX_64_ = 0;
    arg0->upperMarginY_68_ = 0;
    arg0->upperMarginZ_6c_ = 0;
}

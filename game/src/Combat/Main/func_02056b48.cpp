#include <globaldefs.h>

extern "C" void Mat4x3_WriteIdentity(void* arg0);

struct Struct_02056b48 {
    unsigned char unknown_0_[0x04];
    int age_4_;
    int lifetime_8_;
    unsigned char unknown_c_[0x04];
    int unknown_10_;
    int unknown_14_;
    int unknown_18_;
    int unknown_1c_;
    int unknown_20_;
    int unknown_24_;
    unsigned char unknown_28_[0x10];
    unsigned char unknown_38_;
    unsigned char unknown_39_[0x03];
    unsigned short keyframeIndex_3c_;
    unsigned char unknown_3e_[0x0e];
    int sizeXStep_4c_;
    int sizeYStep_50_;
    int sizeZStep_54_;
    int unknown_58_;
    unsigned short sizeXKeyIndex_5c_;
    unsigned short sizeYKeyIndex_5e_;
    unsigned short sizeZKeyIndex_60_;
    unsigned short unknown_62_;
    int sizeScaleSteps_64_[3];
    int angleSteps_70_[3];
    int offsetSteps_7c_[3];
    unsigned short sizeScaleKeyIndices_88_[3];
    unsigned short angleKeyIndices_8e_[3];
    unsigned short offsetKeyIndices_94_[3];
    int spawnRateStep_9c_;
    unsigned short spawnRateKeyIndex_a0_;
    unsigned char unknown_a2_[0x02];
    int unknown_a4_[3];
    int baseDirectionSteps_b0_[3];
    unsigned short unknown_bc_[3];
    unsigned short baseDirectionKeyIndex_c2_;
    unsigned char unknown_c4_[0x24];
    unsigned int transform_e8_[12];
    int sizeX_118_;
    int sizeY_11c_;
    int sizeZ_120_;
    int unknown_124_;
    int sizeScale_128_[3];
    int angles_134_[3];
    int offset_140_[3];
    unsigned char unknown_14c_[0x04];
    int spawnTimer_150_;
    unsigned char unknown_154_[0x04];
    int unknown_158_[3];
    int baseDirection_164_[3];
};

// USA: func_02056b48
extern "C" ARM void func_02056b48(struct Struct_02056b48* arg0) {
    arg0->unknown_38_ = 0;
    arg0->age_4_ = 0;
    arg0->lifetime_8_ = 0;
    arg0->unknown_10_ = 0;
    arg0->unknown_14_ = 0;
    arg0->unknown_18_ = 0;
    arg0->unknown_1c_ = 0;
    arg0->unknown_20_ = 0;
    arg0->unknown_24_ = 0;
    arg0->keyframeIndex_3c_ = 0;
    arg0->sizeXStep_4c_ = 0;
    arg0->sizeYStep_50_ = 0;
    arg0->sizeZStep_54_ = 0;
    arg0->unknown_58_ = 0;
    arg0->sizeX_118_ = 0;
    arg0->sizeY_11c_ = 0;
    arg0->sizeZ_120_ = 0;
    arg0->unknown_124_ = 0;
    arg0->sizeXKeyIndex_5c_ = 0;
    arg0->sizeYKeyIndex_5e_ = 0;
    arg0->sizeZKeyIndex_60_ = 0;
    arg0->unknown_62_ = 0;
    arg0->spawnRateStep_9c_ = 0;
    arg0->spawnRateKeyIndex_a0_ = 0;
    arg0->spawnTimer_150_ = 0;

    for (int var0 = 0; var0 < 3; var0++) {
        arg0->sizeScale_128_[var0] = 0;
        arg0->angles_134_[var0] = 0;
        arg0->offset_140_[var0] = 0;
        arg0->sizeScaleSteps_64_[var0] = 0;
        arg0->angleSteps_70_[var0] = 0;
        arg0->offsetSteps_7c_[var0] = 0;
        arg0->sizeScaleKeyIndices_88_[var0] = 0;
        arg0->angleKeyIndices_8e_[var0] = 0;
        arg0->offsetKeyIndices_94_[var0] = 0;
    }

    for (int var1 = 0; var1 < 3; var1++) {
        arg0->unknown_158_[var1] = 0;
        arg0->baseDirection_164_[var1] = 0;
        arg0->unknown_a4_[var1] = 0;
        arg0->baseDirectionSteps_b0_[var1] = 0;
        arg0->unknown_bc_[var1] = 0;
    }

    arg0->baseDirectionKeyIndex_c2_ = 0;
    Mat4x3_WriteIdentity(&arg0->transform_e8_);
}
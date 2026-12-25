#include <globaldefs.h>
#include "Graphics/LightingManager.h"

extern "C" void* GetZone3D_02012fe4(void);

struct Struct_0201f170 {
    short unknown_0_;
    unsigned char unknown_2_;
    char unknown_3_[0x8 - 0x3];
    struct Struct_0201f170* unknown_8_;
};

struct Struct_0201ec00 {
    struct Struct_0201f170* unknown_0_;
    int unknown_4_;
};

struct Struct_0201f2cc_2 {
    short unknown_0_;
    short unknown_2_;
    char unknown_4_[0x20 - 0x4];
};

struct Struct_0201f2cc {
    struct Struct_0201ec00 unknown_0_;
    char unknown_8_[0xc - 0x8];
    struct Struct_0201f2cc_2* unknown_c_;
    int unknown_10_;
};

extern "C" struct Struct_0201f2cc_2* func_0201f2cc(struct Struct_0201f2cc* arg0, int arg1);
extern "C" struct Struct_0201f170* func_0201f170(struct Struct_0201ec00* arg0, int arg1);

struct Struct_ov001_021601f8_3 {
    char unknown_0_[0x54];
    Nitro3DModel* rawInternalModel_54_;
};

struct Struct_ov001_021601f8_4 {
    char unknown_0_[0x8];
    struct Struct_ov001_021601f8_3* pModel_8_;
};

struct Struct_ov001_021601f8_5 {
    short unknown_0_;
    unsigned short unknown_2_;
    union {
        struct Struct_ov001_021601f8_3* pModel_4_;
        struct Struct_ov001_021601f8_4* pObject3D_4_;
    };
};

struct Struct_ov001_021601f8 {
    unsigned short id_0_;
    char unknown_2_[0x24 - 0x2];
    struct Struct_ov001_021601f8_5* pResource_24_;
    char unknown_28_[0x2c - 0x28];
    struct Struct_ov001_021601f8* pFirstChild_2c_;
    struct Struct_ov001_021601f8* pNextSibling_30_;
};

struct Struct_ov001_021601f8_2 {
    char unknown_0_[0x98];
    int timeOfDayIndex_98_;
};

// USA: ApplyLightingToModelTree_ov001_021601f8
extern "C" ARM void ApplyLightingToModelTree_ov001_021601f8(struct Struct_ov001_021601f8* entry, struct Struct_0201f2cc* arg1) {
    GetZone3D_02012fe4();
    LightingManager* lightingManager = LightingManager::GetInstance();
    struct Struct_ov001_021601f8_5* resource = entry->pResource_24_;
    int timeOfDayIndex = ((struct Struct_ov001_021601f8_2*)lightingManager)->timeOfDayIndex_98_;
    struct Struct_0201f2cc_2* var3 = func_0201f2cc(arg1, entry->id_0_);
    struct Struct_0201f170* var4 = func_0201f170(&arg1->unknown_0_, var3->unknown_2_);
    struct Struct_0201f170* var5 = var4->unknown_8_;
    while (var5 != NULL) {
        if (var5->unknown_0_ == timeOfDayIndex) {
            var4 = var5;
            break;
        }
        var5 = var5->unknown_8_;
    }

    if (resource != NULL) {
        if (resource->unknown_0_ == 0 && resource->pModel_4_ != NULL && resource->pModel_4_->rawInternalModel_54_ != NULL && !(resource->unknown_2_ & 1)) {
            if (var4 != NULL && !(var4->unknown_2_ & 0x20)) {
                lightingManager->ModelTransformTintBrightnessContrast(resource->pModel_4_->rawInternalModel_54_);
                resource->unknown_2_ |= 1;
            }
        } else if (resource->unknown_0_ == 2 && resource->pObject3D_4_ != NULL && resource->pObject3D_4_->pModel_8_ != NULL && resource->pObject3D_4_->pModel_8_->rawInternalModel_54_ != NULL &&
                   !(resource->unknown_2_ & 1)) {
            if (var4 != NULL && !(var4->unknown_2_ & 0x20)) {
                lightingManager->ModelTransformTintBrightnessContrast(resource->pObject3D_4_->pModel_8_->rawInternalModel_54_);
                resource->unknown_2_ |= 1;
            }
        }
    }

    if (entry->pFirstChild_2c_ != NULL) {
        ApplyLightingToModelTree_ov001_021601f8(entry->pFirstChild_2c_, arg1);
    }
    if (entry->pNextSibling_30_ != NULL) {
        ApplyLightingToModelTree_ov001_021601f8(entry->pNextSibling_30_, arg1);
    }
}

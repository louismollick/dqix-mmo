#include <globaldefs.h>

#include "Graphics/Vector.h"
#include "World/Object3D.h"

struct Struct_ov025_021df864_2 {
    unsigned char stepIndex_0_;
    unsigned char alpha_1_;
};

struct Struct_ov025_021df864 {
    Object3D partyModel_0_;
    Object3D otherModel_ac_;
    Vector3fix step_158_;
    Vector3fix startPosition_164_;
    int unknown_170_;
    unsigned char objectIndex_174_;
    char unknown_175_;
    Struct_ov025_021df864_2 entries_176_[10];
};

// USA: DrawTargetArrows_ov025_021df864
extern "C" ARM void DrawTargetArrows_ov025_021df864(Struct_ov025_021df864* targetArrows) {
    int i;
    int isPartyMember;
    if (targetArrows->objectIndex_174_ <= 3) {
        isPartyMember = 1;
    } else {
        isPartyMember = 0;
    }
    if (isPartyMember) {
        for (i = 0; i < 10; i++) {
            Struct_ov025_021df864_2* partyEntry = &targetArrows->entries_176_[i];
            if (partyEntry->alpha_1_ != 0) {
                Vector3fix partyPosition;
                Vector3fixMultiplyScalar(&targetArrows->step_158_, partyEntry->stepIndex_0_ << 12, &partyPosition);
                Vector3fix_Add(&targetArrows->startPosition_164_, &partyPosition, &partyPosition);
                partyPosition.y = 0x400;
                Object3D* partyModel = &targetArrows->partyModel_0_;
                partyModel->position_ = partyPosition;
                partyModel->SetInheritedAlpha(partyEntry->alpha_1_);
                partyModel->DrawMeshWithMaterial(true, 0, 0, 1);
            }
        }
    } else {
        for (i = 0; i < 10; i++) {
            Struct_ov025_021df864_2* otherEntry = &targetArrows->entries_176_[i];
            if (otherEntry->alpha_1_ != 0) {
                Vector3fix otherPosition;
                Vector3fixMultiplyScalar(&targetArrows->step_158_, otherEntry->stepIndex_0_ << 12, &otherPosition);
                Vector3fix_Add(&targetArrows->startPosition_164_, &otherPosition, &otherPosition);
                otherPosition.y = 0x400;
                Object3D* otherModel = &targetArrows->otherModel_ac_;
                otherModel->position_ = otherPosition;
                otherModel->SetInheritedAlpha(otherEntry->alpha_1_);
                otherModel->DrawMeshWithMaterial(true, 0, 0, 1);
            }
        }
    }
}

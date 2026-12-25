#include <globaldefs.h>
#include "Graphics/Vector.h"
#include "Resource/GameResources.h"
#include "World/Object3D.h"

struct Struct_ov017_0218dfd8 {
    Object3D obj3D_0_;
#if defined(jpn)
    char unknown_ac_[0x180 - sizeof(Object3D)];
#else
    char unknown1_ac_[0x18c - sizeof(Object3D)];
#endif
    unsigned int memberFlags_18c_;
};

struct PotOrBarrel_0201777c {
    char unknown_0_[0x2];
    short unknown_2_;
    char unknown_4_[0x20];
    Vector3fix position_24_;
    char unknown_30_[0x368 - 0x30];
};

struct Zone3D_02017098 {
#if defined(jpn)
    char unknown_0_[0x496];
#else
    char unknown1_0_[0x476];
#endif
    unsigned char potOrBarrelCount_476_;
    char unknown_477_[0x1];
    PotOrBarrel_0201777c* pPotsOrBarrels_478_;
};

struct Struct_ov017_0218dfd8_2 {
    unsigned char kind_0_;
    unsigned char unknown_1_;
    short targetIndex_2_;
    unsigned char unknown_4_[4];
    PotOrBarrel_0201777c* pPotOrBarrel_8_;
    int unknown_c_;
    short angleOffset_10_;
    unsigned short unknown_12_;
};

struct Struct_ov017_0218dfd8_3 {
    unsigned char unknown_0_[3];
    unsigned char isRunning_3_;
};

extern "C" Zone3D_02017098* GetZone3D_02012fe4(void);
extern "C" PotOrBarrel_0201777c* GetPotOrBarrel_0201777c(Zone3D_02017098* zone, int index);
extern "C" unsigned int func_02039dcc(unsigned char* arg0);
struct Struct_ov009_0218aa28;
extern "C" short GetAbsoluteAngleToTarget_ov017_021a4754(Vector3fix*, int, Vector3fix*);
extern "C" int IsQueueEmpty_02046b08(void** queue);
extern "C" int IsPerformingGesture_020535c8(signed char* gameObject);
extern "C" void ResetInteractionPrompt_ov017_0219a674(unsigned char* prompt);
extern "C" void SubmitInteractionPrompt_ov017_0219b33c(GameResources* gameResources, Struct_ov017_0218dfd8_2* candidate);

// USA: UpdatePotOrBarrelContact_ov017_0218dfd8
extern "C" ARM int UpdatePotOrBarrelContact_ov017_0218dfd8(Struct_ov017_0218dfd8* object) {
    GameResources* gameResources = GetGameResources();
    if (((Struct_ov017_0218dfd8_3*)gameResources->unknown_ptr_array_36fc[4])->isRunning_3_ != 0) {
        return 0;
    }
    Vector3fix position = object->obj3D_0_.position_;
    int isTouching = 0;
    Zone3D_02017098* zone = GetZone3D_02012fe4();
    PotOrBarrel_0201777c* potOrBarrel = GetPotOrBarrel_0201777c(zone, 0);
    if (potOrBarrel == NULL) {
        return 0;
    }
    int contactDistance = object->obj3D_0_.GetRadius() / 2 + 0x800;
    int smallestAngleOffset = 0x3244;
    int facedIndex = -1;
    PotOrBarrel_0201777c* facedPotOrBarrel = NULL;
    for (int i = 0; i < zone->potOrBarrelCount_476_; potOrBarrel++, i++) {
        if (potOrBarrel->unknown_2_ != 0) {
            continue;
        }
        Vector3fix flatPosition = position;
        Vector3fix flatPotOrBarrelPosition = potOrBarrel->position_24_;
        if (fix32abs(flatPosition.y - flatPotOrBarrelPosition.y) >= 0x1000) {
            continue;
        }
        flatPosition.y = 0;
        flatPotOrBarrelPosition.y = 0;
        int distance = Vector3fix_Distance(&flatPosition, &flatPotOrBarrelPosition);
        if (distance < contactDistance) {
            if (!func_02039dcc((unsigned char*)object)) {
                Vector3fix pushOffset;
                Vector3fix_Subtract(&flatPosition, &flatPotOrBarrelPosition, &pushOffset);
                Vector3fix_Normalize(&pushOffset, &pushOffset);
                Vector3fixMultiplyScalar(&pushOffset, contactDistance, &pushOffset);
                Vector3fix_Add(&flatPotOrBarrelPosition, &pushOffset, &flatPosition);
                position.x = flatPosition.x;
                position.z = flatPosition.z;
                object->obj3D_0_.position_ = position;
            }
            isTouching = 1;
        }
        if (distance < contactDistance + 0x400) {
            int angleOffset = GetAbsoluteAngleToTarget_ov017_021a4754(&position, (short)object->obj3D_0_.rotation_.y, &flatPotOrBarrelPosition);
            if (angleOffset < smallestAngleOffset) {
                smallestAngleOffset = angleOffset;
                facedIndex = i;
                facedPotOrBarrel = potOrBarrel;
            }
        }
    }
    void** queue = (void**)gameResources->unknown_ptr_array_36fc[0];
    if (facedPotOrBarrel != NULL && IsQueueEmpty_02046b08(queue) != 0 &&
        IsPerformingGesture_020535c8((signed char*)object) == 0 && !(object->memberFlags_18c_ & 0x40) && smallestAngleOffset < 0xc91) {
        Struct_ov017_0218dfd8_2 potOrBarrelPrompt;
        ResetInteractionPrompt_ov017_0219a674((unsigned char*)&potOrBarrelPrompt);
        potOrBarrelPrompt.kind_0_ = 5;
        potOrBarrelPrompt.angleOffset_10_ = smallestAngleOffset;
        potOrBarrelPrompt.pPotOrBarrel_8_ = facedPotOrBarrel;
        potOrBarrelPrompt.targetIndex_2_ = facedIndex;
        SubmitInteractionPrompt_ov017_0219b33c(gameResources, &potOrBarrelPrompt);
    }
    return isTouching;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}

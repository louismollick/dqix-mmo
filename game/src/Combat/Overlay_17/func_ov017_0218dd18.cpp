#include <globaldefs.h>
#include "Graphics/Vector.h"
#include "World/Object3D.h"

struct Struct_ov017_0218dd18_3 {
    Vector3fix offset_0_;
    fix32_t radius_c_;
};

struct Struct_ov017_0218dd18 {
    char unknown_0_[0x5c];
    Struct_ov017_0218dd18_3* pCollisionCircle_5c_;
};

struct Struct_ov017_0218dd18_2 {
    unsigned int flags_0_;
    char unknown_4_[0x14];
    Object3D* pModelObject_18_;
};

extern "C" Vector3fix GetNPCPosition_020406f8(Struct_ov017_0218dd18_2* outPosition);
struct NPC_0203e0a0;
extern "C" Struct_ov017_0218dd18* GetNPCPlacement_02040538(NPC_0203e0a0*);
struct NPC_0203d028_15;
extern "C" void SetNPCPosition_02040774(NPC_0203d028_15*, int, int, int);
extern "C" unsigned int func_02039dcc(unsigned char* arg0);

// USA: CollideObjectWithNPC_ov017_0218dd18
extern "C" ARM int CollideObjectWithNPC_ov017_0218dd18(Object3D* object, Struct_ov017_0218dd18_2* npc, int isNPCPushed) {
    Vector3fix objectPosition = object->position_;
    Vector3fix npcPosition = GetNPCPosition_020406f8(npc);
    if (fix32abs(npcPosition.y - objectPosition.y) >= 0x2000) {
        return 0;
    }
    int objectRadius = object->GetRadius() * 0.5f;
    int npcRadius = 0x800;
    if (npc->pModelObject_18_ != NULL) {
        npcRadius = npc->pModelObject_18_->GetRadius() / 2;
    }
    Struct_ov017_0218dd18_3* collisionCircle = GetNPCPlacement_02040538((NPC_0203e0a0*)npc)->pCollisionCircle_5c_;
    if (collisionCircle != NULL) {
        npcRadius = collisionCircle->radius_c_;
        Vector3fix_Add(&npcPosition, &collisionCircle->offset_0_, &npcPosition);
    }
    int contactDistance = objectRadius + npcRadius;
    if (contactDistance == 0) {
        return 0;
    }
    if (contactDistance < fix32abs(objectPosition.x - npcPosition.x)) {
        return 0;
    }
    if (contactDistance < fix32abs(objectPosition.z - npcPosition.z)) {
        return 0;
    }
    npcPosition.y = objectPosition.y;
    int distance = Vector3fix_Distance(&objectPosition, &npcPosition);
    if (contactDistance < distance) {
        return 0;
    }
    if (npc->flags_0_ & 0x40000) {
        return 0;
    }
    if (!func_02039dcc((unsigned char*)object)) {
        if (isNPCPushed) {
            contactDistance -= (int)(0.2f * (object->GetRadius() * 0.5f));
            if (contactDistance < distance) {
                return 0;
            }
            Vector3fix npcOffset;
            Vector3fix_Subtract(&npcPosition, &objectPosition, &npcOffset);
            Vector3fixMultiplyScalar(&npcOffset, fix32_Divide(contactDistance, distance), &npcOffset);
            Vector3fix_Add(&objectPosition, &npcOffset, &npcPosition);
            SetNPCPosition_02040774((NPC_0203d028_15*)npc, npcPosition.x, npcPosition.y, npcPosition.z);
        } else {
            Vector3fix objectOffset;
            Vector3fix_Subtract(&objectPosition, &npcPosition, &objectOffset);
            if (distance < objectRadius) {
                distance = objectRadius;
            }
            Vector3fixMultiplyScalar(&objectOffset, fix32_Divide(contactDistance, distance), &objectOffset);
            Vector3fix_Add(&npcPosition, &objectOffset, &objectPosition);
            object->position_ = objectPosition;
        }
    }
    return 1;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}

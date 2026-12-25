#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int func_020795cc(unsigned char* arg0);
struct Vector3i;
int fix32ReduceAngle0To2Pi(int arg);
struct Struct_02033834;
extern "C" void SetFacingInstantly_02033874(struct Struct_02033834* object, int angle);

struct Struct_0207964c {
    char unknown_0_[0xc1];
    unsigned char unknown_c1_0_ : 2;
};

// USA: PlaceSummonedMonsterBeforeMember_0207964c
extern "C" ARM void PlaceSummonedMonsterBeforeMember_0207964c(unsigned char* monster) {
    if (monster[0x17d] & 8) {
        GameState* gameState = GameState::GetInstance();
        int memberIndex = func_020795cc(monster);
        unsigned char* member = (unsigned char*)gameState->GetPartyMemberByIndex(memberIndex);
        if (member != NULL) {
            if (!(((struct Struct_0207964c*)member)->unknown_c1_0_ & 1)) {
                int distance = ((Object3D*)member)->GetRadius() / 4 + ((Object3D*)monster)->GetRadius() / 2;
                Vector3fix position = ((Object3D*)member)->GetPointInFront(distance);
                int angle = *(int*)(member + 0x54) + 0x3244;
                int facing = fix32ReduceAngle0To2Pi(angle);
                *(Vector3i*)((int*)(monster + 0x44)) = *(Vector3i const*)((int*)&position);
                SetFacingInstantly_02033874((struct Struct_02033834*)monster, facing);
            }
        }
    }
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}

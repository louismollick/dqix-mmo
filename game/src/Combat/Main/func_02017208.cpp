#include <globaldefs.h>
#if defined(jpn)
enum { Enum_02017208_1142 = 0x496 };
#else
enum { Enum_02017208_1142 = 0x476 };
#endif
#include "GameState/GameState.h"

struct Struct_ov009_0218aa28 { int unknown_0_; int unknown_4_; int unknown_8_; };
struct Vector3i;

struct Struct_02017208 {
    char unknown_0_[0x1c];
    struct Struct_ov009_0218aa28 position_1c_;
    char unknown_28_[0x88 - 0x1c - 0xc];
};

struct Struct_02017208_2 {
    short unknown_0_;
    short state_2_;
    short breakTicks_4_;
    char unknown_6_[0x118 - 6];
    struct Struct_02017208 pieces_118_[4];
    struct Struct_ov009_0218aa28 pieceVelocities_338_[4];
};

struct Struct_02015438_2 {
    char unknown_0_[Enum_02017208_1142];
    unsigned char potOrBarrelCount_476_;
    char unknown_477_[1];
    struct Struct_02017208_2* pPotsOrBarrels_478_;
};

// USA: UpdatePotsAndBarrels_02017208
extern "C" ARM void UpdatePotsAndBarrels_02017208(struct Struct_02015438_2* zone) {
    unsigned int tickCount;
    int i;
    struct Struct_02017208_2* potOrBarrel;
    int j;
    int k;

    tickCount = GameState::GetInstance()->GetTickCount();

    for (i = 0; i < zone->potOrBarrelCount_476_; i++) {
        potOrBarrel = &zone->pPotsOrBarrels_478_[i];
        if (potOrBarrel->state_2_ == -1) continue;
        for (j = 0; j < tickCount; j++) {
            if (potOrBarrel->state_2_ == 3) {
                potOrBarrel->breakTicks_4_++;
                if (potOrBarrel->breakTicks_4_ > 20) {
                    potOrBarrel->state_2_ = -1;
                } else {
                    for (k = 0; k < 4; k++) {
                        struct Struct_ov009_0218aa28 position;
                        struct Struct_02017208* piece = &potOrBarrel->pieces_118_[k];
                        Vector3fix_Add((const Vector3fix*)&piece->position_1c_, (const Vector3fix*)&potOrBarrel->pieceVelocities_338_[k], (Vector3fix*)&position);
                        *(Vector3i*)((int*)&piece->position_1c_) = *(Vector3i const*)((int*)&position);
                        potOrBarrel->pieceVelocities_338_[k].unknown_4_ -= 0x40;
                    }
                }
            }
        }
    }
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}

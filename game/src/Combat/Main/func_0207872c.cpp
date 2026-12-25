#include <globaldefs.h>

extern "C" int PlaceSummonedMonsterBeforeMember_0207964c(void* monster);

struct Struct_02033b68 {
    char unknown_0_[0xbe];
    unsigned char motion_be_;
    unsigned char previousMotion_bf_;
};
extern "C" void SetMotionIfDifferent_02033b68(struct Struct_02033b68* object, int motion);

// USA: UpdateFieldMonsterBattleState_0207872c
extern "C" ARM int UpdateFieldMonsterBattleState_0207872c(struct Struct_02033b68* monster) {
    if (monster->motion_be_ != 2) {
        SetMotionIfDifferent_02033b68(monster, 2);
    }
    return PlaceSummonedMonsterBeforeMember_0207964c(monster);
}

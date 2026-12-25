#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_ov002_02154c30_5 {
    unsigned int statusFlags_0_;
    unsigned short currHP_4_;
    unsigned short currMP_6_;
};
struct Struct_ov002_02154c30 {
    unsigned char unknown_0_[0x30];
    unsigned short maxHP_30_;
    unsigned short maxMP_32_;
};
struct Struct_ov002_02154c30_2 {
#if defined(jpn)
    unsigned char unknown_0_[0x8b8];
#else
    unsigned char unknown1_0_[0x950];
#endif
    int vocation_950_;
};
struct Struct_ov002_02154c30_3 {
    unsigned char unknown_0_[0x130];
    Struct_ov002_02154c30_5 *pStatus_130_;
    Struct_ov002_02154c30 *pBaseStats_134_;
#if defined(jpn)
    unsigned char unknown_138_[0x144 - 0x138];
#else
    unsigned char unknown1_138_[0x150 - 0x138];
#endif
    Struct_ov002_02154c30_2 *pPartyMemberData_150_;
};
struct Struct_ov002_02154c30_4 {
    unsigned int statusFlags_0_;
    unsigned short currHP_4_;
    unsigned short maxHP_6_;
    unsigned short currMP_8_;
    unsigned short maxMP_a_;
    unsigned char level_c_;
    unsigned char vocation_d_;
    unsigned char unknown_e_[2];
};

extern "C" int GetLevel_0202053c(void *gameObject);

static inline int inline_ov002_02154c30_2(unsigned short *arg0) { return *arg0; }
static inline int inline_ov002_02154c30_3(unsigned int *arg0) { return *arg0; }
static inline int inline_ov002_02154c30(int *arg0) { return *arg0; }

// USA: func_ov002_02154c30
extern "C" ARM int func_ov002_02154c30(Struct_ov002_02154c30_4 *arg0) {
    int var0 = 0;
    void *var1    = GameState::GetInstance();
    Struct_ov002_02154c30_3 *var2;
    Struct_ov002_02154c30_4 *var3;
    int var4;
    for (var4 = 0; var4 < 4; var4++) {
        var2 = (Struct_ov002_02154c30_3 *)((GameState*)var1)->GetPartyMemberByIndex(var4);
        if (var2 == 0) continue;
        var3 = &arg0[var4];
        if (!(var3->currHP_4_ != inline_ov002_02154c30_2(&var2->pStatus_130_->currHP_4_) || var3->maxHP_6_ != inline_ov002_02154c30_2(&var2->pBaseStats_134_->maxHP_30_) || var3->currMP_8_ != inline_ov002_02154c30_2(&var2->pStatus_130_->currMP_6_) || var3->maxMP_a_ != inline_ov002_02154c30_2(&var2->pBaseStats_134_->maxMP_32_) ||
              var3->vocation_d_ != inline_ov002_02154c30(&var2->pPartyMemberData_150_->vocation_950_) || var3->level_c_ != GetLevel_0202053c(var2) || var3->statusFlags_0_ != inline_ov002_02154c30_3(&var2->pStatus_130_->statusFlags_0_)))
            continue;
        var3->currHP_4_   = var2->pStatus_130_->currHP_4_;
        var3->maxHP_6_   = var2->pBaseStats_134_->maxHP_30_;
        var3->currMP_8_   = var2->pStatus_130_->currMP_6_;
        var3->maxMP_a_   = var2->pBaseStats_134_->maxMP_32_;
        var3->vocation_d_   = var2->pPartyMemberData_150_->vocation_950_;
        var3->level_c_   = GetLevel_0202053c(var2);
        var3->statusFlags_0_   = var2->pStatus_130_->statusFlags_0_;
        var0 = 1;
    }
    return var0;
}

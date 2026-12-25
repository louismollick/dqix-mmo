#include <globaldefs.h>

struct Struct_ov024_021df6ec {
    char unknown_0_[0x14];
    int statusFlags_14_;
};

struct Struct_ov024_021df454_2 {
    char unknown_0_[0x138];
    struct Struct_ov024_021df6ec* pCurrentStats_138_;
};

// USA: IsDazzled_ov024_021df6ec
extern "C" ARM int IsDazzled_ov024_021df6ec(struct Struct_ov024_021df454_2* combatant) {
    return (combatant->pCurrentStats_138_->statusFlags_14_ & 0x40) != 0;
}

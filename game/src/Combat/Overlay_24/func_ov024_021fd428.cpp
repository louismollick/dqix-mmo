#include <globaldefs.h>

struct Struct_ov024_021da670_7;
extern "C" int IsParalysed_ov024_021da9b0(struct Struct_ov024_021da670_7* combatant);

struct Struct_ov024_021fd428 {
    char unknown_0_[0x661];
    unsigned char unknown_661_;
    char unknown_662_[0x668 - 0x661 - 1];
    struct Struct_ov024_021da670_7* unknown_668_;
};

extern "C" void AppendStatusCureEffect_ov024_021fd160(void* tacticAI, int statusEffect);

// USA: func_ov024_021fd428
extern "C" ARM void func_ov024_021fd428(struct Struct_ov024_021fd428* arg0) {
    if (IsParalysed_ov024_021da9b0(arg0->unknown_668_)) {
        if (!arg0->unknown_661_) {
            AppendStatusCureEffect_ov024_021fd160(arg0, 3);
        }
    }
}

#include <globaldefs.h>

struct ActionEffectList_ov024_021f6a1c;
extern "C" void AppendActionEffect_ov024_021f6a1c(struct ActionEffectList_ov024_021f6a1c* effects, void* effect);

struct Struct_ov024_021fd160 { unsigned int unknown_0_[3]; };
struct Struct_ov024_021fd160_2 {
    float amount_0_;
    unsigned char statusEffect_4_;
    unsigned char unknown_5_;
    unsigned char unknown_6_;
    unsigned char chance_7_;
    unsigned char kind_8_;
    unsigned char unknown_9_, unknown_a_, unknown_b_;
};
union Struct_ov024_021fd160_3 {
    Struct_ov024_021fd160 effectWords_0_;
    Struct_ov024_021fd160_2 effectFields_0_;
};

// USA: AppendStatusCureEffect_ov024_021fd160
extern "C" ARM void AppendStatusCureEffect_ov024_021fd160(char* tacticAI, unsigned char statusEffect) {
    union Struct_ov024_021fd160_3 effect;
    effect.effectWords_0_ = *(Struct_ov024_021fd160*)(tacticAI + 0x65c);
    short actionAmount = *(short*)(*(char**)(tacticAI + 0x64c) + 0x32);
    float amount = (float)actionAmount;
    effect.effectFields_0_.statusEffect_4_ = statusEffect;
    effect.effectFields_0_.chance_7_ = 0x64;
    effect.effectFields_0_.kind_8_ = 8;
    effect.effectFields_0_.amount_0_ = amount;
    AppendActionEffect_ov024_021f6a1c(*(struct ActionEffectList_ov024_021f6a1c**)(tacticAI + 0x658), &effect);
}

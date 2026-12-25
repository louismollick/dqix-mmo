#include <globaldefs.h>
#include <GameState/GameState.h>

struct Struct_020546c8;
struct Struct_0200ffc0;
struct Struct_0200ffd0;
struct Struct_02059720;
struct Struct_02059720_2 { char unknown_0_[3]; unsigned char isEndedByAnimation_3_; };
struct Struct_02059720_3 { char unknown_0_[0x130]; unsigned int unknown_130_; };
struct Struct_02059720_4 {
    int unknown_0_, age_4_, lifetime_8_;
    unsigned char isEndedByAnimation_c_;
    char unknown_d_[3];
    int spawnX_10_, unknown_14_, spawnZ_18_;
    char unknown_1c_[0xc];
    Struct_020546c8* pBeffResource_28_;
    unsigned char isActive_2c_, unknown_2d_, unknown_2e_, unknown_2f_;
    float unknown_30_, redStep_34_, greenStep_38_, blueStep_3c_, alphaStep_40_, scaleXStep_44_, scaleYStep_48_, angleStep_4c_;
    char unknown_50_[0x2c];
    Object3D object_7c_;
    char unknown_128_[4];
    float red_12c_, green_130_, blue_134_, alpha_138_, scaleX_13c_, scaleY_140_, angle_144_;
};
extern "C" int IsBeffParticleExpired_02059a2c(Struct_02059720*);
extern "C" void* GetBeffParticleSettings_02055108(Struct_020546c8*);
extern "C" void* GetShip_0200ffc0(Struct_0200ffc0*);
extern "C" void* GetStarflight_0200ffd0(Struct_0200ffd0*);
extern "C" void AdvanceBeffParticleColorKeys_02058750(Struct_02059720_4*);
extern "C" void AdvanceBeffParticleScaleKeys_020589b8(Struct_02059720_4*);
extern "C" void AdvanceBeffParticleAngleKeys_02058b3c(Struct_02059720_4*);

// USA: UpdateBeffParticle_02059720
extern "C" ARM void UpdateBeffParticle_02059720(Struct_02059720_4* particle) {
    if (!particle->isActive_2c_) return;
    if (IsBeffParticleExpired_02059a2c((Struct_02059720*)particle)) return;
    if (particle->object_7c_.HasAnimationStopped()) {
        Struct_02059720_2* settings = (Struct_02059720_2*)GetBeffParticleSettings_02055108(particle->pBeffResource_28_);
        if (settings->isEndedByAnimation_3_) {
            particle->isEndedByAnimation_c_ = 0;
            particle->isActive_2c_ = 0;
            return;
        }
    }
    GameState* gameState = GameState::GetInstance();
    int ticks = gameState->GetTickCount();
    particle->age_4_ += ticks;
    if (IsBeffParticleExpired_02059a2c((Struct_02059720*)particle)) {
        particle->isActive_2c_ = 0;
        return;
    }
    particle->red_12c_ += particle->redStep_34_ * (float)ticks;
    particle->green_130_ += particle->greenStep_38_ * (float)ticks;
    particle->blue_134_ += particle->blueStep_3c_ * (float)ticks;
    particle->alpha_138_ += particle->alphaStep_40_ * (float)ticks;
    if (particle->red_12c_ < 0.0f) particle->red_12c_ = 0.0f;
    if (particle->green_130_ < 0.0f) particle->green_130_ = 0.0f;
    if (particle->blue_134_ < 0.0f) particle->blue_134_ = 0.0f;
    if (particle->alpha_138_ < 0.0f) particle->alpha_138_ = 0.0f;
    if (particle->red_12c_ > 31.0f) particle->red_12c_ = 31.0f;
    if (particle->green_130_ > 31.0f) particle->green_130_ = 31.0f;
    if (particle->blue_134_ > 31.0f) particle->blue_134_ = 31.0f;
    if (particle->alpha_138_ > 31.0f) particle->alpha_138_ = 31.0f;
    particle->scaleX_13c_ += particle->scaleXStep_44_ * (float)ticks;
    particle->scaleY_140_ += particle->scaleYStep_48_ * (float)ticks;
    particle->angle_144_ += particle->angleStep_4c_ * (float)ticks;
    if (particle->angle_144_ < 0.0f) particle->angle_144_ = 360.0f;
    if (particle->angle_144_ > 360.0f) particle->angle_144_ = 0.0f;
    AdvanceBeffParticleColorKeys_02058750(particle);
    AdvanceBeffParticleScaleKeys_020589b8(particle);
    AdvanceBeffParticleAngleKeys_02058b3c(particle);
    unsigned int var3 = 0;
    if (particle->unknown_2d_) {
        Struct_02059720_3* var4 = (Struct_02059720_3*)GetShip_0200ffc0((Struct_0200ffc0*)gameState);
        if (var4) var3 = var4->unknown_130_;
    } else if (particle->unknown_2e_) {
        Struct_02059720_3* var5 = (Struct_02059720_3*)GetStarflight_0200ffd0((Struct_0200ffd0*)gameState);
        if (var5) var3 = var5->unknown_130_;
    }
    if (particle->unknown_2d_ || particle->unknown_2e_) {
        if (var3 & 1) particle->spawnX_10_ -= 0x120000;
        else if (var3 & 2) particle->spawnX_10_ += 0x120000;
        if (var3 & 4) particle->spawnZ_18_ -= 0xe0000;
        else if (var3 & 8) particle->spawnZ_18_ += 0xe0000;
    }
    particle->object_7c_.AdvanceEffects();
}

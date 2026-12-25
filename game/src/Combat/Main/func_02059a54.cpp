#include <globaldefs.h>
#include <GameState/GameState.h>
#include <NitroSDK/Graphics3D/RenderConfig.h>
#include "NitroSDK/Graphics3D/Graphics3D.h"

#if defined(jpn)
#define func_020ca528 func_020cbff4
#endif

#if defined(jpn)
#define func_0202ed74 func_0202e8e4
#endif

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif
void Nitro3D_SetModelPolygonID(Nitro3DModel* model, int id);

struct Struct_02059720;
struct Struct_020546c8;
struct Struct_02059a54 {
    char unknown_0_[5];
    unsigned char isDrawnPlain_5_;
};
struct Struct_02059a54_2 {
    int unknown_0_;
    unsigned int age_4_;
    char unknown_8_[8];
    Vector3fix spawnPosition_10_;
    char unknown_1c_[0xc];
    Struct_020546c8* pBeffResource_28_;
    unsigned char isActive_2c_;
    char unknown_2d_[0x23];
    float spawnScaleX_50_, spawnScaleY_54_;
    char unknown_58_[0x14];
    float directionX_6c_, directionY_70_, directionZ_74_, speed_78_;
    Object3D object_7c_;
    int polygonId_128_;
    float red_12c_, green_130_, blue_134_, alpha_138_, scaleX_13c_, scaleY_140_;
};
extern "C" int IsBeffParticleExpired_02059a2c(Struct_02059720*);
extern "C" Struct_02059a54* GetBeffParticleSettings_02055108(Struct_020546c8*);
extern "C" void* func_020100bc(GameState*);
extern "C" void* func_0202ed74(void*);
extern "C" void func_020ca528(void*, const void*);
extern Vector3fix data_020e7da4;
static inline Nitro3DModel* inline_02059a54(Struct_02059a54_2* arg0) { return arg0->object_7c_.pModel_->rawInternalModel_; }

// USA: DrawBeffParticle_02059a54
extern "C" ARM void DrawBeffParticle_02059a54(Struct_02059a54_2* particle) {
    if (particle->isActive_2c_ && !IsBeffParticleExpired_02059a2c((Struct_02059720*)particle)) {
        Struct_02059a54* settings = GetBeffParticleSettings_02055108(particle->pBeffResource_28_);
        int x;
        int y;
        unsigned int age;
        age = particle->age_4_;
        x = particle->spawnPosition_10_.x + (int)(4096.0f * ((float)age * (particle->directionX_6c_ * particle->speed_78_)));
        y = particle->spawnPosition_10_.y + (int)(4096.0f * ((float)age * (particle->directionY_70_ * particle->speed_78_)));
        int z = particle->spawnPosition_10_.z + (int)(4096.0f * ((float)age * (particle->directionZ_74_ * particle->speed_78_)));
        particle->object_7c_.position_.x = x;
        particle->object_7c_.position_.y = y;
        particle->object_7c_.position_.z = z;
        if (!settings->isDrawnPlain_5_) {
            Nitro3DModel* model = inline_02059a54(particle);
            int blue = (int)particle->blue_134_;
            int red = (int)particle->red_12c_;
            int green = (int)particle->green_130_;
            Nitro3D_SetModelDiffuseColor((Nitro3DModel*)(model), (unsigned short)(red | (green << 5) | (blue << 10)));
            Nitro3D_SetModelPolygonID((Nitro3DModel*)(particle->object_7c_.pModel_->rawInternalModel_), particle->polygonId_128_);
            Vector3fix position = particle->object_7c_.position_;
            Nitro3DRenderConfig::SetObjectPosition(&position);
            void* camera = func_020100bc(GameState::GetInstance());
            if (camera) {
                func_020ca528(func_0202ed74(camera), &g_nitro3DRenderConfig.objectRotationPosition);
                g_nitro3DRenderConfig.flags &= ~0xa4;
            }
            Vector3fix scale = data_020e7da4;
            scale.x = (int)((float)(int)(4096.0f * particle->scaleX_13c_) * particle->spawnScaleX_50_);
            scale.y = (int)((float)(int)(4096.0f * particle->scaleY_140_) * particle->spawnScaleY_54_);
            Nitro3DRenderConfig::SetObjectScale(&scale);
            particle->object_7c_.SetInheritedAlpha((int)particle->alpha_138_);
            particle->object_7c_.DrawSimple(true);
        } else {
            particle->object_7c_.Draw(true);
        }
    }
}

#include <globaldefs.h>
#include "GameState/GameState.h"


extern "C" void WriteBrightnessRegister_020c39a0(short* reg, int brightness);

struct Struct_ov020_0218d644 {
#if defined(jpn)
    char unknown_0_[0x478];
#else
    char unknown1_0_[0x4e8];
#endif

    float mainBrightness_4e8_;
    int mainTargetBrightness_4ec_;
    int mainFadeRemainingMs_4f0_;
    float subBrightness_4f4_;
    int subTargetBrightness_4f8_;
    int subFadeRemainingMs_4fc_;
};

// USA: UpdateSceneBrightness_ov020_0218d644
extern "C" ARM void UpdateSceneBrightness_ov020_0218d644(struct Struct_ov020_0218d644* scene) {
    int deltaTime = GameState::GetInstance()->GetEffectiveDeltaTime();
    int isMainFading = scene->mainFadeRemainingMs_4f0_ > 0;
    if (isMainFading) {
        scene->mainBrightness_4e8_ = scene->mainBrightness_4e8_ + (float)deltaTime * (((float)scene->mainTargetBrightness_4ec_ - scene->mainBrightness_4e8_) / (float)scene->mainFadeRemainingMs_4f0_);
        scene->mainFadeRemainingMs_4f0_ -= deltaTime;
        if (scene->mainFadeRemainingMs_4f0_ <= 0) {
            scene->mainBrightness_4e8_ = (float)scene->mainTargetBrightness_4ec_;
            scene->mainFadeRemainingMs_4f0_ = 0;
        }
        WriteBrightnessRegister_020c39a0((short*)0x400006c, (int)scene->mainBrightness_4e8_);
    }
    int isSubFading = scene->subFadeRemainingMs_4fc_ > 0;
    if (!isSubFading) return;
    scene->subBrightness_4f4_ = scene->subBrightness_4f4_ + (float)deltaTime * (((float)scene->subTargetBrightness_4f8_ - scene->subBrightness_4f4_) / (float)scene->subFadeRemainingMs_4fc_);
    scene->subFadeRemainingMs_4fc_ -= deltaTime;
    if (scene->subFadeRemainingMs_4fc_ <= 0) {
        scene->subBrightness_4f4_ = (float)scene->subTargetBrightness_4f8_;
        scene->subFadeRemainingMs_4fc_ = 0;
    }
    WriteBrightnessRegister_020c39a0((short*)0x400106c, (int)scene->subBrightness_4f4_);
}

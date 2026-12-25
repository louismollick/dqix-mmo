#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov020_0218d854_1252 = 0x474 };
#else
enum { Enum_ov020_0218d854_1252 = 0x4e4 };
#endif

#include "GameState/GameState.h"

struct Struct_ov020_0218d854 {
    char unknown_0_[Enum_ov020_0218d854_1252];
    int timerMs_4e4_;

    int inline_ov020_0218d854() const { return timerMs_4e4_ > 0; }
};

// USA: UpdateSceneTimer_ov020_0218d854
extern "C" ARM void UpdateSceneTimer_ov020_0218d854(struct Struct_ov020_0218d854* scene) {
    int deltaTime = GameState::GetInstance()->GetEffectiveDeltaTime();
    if (!scene->inline_ov020_0218d854()) {
        return;
    }
    scene->timerMs_4e4_ -= deltaTime;
    if (scene->timerMs_4e4_ <= 0) {
        scene->timerMs_4e4_ = 0;
    }
}

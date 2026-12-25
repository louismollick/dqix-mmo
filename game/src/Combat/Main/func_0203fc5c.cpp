#include <globaldefs.h>

struct NPCSprite_0203fc5c {
    char unknown_0_[0x40];
    float animationSpeed_40_;
};

// USA: SetNPCSpriteAnimationSpeed_0203fc5c
extern "C" ARM int SetNPCSpriteAnimationSpeed_0203fc5c(struct NPCSprite_0203fc5c* sprite, float speed) {
    if (speed <= 0.0f) {
        return 0;
    }
    sprite->animationSpeed_40_ = speed;
    return 1;
}

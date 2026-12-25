#include <globaldefs.h>

struct Struct_0203f0fc;
extern "C" ARM int FindNPCSpriteAnimation_0203f0fc(struct Struct_0203f0fc* sprite, const char* animationName);
extern "C" void SetNPCSpriteAnimation_0203f138(struct Struct_0203f0fc* sprite, int animationIndex);

struct Struct_0203ca24_2 {
    char unknown_0_[0x28];
    short slotIndex_28_;
};

// USA: SetNPCSpriteAnimationByName_0203f1e4
extern "C" ARM void SetNPCSpriteAnimationByName_0203f1e4(struct Struct_0203ca24_2* sprite, const char* animationName) {
    if (sprite->slotIndex_28_ < 0) {
        return;
    }
    SetNPCSpriteAnimation_0203f138((struct Struct_0203f0fc*)sprite,
                  FindNPCSpriteAnimation_0203f0fc((struct Struct_0203f0fc*)sprite, animationName));
}

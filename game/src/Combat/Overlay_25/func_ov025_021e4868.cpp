#include <globaldefs.h>
#include "GameState/Field3b0.h"
#include "GameState/GameState.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

struct Struct_0204a438;
extern "C" void* GetBoneCameraObject_0204a438(struct Struct_0204a438* camera);
extern "C" int GetCameraClassFlags_0202e09c(int camera);
extern "C" int CollectObjectIndicesBySelector_ov000_021820bc(void* battle, int action, int selector, int indices);
struct Struct_02059cfc_4;
struct Struct_ov008_021870e4;
extern int data_ov025_021ef988;

struct Struct_ov025_021eef58 { const char* animationNames_0_[8]; };
extern struct Struct_ov025_021eef58 gWaitSkipAnimationNames_ov025_021eef58;

struct Struct_ov025_021e4868 { char unknown_0_[8]; unsigned char selector_8_; char unknown_9_; short progressThreshold_a_; };

struct Struct_ov025_021e4868_2 {
    struct Struct_ov025_021eef58 animationNames_0_;
    int objectIndex_20_;
    char unknown_24_[0x1c];
};

#if defined(jpn)
enum { Enum_ov025_021e4868_28 = 0xc };
#else
enum { Enum_ov025_021e4868_28 = 0x1c };
#endif

// USA: RunBACTWaitForAnimationCommand_ov025_021e4868
extern "C" ARM int RunBACTWaitForAnimationCommand_ov025_021e4868(struct Struct_ov025_021e4868* command, int action, int arg2, int battle) {
    struct Struct_ov025_021e4868_2 selection;
    void* object;
    unsigned int i;

    if (*(int*)((char*)&data_ov025_021ef988 + Enum_ov025_021e4868_28) & 4) {
        return 0;
    }
    GameState* gameState = GameState::GetInstance();
    if (command->selector_8_ == 0x19) {
        void* camera = func_020100bc(gameState);
        if (GetCameraClassFlags_0202e09c((int)camera) & 0x10) {
            object = GetBoneCameraObject_0204a438((struct Struct_0204a438*)camera);
        } else {
            return 1;
        }
    } else {
        if (CollectObjectIndicesBySelector_ov000_021820bc((void*)battle, action, command->selector_8_, (int)&selection.objectIndex_20_) != 1) {
            return 1;
        }
        object = gameState->GetGameObjectByIndex(selection.objectIndex_20_);
    }
    if (!object) {
        return 1;
    }
    if (command->progressThreshold_a_ < 0x1000) {
        return *(int*)((char*)object + 0x24) >= command->progressThreshold_a_;
    }
    if (((Object3D*)((struct Struct_02059cfc_4*)object))->HasAnimationStopped() || ((Object3D*)((struct Struct_ov008_021870e4*)object))->HasAnimationReachedEnd()) {
        return 1;
    }
    if (((Object3D*)object)->GetFlag(0x40000)) {
        return 1;
    }
    if (*(unsigned char*)((char*)object + 0x19) & 1) {
        goto ReturnZero;
    }
    char* animationName = *(char**)((char*)object + 0x14);
    if (!animationName) {
        goto ReturnZero;
    }
    selection.animationNames_0_ = gWaitSkipAnimationNames_ov025_021eef58;
    {
        const char** animationNames = selection.animationNames_0_.animationNames_0_;
        for (i = 0; i < 8; i++, animationNames++) {
            if (strcmp(animationName, *animationNames) == 0) {
                return 1;
            }
        }
    }
ReturnZero:
    return 0;
}

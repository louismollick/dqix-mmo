#include <globaldefs.h>
#include "GameState/GameState.h"
#include "GameState/Field3b0.h"
#include "Graphics/Vector.h"
#include "Resource/Brightness.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

extern "C" float _fsub(float arg0, float arg1);
extern "C" int _fleq(float arg0, float arg1);
extern "C" float _fdiv(float arg0, float arg1);
extern "C" float _fmul(float arg0, float arg1);
extern "C" int _ffix(float arg0);

extern "C" void SetCameraRoll_0202e874(unsigned char* camera, short roll);

struct Struct_0202df68;
extern "C" void SetCameraFieldOfView_0202e9a4(struct Struct_0202df68* camera, int halfAngle);

// USA: UpdateBattleTransitionEffect_0204700c
extern "C" ARM int UpdateBattleTransitionEffect_0204700c(char* transitionEffect) {
    if (*(unsigned int*)transitionEffect > 0x23) {
        return 1;
    }

    GameState* gameState = GameState::GetInstance();
    int tickCount = gameState->GetTickCount();

    float rollDegrees = _fsub(*(float*)(transitionEffect + 8), 8.0f);
    *(float*)(transitionEffect + 8) = rollDegrees;
    if (_fleq(rollDegrees, -180.0f)) {
        *(float*)(transitionEffect + 8) = 180.0f;
    }
    float rollRadians = _fmul(3.14f, _fdiv(*(float*)(transitionEffect + 8), 180.0f));

    *(float*)(transitionEffect + 0xc) = _fsub(*(float*)(transitionEffect + 0xc), 0.4333f);

    void* camera = func_020100bc(gameState);
    short rollAngle = fix32ReduceAngle0To2Pi(_ffix(_fmul(4096.0f, rollRadians)));
    SetCameraRoll_0202e874((unsigned char*)camera, rollAngle);
    SetCameraFieldOfView_0202e9a4((struct Struct_0202df68*)camera,
                                 _ffix(_fmul(4096.0f, *(float*)(transitionEffect + 0xc))));

    Object3D* effectObject = *(Object3D**)(transitionEffect + 0xe8);
    if (effectObject != 0) {
        effectObject->AdvanceEffects();
    } else {
        ((Object3D*)(transitionEffect + 0x3c))->AdvanceEffects();
    }

    *(unsigned int*)transitionEffect = *(unsigned int*)transitionEffect + tickCount;
    if (*(unsigned int*)transitionEffect > 0xf && *(unsigned char*)(transitionEffect + 0x1c) != 0) {
        GameResources* gameResources = GetGameResources();
        SetMainBrightness(gameResources, -16, 20);
        SetSubBrightness(gameResources, -16, 20);
        *(unsigned char*)(transitionEffect + 0x1c) = 0;
    }

    return *(unsigned int*)transitionEffect > 0x23;
}

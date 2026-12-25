#include <globaldefs.h>
#include "NitroSDK/Graphics3D/RenderConfig.h"
#include "GameState/GameState.h"
#include "Graphics/Vector.h"

struct Struct_02032fdc_2 {
    unsigned short pitfallTime_0_0_ : 15;
    unsigned short unknown_1_7_ : 1;
};

struct Struct_02032fdc : Object3D {
    char unknown_ac_[0xe];
    short shakeOffset_ba_;
    unsigned short shakeTime_bc_;
    char unknown_be_[6];
    struct Struct_02032fdc_2 unknown_c4_;
    char unknown_c6_[0x5e];
    int drawY_124_;
};


// USA: DrawGameObject_02032fdc
extern "C" ARM bool DrawGameObject_02032fdc(Struct_02032fdc* gameObject, bool isClippingApplied, Vector3fix* drawnPosition) {
    int sinkDepth;
    int originalY;
    unsigned int pitfallTime = gameObject->unknown_c4_.pitfallTime_0_0_;
    int isInPitfall = pitfallTime != 0;
    originalY = gameObject->position_.y;
    if (isInPitfall) {
        sinkDepth = 0x1000;
        if (pitfallTime > 0x1324) {
            sinkDepth = (int)(4096.0f * ((float)(int)(0x1388 - pitfallTime) / 100.0f));
        } else if (pitfallTime < 100) {
            sinkDepth = (int)(4096.0f * ((float)pitfallTime / 100.0f));
        }
        Vector3fix sunkPosition = gameObject->position_;
        int fullSinkDepth = (gameObject->GetHeight() / 3) * 2;
        sinkDepth = (int)((((long long)fullSinkDepth) * sinkDepth + 0x800) >> 12);
        sunkPosition.y -= sinkDepth;
        gameObject->position_ = sunkPosition;
    }
    if (gameObject->drawY_124_ != 0) {
        Vector3fix raisedPosition = gameObject->position_;
        raisedPosition.y = gameObject->drawY_124_;
        gameObject->position_ = raisedPosition;
    }
    bool isDrawn;
    if (gameObject->shakeTime_bc_ != 0) {
        GameState* gameState = GameState::GetInstance();
        unsigned int deltaTime = gameState->GetEffectiveDeltaTime();
        const Matrix4x3& var12 = g_nitro3DRenderConfig.viewMatrix;
        Vector3fix shakeDisplacement = {var12.rows[0].x, var12.rows[1].x, var12.rows[2].x};
        Vector3fixMultiplyScalar(&shakeDisplacement, gameObject->shakeOffset_ba_, &shakeDisplacement);
        Vector3fix shakenPosition;
        Vector3fix_Add(&gameObject->position_, &shakeDisplacement, &shakenPosition);
        gameObject->position_ = shakenPosition;
        if (drawnPosition) *drawnPosition = shakenPosition;
        isDrawn = gameObject->Draw(isClippingApplied);
        gameObject->position_ = gameObject->position_;
        if (gameObject->shakeTime_bc_ < deltaTime) {
            gameObject->shakeTime_bc_ = 0;
            gameObject->shakeOffset_ba_ = 0;
        } else {
            short var12 = (short)fix32abs(gameObject->shakeOffset_ba_);
            float floatDecay = (float)deltaTime * (((float)var12 / 4096.0f) / (float)gameObject->shakeTime_bc_);
            int decay = (int)(4096.0f * floatDecay);
            short newAmplitude = (short)(var12 - decay);
            if (gameObject->shakeOffset_ba_ > 0) {
                gameObject->shakeOffset_ba_ = -newAmplitude;
            } else {
                gameObject->shakeOffset_ba_ = newAmplitude;
            }
            gameObject->shakeTime_bc_ = gameObject->shakeTime_bc_ - deltaTime;
        }
    } else {
        isDrawn = gameObject->Draw(isClippingApplied);
        if (drawnPosition) *drawnPosition = gameObject->position_;
    }
    int isStillInPitfall = gameObject->unknown_c4_.pitfallTime_0_0_ != 0;
    if (isStillInPitfall || gameObject->drawY_124_ != 0) {
        Vector3fix restoredPosition = gameObject->position_;
        restoredPosition.y = originalY;
        gameObject->position_ = restoredPosition;
    }
    return isDrawn;
}

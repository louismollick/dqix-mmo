#include <globaldefs.h>
#include "GameState/Field3b0.h"

#include "Combat/DistanceSort.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

struct Struct_02057334_2;
extern "C" int HasBeffEmitterFinished_02057854(Struct_02057334_2 *emitter);
struct Struct_020546c8;
extern "C" void *GetBeffParticleSettings_02055108(Struct_020546c8 *beffResource);

extern "C" void DrawBeffParticle_02059a54(void *particle);

struct Struct_0205765c {
    unsigned char unknown_0_[0x10];
    Vector3fix spawnPosition_10_;
    unsigned char unknown_1c_[0x10];
    unsigned char isActive_2c_;
    unsigned char unknown_2d_[3];
    Struct_020546c8 *pBeffResource_30_;
    Struct_0205765c *pParticles_34_;
    unsigned char isEndingParticlesWithEmitter_38_;
    unsigned char unknown_39_[0x128 - 0x39];
    int polygonId_128_;
    unsigned char unknown_12c_[0xc];
    float alpha_138_;
    unsigned char unknown_13c_[0xc];
    Struct_0205765c *pNext_148_;
};

struct Struct_0205765c_2 {
    unsigned char unknown_0_[5];
    unsigned char isDrawnPlain_5_;
};

struct Struct_0205765c_3 {
    int unknown_0_;
    Vector3fix eye_4_;
};

// USA: DrawBeffParticles_0205765c
extern "C" ARM void DrawBeffParticles_0205765c(int emitterAddress) {
    Struct_0205765c *emitter = (Struct_0205765c *) emitterAddress;
    if (HasBeffEmitterFinished_02057854((Struct_02057334_2 *) emitter) && emitter->isEndingParticlesWithEmitter_38_) {
        return;
    }

    Struct_0205765c_2 *settings = (Struct_0205765c_2 *) GetBeffParticleSettings_02055108(emitter->pBeffResource_30_);
    if (!settings->isDrawnPlain_5_) {
        Struct_02056c3c distanceEntries[64];
        memset(distanceEntries, 0, sizeof(distanceEntries));
        Vector3fix cameraEye  = ((Struct_0205765c_3 *) func_020100bc(GameState::GetInstance()))->eye_4_;
        cameraEye.y           = 0;
        int count                = 0;
        Struct_0205765c *particle = emitter->pParticles_34_;
        while (particle != NULL) {
            if (!particle->isActive_2c_) {
                particle = particle->pNext_148_;
                continue;
            }
            int polygonId = (int) particle->alpha_138_;
            if (polygonId <= 0) {
                particle = particle->pNext_148_;
                continue;
            }
            if (polygonId > 31) {
                polygonId = 31;
            }
            polygonId += 31;
            if (polygonId > 47) {
                polygonId -= 17;
            }
            particle->polygonId_128_     = polygonId;
            Vector3fix position     = particle->spawnPosition_10_;
            position.y              = 0;
            distanceEntries[count].pParticle_0_     = particle;
            distanceEntries[count].distance_4_ = (float) Vector3fix_Distance(&position, &cameraEye) / 4096.0f;
            particle                    = particle->pNext_148_;
            count++;
        }
        if (count > 0) {
            SortParticlesByDistance_02056c3c(emitter, distanceEntries, 0, count - 1);
            for (int i = 0; i < count; i++) {
                DrawBeffParticle_02059a54(distanceEntries[i].pParticle_0_);
            }
        }
    } else {
        Struct_0205765c *listedParticle = emitter->pParticles_34_;
        while (listedParticle != NULL) {
            if (!listedParticle->isActive_2c_) {
                listedParticle = listedParticle->pNext_148_;
                continue;
            }
            DrawBeffParticle_02059a54(listedParticle);
            listedParticle = listedParticle->pNext_148_;
        }
    }
}

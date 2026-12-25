#include <globaldefs.h>
#include <GameState/GameState.h>

struct Struct_020546c8;
struct Struct_02055ed0_3
{
    unsigned char unknown_0_[0x148];
    Struct_02055ed0_3* pNext_148_;
};
struct Struct_02055c30;

struct Struct_02057334_2
{
    unsigned char unknown_0_[4];
    unsigned int age_4_;
    unsigned int lifetime_8_;
    unsigned char unknown_c_;
    unsigned char unknown_d_[0x23];
    Struct_020546c8* pBeffResource_30_;
    Struct_02055ed0_3* pParticles_34_;
    unsigned char isEndingParticlesWithEmitter_38_;
    unsigned char unknown_39_[0x13];
    float sizeSteps_4c_[4];
    unsigned char unknown_5c_[8];
    float sizeScaleSteps_64_[3];
    float angleSteps_70_[3];
    float offsetSteps_7c_[3];
    unsigned char unknown_88_[0x14];
    float spawnRateStep_9c_;
    unsigned char unknown_a0_[4];
    float launchValueSteps_a4_[3];
    float baseDirectionSteps_b0_[3];
    unsigned char unknown_bc_[0x5c];
    float sizes_118_[4];
    float sizeScale_128_[3];
    float angles_134_[3];
    float offset_140_[3];
    float spawnRate_14c_;
    int spawnTimer_150_;
    unsigned int startDelay_154_;
    float launchValues_158_[3];
    float baseDirection_164_[3];
};

struct Struct_02057334
{
    unsigned char unknown_0_[6];
    unsigned char spawnInterval_6_;
};

extern "C" int HasBeffEmitterFinished_02057854(Struct_02057334_2*);
extern "C" void func_02058c88(Struct_02055ed0_3*);
extern "C" void* GetBeffSpawnConfig_020550c0(Struct_020546c8*);
extern "C" void func_02055c30(Struct_02055c30*);
extern "C" void StartBeffEmitter_02056d80(Struct_02057334_2*);
extern "C" void func_020557a4(Struct_02057334_2*);
extern "C" void func_020559cc(Struct_02057334_2*);
extern "C" void func_02055ccc(Struct_02057334_2*);
extern "C" void UpdateBeffParticle_02059720(Struct_02055ed0_3*);
extern "C" void SpawnBeffParticles_02055f5c(Struct_02057334_2*, int, int);

// USA: UpdateBeffEmitter_02057334
extern "C" ARM int UpdateBeffEmitter_02057334(Struct_02057334_2* emitter)
{
    int waveCount = 0;
    int isStepSkipped = 0;
    int tickCount = GameState::GetInstance()->GetTickCount();
    if (!HasBeffEmitterFinished_02057854(emitter))
    {
        if (emitter->age_4_ > emitter->lifetime_8_ && emitter->isEndingParticlesWithEmitter_38_)
        {
            Struct_02055ed0_3* endedParticle = emitter->pParticles_34_;
            while (endedParticle)
            {
                func_02058c88(endedParticle);
                endedParticle = endedParticle->pNext_148_;
            }
        }
        else if (emitter->age_4_ > emitter->lifetime_8_ && !emitter->isEndingParticlesWithEmitter_38_)
        {
            isStepSkipped = 1;
        }
        if (emitter->age_4_ > emitter->lifetime_8_ && emitter->unknown_c_)
        {
            StartBeffEmitter_02056d80(emitter);
            isStepSkipped = 1;
        }
        if (!isStepSkipped)
        {
            if (emitter->age_4_ > emitter->startDelay_154_)
            {
                emitter->spawnTimer_150_ -= tickCount;
                if (emitter->spawnTimer_150_ < 0)
                {
                    int spawnInterval = ((Struct_02057334*)GetBeffSpawnConfig_020550c0(emitter->pBeffResource_30_))->spawnInterval_6_;
                    emitter->spawnTimer_150_ = spawnInterval;
                    if (tickCount < spawnInterval + 1)
                    {
                        waveCount = 1;
                    }
                    else
                    {
                        waveCount = tickCount / (spawnInterval + 1);
                    }
                }
            }
            emitter->sizes_118_[0] += emitter->sizeSteps_4c_[0] * (float)tickCount;
            emitter->sizes_118_[1] += emitter->sizeSteps_4c_[1] * (float)tickCount;
            emitter->sizes_118_[2] += emitter->sizeSteps_4c_[2] * (float)tickCount;
            emitter->sizes_118_[3] += emitter->sizeSteps_4c_[3] * (float)tickCount;
            for (int i = 0; i < 3; i++)
            {
                emitter->sizeScale_128_[i] += (float)tickCount * emitter->sizeScaleSteps_64_[i];
                emitter->angles_134_[i] += (float)tickCount * emitter->angleSteps_70_[i];
                emitter->offset_140_[i] += (float)tickCount * emitter->offsetSteps_7c_[i];
                emitter->launchValues_158_[i] += (float)tickCount * emitter->launchValueSteps_a4_[i];
                emitter->baseDirection_164_[i] += (float)tickCount * emitter->baseDirectionSteps_b0_[i];
            }
            emitter->spawnRate_14c_ += emitter->spawnRateStep_9c_ * (float)tickCount;
            func_020557a4(emitter);
            func_020559cc(emitter);
            func_02055c30((Struct_02055c30*)emitter);
            func_02055ccc(emitter);
        }
    }
    if (!HasBeffEmitterFinished_02057854(emitter) || !emitter->isEndingParticlesWithEmitter_38_)
    {
        Struct_02055ed0_3* particle = emitter->pParticles_34_;
        while (particle)
        {
            UpdateBeffParticle_02059720(particle);
            particle = particle->pNext_148_;
        }
    }
    if (waveCount)
    {
        SpawnBeffParticles_02055f5c(emitter, tickCount, waveCount);
    }
    if (!HasBeffEmitterFinished_02057854(emitter))
    {
        emitter->age_4_ += tickCount;
    }
    return waveCount != 0;
}

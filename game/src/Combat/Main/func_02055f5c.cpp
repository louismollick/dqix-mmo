#include <globaldefs.h>
#include "NitroSDK/Memory/SignedAllocator.h"

#include "World/Object3D.h"

#if defined(jpn)
#define func_020ca528 func_020cbff4
#endif

struct Struct_02055f5c_2;
struct Struct_02055f5c_3;
struct Struct_02055ed0_3;

extern "C" int rand(void);
extern "C" Struct_02055f5c_2* GetFreeBeffParticle_02055ed0(Struct_02055f5c_3*);
extern "C" void InitBeffParticle_02058d40(Struct_02055f5c_2*, void*, Object3D*, int);
extern "C" void* __clear(void*, unsigned);
extern "C" void func_020ca528(const void*, Matrix3x3*);
extern "C" void UpdateBeffParticle_02059720(Struct_02055f5c_2*);

struct Struct_020546c8 {
    unsigned char unknown_0_[0x11c];
    SignedAllocatorList keyframes_11c_;
};
extern "C" void* GetBeffSpawnPlacement_02055090(Struct_020546c8*);
extern "C" void* GetBeffSpawnConfig_020550c0(Struct_020546c8*);
extern "C" void func_02058c88(Struct_02055ed0_3*);

#define ToBamAngle(degF) ((int)(4096.0f * (3.14159274f * ((degF) / 180.0f))))

struct Struct_02055f5c_4 {
    int delay_0_;
    float x_4_, y_8_, z_c_;
    float scaleX_10_, scaleY_14_, scaleZ_18_;
};

struct Struct_02055f5c_5 {
    Struct_02055f5c_4* pKeyframeData_0_;
};

struct Struct_02055f5c_6 {
    char unknown_0_[5];
    unsigned char countVariationPercent_5_;
};

struct Struct_02055f5c {
    char unknown_0_[0xc];
    unsigned short keyframeCount_c_;
};

struct Struct_02055f5c_2 {
    char unknown_0_[0x10];
    Vector3fix spawnPosition_10_;
    char unknown_1c_[0x2c - 0x1c];
    unsigned char isActive_2c_;
    unsigned char isWrappedWithShip_2d_;
    unsigned char isWrappedWithStarflight_2e_;
    char unknown_2f_;
    char unknown_30_[0x6c - 0x30];
    float directionX_6c_, directionY_70_, directionZ_74_;
    float speed_78_;
};

struct Struct_02055f5c_3 {
    char unknown_0_[0x4];
    int age_4_;
    char unknown_8_[0x2c - 0x8];
    Object3D* pObject_2c_;
    Struct_020546c8* pBeffResource_30_;
    char unknown_34_[0x3a - 0x34];
    unsigned char isWrappedWithShip_3a_;
    unsigned char isWrappedWithStarflight_3b_;
    unsigned short keyframeIndex_3c_;
    char unknown_3e_[0x40 - 0x3e];
    Vector3fix baseScale_40_;
    char unknown_4c_[0x70 - 0x4c];
    float angleXStep_70_, angleYStep_74_, angleZStep_78_, offsetXStep_7c_, offsetYStep_80_, offsetZStep_84_;
    char unknown_88_[0xa8 - 0x88];
    float speedStep_a8_;
    char unknown_ac_[0xb0 - 0xac];
    float baseDirectionXStep_b0_, baseDirectionYStep_b4_, baseDirectionZStep_b8_;
    char unknown_bc_[0xe8 - 0xbc];
    unsigned int transform_e8_[9];
    int translationX_10c_, translationY_110_, translationZ_114_;
    float sizeX_118_, sizeY_11c_, sizeZ_120_;
    char unknown_124_[4];
    float sizeScaleX_128_, sizeScaleY_12c_, sizeScaleZ_130_;
    float angleX_134_, angleY_138_, angleZ_13c_;
    float offsetX_140_, offsetY_144_, offsetZ_148_;
    float spawnRate_14c_;
    int spawnTimer_150_;
    char unknown_154_[0x15c - 0x154];
    float speed_15c_;
    float spreadAngle_160_;
    float baseDirectionX_164_, baseDirectionY_168_, baseDirectionZ_16c_;
};

// USA: SpawnBeffParticles_02055f5c
extern "C" ARM void SpawnBeffParticles_02055f5c(struct Struct_02055f5c_3* emitter, int tickCount, int waveCount) {
    struct Struct_02055f5c* spawnPlacement = (struct Struct_02055f5c*)GetBeffSpawnPlacement_02055090(emitter->pBeffResource_30_);

    if (spawnPlacement->keyframeCount_c_ != 0) {
        if (emitter->keyframeIndex_3c_ >= spawnPlacement->keyframeCount_c_) return;

        struct SignedAllocatorHeader* keyframe = emitter->pBeffResource_30_->keyframes_11c_.GetNthElement(emitter->keyframeIndex_3c_);

        struct Struct_02055f5c_2* particle = GetFreeBeffParticle_02055ed0(emitter);
        if (particle == 0) return;

        if (emitter->pObject_2c_ != 0 && emitter->baseScale_40_.x == 0 && emitter->baseScale_40_.y == 0 && emitter->baseScale_40_.z == 0) {
            emitter->baseScale_40_ = emitter->pObject_2c_->GetScale();
        }

        func_02058c88((struct Struct_02055ed0_3*)particle);

        Vector3fix keyframePosition;
        keyframePosition.x = (int)((((Struct_02055f5c_5*)keyframe)->pKeyframeData_0_)->x_4_ * 4096.0f);
        keyframePosition.y = (int)((((Struct_02055f5c_5*)keyframe)->pKeyframeData_0_)->y_8_ * 4096.0f);
        keyframePosition.z = (int)((((Struct_02055f5c_5*)keyframe)->pKeyframeData_0_)->z_c_ * 4096.0f);
        particle->spawnPosition_10_ = keyframePosition;

        struct Struct_02055f5c_4* keyframeData = ((Struct_02055f5c_5*)keyframe)->pKeyframeData_0_;
        int scaleFactorX = (int)(keyframeData->scaleX_10_ * 4096.0f);
        int scaleFactorY = (int)(keyframeData->scaleY_14_ * 4096.0f);
        int scaleFactorZ = (int)(keyframeData->scaleZ_18_ * 4096.0f);

        Vector3fix baseScale = emitter->baseScale_40_;
        Vector3fix particleScale;
        int scaled;
        scaled = (int)(((long long)scaleFactorX * baseScale.x + 0x800) >> 12);
        particleScale.x = scaled;
        scaled = (int)(((long long)scaleFactorY * baseScale.y + 0x800) >> 12);
        particleScale.y = scaled;
        scaled = (int)(((long long)scaleFactorZ * baseScale.z + 0x800) >> 12);
        particleScale.z = scaled;
        emitter->pObject_2c_->SetScale(&particleScale);

        InitBeffParticle_02058d40(particle, emitter->pBeffResource_30_, emitter->pObject_2c_, emitter->age_4_);
        particle->isActive_2c_ = 1;

        emitter->keyframeIndex_3c_ = emitter->keyframeIndex_3c_ + 1;
        if (emitter->keyframeIndex_3c_ >= spawnPlacement->keyframeCount_c_) return;

        struct SignedAllocatorHeader* nextKeyframe = emitter->pBeffResource_30_->keyframes_11c_.GetNthElement(emitter->keyframeIndex_3c_);
        emitter->spawnTimer_150_ = ((Struct_02055f5c_5*)nextKeyframe)->pKeyframeData_0_->delay_0_;
        if (emitter->spawnTimer_150_ != 0) return;

        SpawnBeffParticles_02055f5c(emitter, tickCount, waveCount);
        return;
    }

    Struct_02055f5c_6* spawnConfig = (Struct_02055f5c_6*)GetBeffSpawnConfig_020550c0(emitter->pBeffResource_30_);
    int countVariationPercent = spawnConfig->countVariationPercent_5_;
    int countVariationRandom = rand() % (countVariationPercent * 2);
    float countVariation = (float)(countVariationRandom - countVariationPercent) / 100.0f;
    int countAdjustment = (int)(emitter->spawnRate_14c_ * countVariation);
    int particlesPerWave = (int)(emitter->spawnRate_14c_ + (float)countAdjustment);

    int j;
    int i;
    Struct_02055f5c_2* particle;
    for (i = 0; i < waveCount; i++) {
        j = 0;

        for (; j < particlesPerWave; j++) {
            particle = GetFreeBeffParticle_02055ed0(emitter);
            if (particle == 0) continue;

            func_02058c88((struct Struct_02055ed0_3*)particle);

            int radiusRandom = rand() % 90;
            float radiusRatio = (float)(radiusRandom + 10) / 100.0f;
            int heightRandom = rand() % 90;
            float heightRatio = (float)(heightRandom + 10) / 100.0f;
            int angleDeg = rand() % 360;

            Vector3fix discPoint;
            __clear(&discPoint, 0xc);
            discPoint.x = (int)(4096.0f * radiusRatio);
            int discAngle = ToBamAngle((float)angleDeg);

            Matrix4x3 discRotation;
            discRotation = RotationMatrixY(discAngle);
            Matrix4x3 discRotationCopy = discRotation;
            Mat4x3_ApplyToVector(&discPoint, &discRotationCopy, &discPoint);

            float extentX = emitter->sizeX_118_ * emitter->sizeScaleX_128_;
            float extentY = emitter->sizeY_11c_ * emitter->sizeScaleY_12c_;
            float extentZ = emitter->sizeZ_120_ * emitter->sizeScaleZ_130_;

            float rotatedX = (float)discPoint.x;
            float normalizedX = rotatedX / 4096.0f;
            float displacementX = normalizedX * extentX;
            float originX = emitter->offsetX_140_ + displacementX;
            float movementX = emitter->offsetXStep_7c_ * (float)tickCount;
            float waveMovementX = movementX / (float)(waveCount - i);
            float positionX = originX;
            positionX += waveMovementX;

            float displacementY = heightRatio * extentY;
            float originY = emitter->offsetY_144_ + displacementY;
            float movementY = emitter->offsetYStep_80_ * (float)tickCount;
            float waveMovementY = movementY / (float)(waveCount - i);
            float positionY = originY;
            positionY += waveMovementY;

            float rotatedZ = (float)discPoint.z;
            float normalizedZ = rotatedZ / 4096.0f;
            float displacementZ = normalizedZ * extentZ;
            float originZ = emitter->offsetZ_148_ + displacementZ;
            float movementZ = emitter->offsetZStep_84_ * (float)tickCount;
            float waveMovementZ = movementZ / (float)(waveCount - i);
            float positionZ = originZ;
            positionZ += waveMovementZ;

            float halfExtentY = extentY / 2.0f;
            float centeredY = positionY - halfExtentY;

            Vector3fix position;
            position.x = (int)(4096.0f * positionX) + emitter->translationX_10c_;
            position.y = (int)(4096.0f * centeredY) + emitter->translationY_110_;
            position.z = (int)(4096.0f * positionZ) + emitter->translationZ_114_;
            particle->spawnPosition_10_ = position;

            float angleX = emitter->angleX_134_ + (emitter->angleXStep_70_ * (float)tickCount) / (float)(waveCount - i);
            if (angleX < 0.0f) angleX = 360.0f + angleX;
            float angleY = emitter->angleY_138_ + (emitter->angleYStep_74_ * (float)tickCount) / (float)(waveCount - i);
            if (angleY < 0.0f) angleY = 360.0f + angleY;
            float angleZ = emitter->angleZ_13c_ + (emitter->angleZStep_78_ * (float)tickCount) / (float)(waveCount - i);
            if (angleZ < 0.0f) angleZ = 360.0f + angleZ;

            int angleXRadians = ToBamAngle(angleX);
            Matrix4x3 rotX;
            rotX = RotationMatrixX(angleXRadians);
            Matrix4x3 emitterRotation = rotX;

            int angleYRadians = ToBamAngle(angleY);
            Matrix4x3 rotY;
            rotY = RotationMatrixY(angleYRadians);
            Matrix4x3 rotYCopy = rotY;

            int angleZRadians = ToBamAngle(angleZ);
            Matrix4x3 rotZ;
            rotZ = RotationMatrixZ(angleZRadians);
            Matrix4x3 rotZCopy = rotZ;

            Mat4x3_Multiply(&emitterRotation, &rotYCopy, &emitterRotation);
            Mat4x3_Multiply(&emitterRotation, &rotZCopy, &emitterRotation);

            Vector3fix direction;
            direction.x = (int)(4096.0f * (emitter->baseDirectionX_164_ + (emitter->baseDirectionXStep_b0_ * (float)tickCount) / (float)(waveCount - i)));
            direction.y = (int)(4096.0f * (emitter->baseDirectionY_168_ + (emitter->baseDirectionYStep_b4_ * (float)tickCount) / (float)(waveCount - i)));
            direction.z = (int)(4096.0f * (emitter->baseDirectionZ_16c_ + (emitter->baseDirectionZStep_b8_ * (float)tickCount) / (float)(waveCount - i)));

            Mat4x3_ApplyToVector(&direction, &emitterRotation, &direction);

            Matrix3x3 orientation;
            Mat3x3_WriteIdentity(&orientation);
            func_020ca528(emitter->transform_e8_, &orientation);
            Mat3x3_ApplyToVector(&direction, &orientation, &direction);

            Matrix3x3 spreadRotation;
            Mat3x3_WriteIdentity(&spreadRotation);

            int spreadRadians;
            int spreadAngle = (int)emitter->spreadAngle_160_;
            if ((float)spreadAngle >= 1.0f) {
                int spreadDegreesX = rand() % spreadAngle;
                spreadRadians = ToBamAngle((float)spreadDegreesX);
                if (rand() % 2) {
                    spreadRadians -= ToBamAngle((float)spreadAngle);
                }
                spreadRadians = fix32ReduceAngle0To2Pi(spreadRadians);
                int spreadCosX = fix32cos(spreadRadians);
                int spreadSinX = fix32sin(spreadRadians);
                Matrix3x3 spreadRotationX;
                Mat3x3_WriteRotationX(&spreadRotationX, spreadSinX, spreadCosX);
                Mat3x3_Multiply(&spreadRotation, &spreadRotationX, &spreadRotation);

                int spreadDegreesY = rand() % spreadAngle;
                spreadRadians = ToBamAngle((float)spreadDegreesY);
                if (rand() % 2) {
                    spreadRadians -= ToBamAngle((float)spreadAngle);
                }
                spreadRadians = fix32ReduceAngle0To2Pi(spreadRadians);
                int spreadCosY = fix32cos(spreadRadians);
                int spreadSinY = fix32sin(spreadRadians);
                Matrix3x3 spreadRotationY;
                Mat3x3_WriteRotationY(&spreadRotationY, spreadSinY, spreadCosY);
                Mat3x3_Multiply(&spreadRotation, &spreadRotationY, &spreadRotation);

                int spreadDegreesZ = rand() % spreadAngle;
                spreadRadians = ToBamAngle((float)spreadDegreesZ);
                if (rand() % 2) {
                    spreadRadians -= ToBamAngle((float)spreadAngle);
                }
                spreadRadians = fix32ReduceAngle0To2Pi(spreadRadians);
                int spreadCosZ = fix32cos(spreadRadians);
                int spreadSinZ = fix32sin(spreadRadians);
                Matrix3x3 spreadRotationZ;
                Mat3x3_WriteRotationZ(&spreadRotationZ, spreadSinZ, spreadCosZ);
                Mat3x3_Multiply(&spreadRotation, &spreadRotationZ, &spreadRotation);

                Mat3x3_ApplyToVector(&direction, &spreadRotation, &direction);
            }

            float directionZ = (float)direction.z / 4096.0f;
            float directionY = (float)direction.y / 4096.0f;
            float directionX = (float)direction.x / 4096.0f;
            particle->directionX_6c_ = directionX;
            particle->directionY_70_ = directionY;
            particle->directionZ_74_ = directionZ;

            particle->speed_78_ = emitter->speed_15c_ + (emitter->speedStep_a8_ * (float)tickCount) / (float)(waveCount - i);

            if (emitter->isWrappedWithShip_3a_ != 0) {
                particle->isWrappedWithShip_2d_ = 1;
            } else if (emitter->isWrappedWithStarflight_3b_ != 0) {
                particle->isWrappedWithStarflight_2e_ = 1;
            }

            InitBeffParticle_02058d40(particle, emitter->pBeffResource_30_, emitter->pObject_2c_, emitter->age_4_);
            particle->isActive_2c_ = 1;

            for (int k = 0; k < i; k++) {
                UpdateBeffParticle_02059720(particle);
            }
        }
    }
}

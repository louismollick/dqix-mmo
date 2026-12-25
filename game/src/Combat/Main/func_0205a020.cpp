#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_ov009_0218aa28 { int unknown_0_; int unknown_4_; int unknown_8_; };

struct Struct_ov001_021592bc { int unknown_0_; int unknown_4_; int unknown_8_; };
struct Vector3i;
void Vector3fixMultiplyScalar(Vector3i const*, int, Vector3i*);

struct Struct_02059cfc_2;
struct Struct_02059cfc_3;
extern "C" void SetObject3DPositionFromVector_02059f38(struct Struct_02059cfc_2* object, struct Struct_02059cfc_3* position);

struct Struct_02059cfc_4;

extern "C" void ResetEffectSlot_02059cc8(unsigned char* slot);

struct Struct_02057334_2;
extern "C" int HasBeffEmitterFinished_02057854(struct Struct_02057334_2* emitter);

extern "C" int UpdateEffectParticles_02055774(int* effect);

struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);

extern int gSoundEffectManager_02108760;

// USA: UpdateCombatantEffectSlot_0205a020
extern "C" ARM void UpdateCombatantEffectSlot_0205a020(unsigned char* slot, int ticks) {
    GameState::GetInstance();

    short* startDelay = (short*)(slot + 0xb0);
    if (*startDelay > 0) {
        *startDelay -= ticks;
        return;
    }

    if (*(int*)(slot + 0xac) == 0) {
        if (*(int*)(slot + 0xb8) > 0) {
            int previousAnimationTime = *(int*)(slot + 0x28);
            int soundEffectTime = *(int*)(slot + 0xbc);
            if (previousAnimationTime <= soundEffectTime) {
                int animationTime = *(int*)(slot + 0x24);
                if (soundEffectTime < animationTime) {
                    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, *(int*)(slot + 0xb8), 0);
                }
            }
        }

        struct Struct_0205a020 { char unknown_0_[0x44]; struct Struct_ov009_0218aa28 position_44_; };
        struct Struct_ov009_0218aa28 position = ((struct Struct_0205a020*)slot)->position_44_;

        struct Struct_ov009_0218aa28 movement;
        Vector3fixMultiplyScalar((Vector3i const*)(slot + 0xc0), ticks << 12, (Vector3i*)&movement);
        Vector3fix_Add((const Vector3fix*)&position, (const Vector3fix*)&movement, (Vector3fix*)&position);
        SetObject3DPositionFromVector_02059f38((struct Struct_02059cfc_2*)slot, (struct Struct_02059cfc_3*)&position);

        ((Object3D*)slot)->AdvanceEffects();

        if (slot[0x19] & 1) {
            if (((Object3D*)((struct Struct_02059cfc_4*)slot))->HasAnimationStopped()) {
                ResetEffectSlot_02059cc8(slot);
            }
        }

        short* lifetime = (short*)(slot + 0xb6);
        if (*lifetime > 0) {
            *lifetime -= ticks;
            if (*lifetime <= 0) {
                ResetEffectSlot_02059cc8(slot);
            }
        }
    } else {
        if (HasBeffEmitterFinished_02057854(*(struct Struct_02057334_2**)(slot + 0x4)) == 1) {
            ResetEffectSlot_02059cc8(slot);
        } else {
            UpdateEffectParticles_02055774((int*)slot);
        }
    }
}

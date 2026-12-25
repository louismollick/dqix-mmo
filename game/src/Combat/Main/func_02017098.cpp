#include <globaldefs.h>
#include "Graphics/Vector.h"
#include "World/LootableContainer.h"
#include "Graphics/SPRSprite.h"

struct Zone3D_02017098;
struct Struct_02017098_2;
struct SPRSprite_02017098_3;
struct SoundEffectManager_02108760;

extern "C" struct Struct_02017098_4* GetPotOrBarrel_0201777c(struct Zone3D_02017098* zone, int index);
extern "C" float _fflt(int arg0);
extern "C" float _fmul(float arg0, float arg1);
extern "C" int _ffix(float arg0);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);

extern char data_020ef222[];
extern int gSoundEffectManager_02108760;

struct Struct_02017098_5 {
    char unknown_0_[0x1c];
    Vector3i position_1c_;
    char unknown_28_[0x88 - 0x1c - 0xc];
};

struct Struct_02017098_4 {
    unsigned short containerId_0_;
    short state_2_;
    short breakTimer_4_;
    char unknown_6_[0x24 - 0x06];
    Vector3i position_24_;
    char unknown_30_[0x118 - 0x30];
    struct Struct_02017098_5 fragments_118_[4];
    Vector3i fragmentVelocities_338_[4];
};

// USA: BreakPotOrBarrel_02017098
extern "C" ARM void BreakPotOrBarrel_02017098(struct Zone3D_02017098* zone, int index) {
    struct Struct_02017098_4* potOrBarrel = GetPotOrBarrel_0201777c(zone, index);
    if (potOrBarrel == NULL) return;

    potOrBarrel->state_2_ = 3;
    ((SPRSprite*)((struct Struct_02017098_2*)((char*)potOrBarrel + 8)))->SetAnimationRandomTime((const char*)(data_020ef222));
    ((SPRSprite*)((struct SPRSprite_02017098_3*)((char*)potOrBarrel + 0x90)))->SetAnimation(1);

    fix32_t angle = 0x4b5c;
    for (int i = 0; i < 4; i++) {
        struct Struct_02017098_5* fragment = &potOrBarrel->fragments_118_[i];
        fragment->position_1c_ = potOrBarrel->position_24_;
        int velocityX = FIX32_MULTIPLY(fix32sin(angle), 0x80);
        int velocityY = _ffix(_fmul(4.0f, _fflt(0x80)));
        int velocityZ = FIX32_MULTIPLY(fix32cos(angle), 0x80);
        func_020130a8(&potOrBarrel->fragmentVelocities_338_[i], velocityX, velocityY, velocityZ);
        angle = fix32ReduceAngle0To2Pi(angle + 0x1922);
    }

    LootableContainerManager::Container* container =
        LootableContainerManager::GetMainInstance()->GetContainerByID(potOrBarrel->containerId_0_, NULL);
    if (container != NULL) {
        if (container->containerType == 1) {
            PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 0x10, 0);
        } else if (container->containerType == 2) {
            PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 0x11, 0);
        }
    }

    potOrBarrel->breakTimer_4_ = 0;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}

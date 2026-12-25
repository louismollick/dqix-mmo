#include "Memory/SafeAllocator.h"
#include "Resource/Brightness.h"
#include <globaldefs.h>
#include "World/Object3D.h"
#include "Resource/GameResources.h"

struct MusicManager_02109bf4_2;

struct Struct_ov003_0217c2bc {
    SafeAllocator *unknown_0_;
    SafeAllocator modelAllocator_4_;
    char unknown_18_[0x80 - 4 - sizeof(SafeAllocator)];
    char enemyModel_80_[0x140 - 0x80];
    unsigned char state_140_;
    signed char step_141_;
    unsigned char waitTimer_142_;
};

extern "C" void PlayExtraSoundEffect_0205ebfc(void *manager, int soundEffectIndex, int handle);
extern "C" void SetUpEnemyAppearanceBG_ov003_0217cb3c(Struct_ov003_0217c2bc *legacyBossMapGift, int isMainScreen, int isScriptBG);
extern "C" void Set3DClearColorAndDepth_020c5588(int color, int alpha, int depth, int polygonId, int isFogEnabled);
extern "C" void LoadEnemyAppearanceModel_ov003_0217c974(Struct_ov003_0217c2bc *legacyBossMapGift);
extern "C" void QueueJingle_0209c830(MusicManager_02109bf4_2*, int);

extern int gSoundEffectManager_02108760;
extern struct MusicManager_02109bf4_2 gMusicManager_02109bf4;

// USA: PlayEnemyAppearance_ov003_0217c2bc
extern "C" ARM void PlayEnemyAppearance_ov003_0217c2bc(Struct_ov003_0217c2bc *legacyBossMapGift) {
    GameResources *gameResources = GetGameResources();

    if (legacyBossMapGift->step_141_ == 0) {
        legacyBossMapGift->waitTimer_142_ = 0x4b;
        legacyBossMapGift->step_141_++;
    } else if (legacyBossMapGift->step_141_ == 1) {
        if (--legacyBossMapGift->waitTimer_142_ != 0) return;
        PlayExtraSoundEffect_0205ebfc(&gSoundEffectManager_02108760, 0, 0);
        SetUpEnemyAppearanceBG_ov003_0217cb3c(legacyBossMapGift, 1, 0);
        ((Object3D*)legacyBossMapGift->enemyModel_80_)->MakeVisible();
        Set3DClearColorAndDepth_020c5588(0, 0, 0x7fff, 0, 0);
        *(volatile unsigned int *) 0x4000000 = (*(volatile unsigned int *) 0x4000000 & ~0x1f00) | 0x300;
        SetBrightness(gameResources, 0x10, 0xa);
        legacyBossMapGift->step_141_++;
    } else if (legacyBossMapGift->step_141_ == 2) {
        if (IsBrightnessTransitionActive(gameResources)) return;
        SetBrightness(gameResources, 7, 0x14);
        legacyBossMapGift->step_141_++;
    } else if (legacyBossMapGift->step_141_ == 3) {
        if (IsBrightnessTransitionActive(gameResources)) return;
        SetBrightness(gameResources, 0x10, 0xf);
        legacyBossMapGift->step_141_++;
    } else if (legacyBossMapGift->step_141_ == 4) {
        if (IsBrightnessTransitionActive(gameResources)) return;
        SetBrightness(gameResources, -16, 0x46);
        legacyBossMapGift->waitTimer_142_ = 0x3c;
        legacyBossMapGift->step_141_++;
    } else if (legacyBossMapGift->step_141_ == 5) {
        if (--legacyBossMapGift->waitTimer_142_ != 0) return;
        SetBrightness(gameResources, 0x10, 7);
        legacyBossMapGift->step_141_++;
    } else if (legacyBossMapGift->step_141_ == 6) {
        if (IsBrightnessTransitionActive(gameResources)) return;
        SetBrightness(gameResources, -16, 0x1e);
        legacyBossMapGift->step_141_++;
    } else if (legacyBossMapGift->step_141_ == 7) {
        if (IsBrightnessTransitionActive(gameResources)) return;
        Set3DClearColorAndDepth_020c5588(0, 0x1f, 0x7fff, 0, 0);
        *(volatile unsigned int *) 0x4000000 = (*(volatile unsigned int *) 0x4000000 & ~0x1f00) | 0x100;
        legacyBossMapGift->modelAllocator_4_.Reset();
        ((Object3D*)legacyBossMapGift->enemyModel_80_)->Initialize();
        LoadEnemyAppearanceModel_ov003_0217c974(legacyBossMapGift);
        legacyBossMapGift->waitTimer_142_ = 0x3c;
        legacyBossMapGift->step_141_++;
    } else if (legacyBossMapGift->step_141_ == 8) {
        if (--legacyBossMapGift->waitTimer_142_ != 0) return;
        SetUpEnemyAppearanceBG_ov003_0217cb3c(legacyBossMapGift, 0, 0);
        SetMainBrightness(gameResources, 0, 0x5a);
        legacyBossMapGift->waitTimer_142_ = 0x28;
        legacyBossMapGift->step_141_++;
    } else if (legacyBossMapGift->step_141_ == 9) {
        if (--legacyBossMapGift->waitTimer_142_ != 0) return;
        SetSubBrightness(gameResources, 0, 2);
        legacyBossMapGift->step_141_++;
    } else if (legacyBossMapGift->step_141_ == 10) {
        if (IsSubBrightnessTransitionActive(gameResources)) return;
        SetSubBrightness(gameResources, -16, 5);
        legacyBossMapGift->step_141_++;
    } else if (legacyBossMapGift->step_141_ == 11) {
        if (IsMainBrightnessTransitionActive(gameResources)) return;
        SetBrightness(gameResources, 0x10, 0xa);
        legacyBossMapGift->step_141_++;
    } else if (legacyBossMapGift->step_141_ == 12) {
        if (IsBrightnessTransitionActive(gameResources)) return;
        QueueJingle_0209c830(&gMusicManager_02109bf4, 0x43);
        SetBrightness(gameResources, 0, 0x3c);
        SetUpEnemyAppearanceBG_ov003_0217cb3c(legacyBossMapGift, 0, 1);
        legacyBossMapGift->step_141_++;
    } else if (legacyBossMapGift->step_141_ == 13) {
        if (IsBrightnessTransitionActive(gameResources)) return;
        legacyBossMapGift->waitTimer_142_ = 0xf;
        legacyBossMapGift->step_141_++;
    } else if (legacyBossMapGift->step_141_ == 14) {
        if (--legacyBossMapGift->waitTimer_142_ != 0) return;
        SetBrightness(gameResources, 0x10, 0xa);
        legacyBossMapGift->step_141_++;
    } else if (legacyBossMapGift->step_141_ == 15) {
        if (IsBrightnessTransitionActive(gameResources)) return;
        SetBrightness(gameResources, 0, 0x1e);
        legacyBossMapGift->step_141_++;
    } else if (legacyBossMapGift->step_141_ == 16) {
        if (!IsBrightnessTransitionActive(gameResources)) {
            legacyBossMapGift->state_140_  = 3;
            legacyBossMapGift->step_141_ = 0;
        }
    }
}

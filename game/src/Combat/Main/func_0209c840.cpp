#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int CountPlayingSequences_020bc0a4(int sequenceIndex);
struct Struct_0209c2e0_2;
extern "C" void FadeSoundHandleVolume_020bc180(struct Struct_0209c2e0_2* handle, int volume, int fadeDuration);
extern "C" void* func_020bc068(void* arg0, int arg1);
extern "C" void RestoreSoundHeapState_0203aa80(void* manager, int heapState);
extern "C" int LoadSequence_0203aaf8(void* manager, void* sequenceIndex, int* heapState);
struct MusicManager_0203aba8;
extern "C" int PlaySequence_0203aba8(struct MusicManager_0203aba8* manager, void* sequenceIndex, void* handle);
extern "C" void SetMusicVolume_0209c2e0(void* manager, int volume, int fadeDuration);
extern "C" void UpdateSound_020bbd9c(void);
extern "C" void StopSequence_0203ac10(void* manager, void* handle, int fadeDuration);
extern "C" int LoadSequenceDependencies_0203ab6c(void* manager, void* sequenceIndex);

struct Struct_0209c840 {
    char unknown_0_[0xb0];
    int musicState_b0_;
    int heapState_b4_;
    short musicIndex_b8_;
    short unknown_ba_;
    void* musicHandle_bc_;
    void* unknown_c0_;
    void* jingleHandle_c4_;
    unsigned char isMusicFadeInEnabled_c8_0_ : 1;
    unsigned char unknown_c8_1_ : 7;
    unsigned char jingleState_c9_;
    unsigned short jingleDelay_ca_;
    unsigned char unknown_cc_;
    unsigned char volume_cd_;
    short jingleIndex_ce_;
};

// USA: UpdateJingle_0209c840
extern "C" ARM void UpdateJingle_0209c840(struct Struct_0209c840* manager) {
    GameState* gameState = GameState::GetInstance();

    if (manager->jingleState_c9_ == 1) {
        manager->jingleDelay_ca_ = 0x320;
        if (manager->musicState_b0_ == 1) {
            int playingCount = CountPlayingSequences_020bc0a4(manager->musicIndex_b8_);
            if (playingCount <= 0) {
                manager->jingleDelay_ca_ = 0;
            } else {
                manager->isMusicFadeInEnabled_c8_0_ = 1;
                FadeSoundHandleVolume_020bc180((struct Struct_0209c2e0_2*)&manager->musicHandle_bc_, 0, 0x14);
            }
        } else if (manager->musicState_b0_ == 2) {
            manager->jingleDelay_ca_ = 0;
        }
        manager->jingleState_c9_ = 2;
        return;
    }

    if (manager->jingleState_c9_ == 2) {
        unsigned int deltaTime = gameState->GetEffectiveDeltaTime();
        if (deltaTime < manager->jingleDelay_ca_) {
            manager->jingleDelay_ca_ = manager->jingleDelay_ca_ - deltaTime;
            return;
        }
        func_020bc068(&manager->musicHandle_bc_, 1);
        if (manager->heapState_b4_ > 0) {
            RestoreSoundHeapState_0203aa80(manager, manager->heapState_b4_);
        }
        LoadSequence_0203aaf8(manager, (void*)(int)manager->jingleIndex_ce_, 0);
        PlaySequence_0203aba8((struct MusicManager_0203aba8*)manager, (void*)(int)manager->jingleIndex_ce_, &manager->jingleHandle_c4_);
        SetMusicVolume_0209c2e0(manager, manager->volume_cd_, 0);
        UpdateSound_020bbd9c();
        manager->jingleDelay_ca_ = 0x1f4;
        manager->jingleState_c9_ = 3;
        return;
    }

    if (manager->jingleState_c9_ != 3) {
        return;
    }

    if (manager->jingleIndex_ce_ > -1 && CountPlayingSequences_020bc0a4(manager->jingleIndex_ce_) > 0) {
        return;
    }

    {
        unsigned int deltaTime = gameState->GetEffectiveDeltaTime();
        if (deltaTime < manager->jingleDelay_ca_) {
            manager->jingleDelay_ca_ = manager->jingleDelay_ca_ - deltaTime;
            return;
        }
    }

    StopSequence_0203ac10(manager, &manager->jingleHandle_c4_, 0);
    manager->jingleIndex_ce_ = -1;
    if (manager->musicState_b0_ == 1) {
        if (manager->heapState_b4_ > 0) {
            RestoreSoundHeapState_0203aa80(manager, manager->heapState_b4_);
        }
        LoadSequenceDependencies_0203ab6c(manager, (void*)(int)manager->musicIndex_b8_);
        if (manager->isMusicFadeInEnabled_c8_0_) {
            func_020bc068(&manager->musicHandle_bc_, 0);
            FadeSoundHandleVolume_020bc180((struct Struct_0209c2e0_2*)&manager->musicHandle_bc_, 0, 0);
            SetMusicVolume_0209c2e0(manager, manager->volume_cd_, 0x1e);
        } else {
            SetMusicVolume_0209c2e0(manager, manager->volume_cd_, 0);
        }
    }
    manager->jingleState_c9_ = 0;
}

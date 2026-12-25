#include <globaldefs.h>

extern "C" int func_0209c0f4(int arg0, int arg1);
extern "C" void RestoreInitialSoundHeapState_0203aa44(void* manager);
extern "C" int SaveSoundHeapState_0203aa64(void* manager);
extern "C" void* func_020bc068(void* arg0, int);
extern "C" void RestoreSoundHeapState_0203aa80(void* manager, int heapState);
extern "C" int LoadSequence_0203aaf8(void* manager, void* sequenceIndex, int* heapState);
struct MusicManager_0203aba8;
extern "C" int PlaySequence_0203aba8(struct MusicManager_0203aba8* manager, void* sequenceIndex, void* handle);
extern "C" void SetMusicVolume_0209c2e0(void* manager, int volume, int fadeDuration);

struct Struct_0209c480 {
    char unknown_0_[0xb0];
    int musicState_b0_;
    int heapState_b4_;
    short musicIndex_b8_;
    short battleMusicIndex_ba_;
    void* musicHandle_bc_;
    void* battleMusicHandle_c0_;
    void* unknown_c4_;
    unsigned char unknown_c8_;
    unsigned char unknown_c9_;
    short unknown_ca_;
    unsigned char unknown_cc_;
    unsigned char volume_cd_;
    short jingleIndex_ce_;
};

// USA: StartBattleMusic_0209c480
extern "C" ARM void StartBattleMusic_0209c480(struct Struct_0209c480* manager, int battleMusicIndex) {
    if (manager->musicState_b0_ == 2) return;
    manager->musicState_b0_ = 2;
    if (func_0209c0f4(manager->musicIndex_b8_, battleMusicIndex)) {
        RestoreInitialSoundHeapState_0203aa44(manager);
        manager->heapState_b4_ = SaveSoundHeapState_0203aa64(manager);
    } else {
        func_020bc068(&manager->musicHandle_bc_, 1);
        if (manager->heapState_b4_ > 0) {
            RestoreSoundHeapState_0203aa80(manager, manager->heapState_b4_);
        }
    }
    if (battleMusicIndex >= 0) {
        LoadSequence_0203aaf8(manager, (void*)battleMusicIndex, 0);
        PlaySequence_0203aba8((struct MusicManager_0203aba8*)manager, (void*)battleMusicIndex, &manager->battleMusicHandle_c0_);
        SetMusicVolume_0209c2e0(manager, manager->volume_cd_, 0);
        manager->battleMusicIndex_ba_ = (short)battleMusicIndex;
    }
    manager->jingleIndex_ce_ = -1;
}

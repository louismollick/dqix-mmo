#include <globaldefs.h>

struct MusicManager_02109bf4_4;
struct Struct_0209c3b4_2;

extern "C" void StopMusic_0209c678(struct MusicManager_02109bf4_4* manager, int fadeDuration);
extern "C" int func_0209c0f4(int arg0, int arg1);
extern "C" void PlayMusic_0209c3b4(struct Struct_0209c3b4_2* manager, int musicIndex);
extern "C" void RestoreSoundHeapState_0203aa80(void* manager, int heapState);
extern "C" int LoadSequenceDependencies_0203ab6c(void*, void*);
extern "C" int func_0209c140();
extern "C" void* func_020bc068(void* arg0, int arg1);
extern "C" int func_0209c6bc(void* arg0);
extern "C" void RestartMusic_0209c5e8(void* manager);

struct MusicManager_0209c530 {
    char unknown_0_[0xb0];
    int musicState_b0_;
    int heapState_b4_;
    short musicIndex_b8_;
    short battleMusicIndex_ba_;
    void* musicHandle_bc_;
    void* unknown_c0_;
    void* unknown_c4_;
    unsigned char unknown_c8_;
    unsigned char unknown_c9_;
    short unknown_ca_;
    unsigned char unknown_cc_;
    unsigned char unknown_cd_;
    short jingleIndex_ce_;
};

// USA: EndBattleMusic_0209c530
extern "C" ARM void EndBattleMusic_0209c530(struct MusicManager_0209c530* manager) {
    if (manager->musicState_b0_ != 2) return;

    StopMusic_0209c678((struct MusicManager_02109bf4_4*)manager, 0);
    manager->musicState_b0_ = 1;

    if (func_0209c0f4(manager->musicIndex_b8_, manager->battleMusicIndex_ba_) != 0) {
        short musicIndex = manager->musicIndex_b8_;
        manager->musicIndex_b8_ = -1;
        PlayMusic_0209c3b4((struct Struct_0209c3b4_2*)manager, musicIndex);
    } else {
        if (manager->heapState_b4_ > 0) {
            RestoreSoundHeapState_0203aa80(manager, manager->heapState_b4_);
        }
        LoadSequenceDependencies_0203ab6c(manager, (void*)manager->musicIndex_b8_);
        if (func_0209c140() != 0) {
            StopMusic_0209c678((struct MusicManager_02109bf4_4*)manager, 0);
        } else {
            func_020bc068(&manager->musicHandle_bc_, 0);
            if (func_0209c6bc(manager) == 0) {
                RestartMusic_0209c5e8(manager);
            }
        }
    }

    manager->jingleIndex_ce_ = -1;
}

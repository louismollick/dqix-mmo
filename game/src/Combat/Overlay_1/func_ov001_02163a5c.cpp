#include <globaldefs.h>

extern "C" int GetScriptValueAsInt_ov017_021d60f4(void*);
extern int gSoundEffectManager_02108760;
extern int gMusicManager_02109bf4;
extern "C" void ResetAndCloseSoundEffectArchive_0205e92c(void* manager);
extern "C" void ResetAndCloseMusicArchive_0209c278(void* manager);
extern "C" void func_0209c2b8(void* arg0);
extern "C" void OpenMusicArchive_0209c290(void* manager);
extern "C" void LoadSoundEffectSet_0205ea20(void* arg0, int soundSet);

// USA: func_ov001_02163a5c
extern "C" ARM int func_ov001_02163a5c(void* arg0) {
    int var0 = GetScriptValueAsInt_ov017_021d60f4(arg0);
    if (var0 != 0) {
        ResetAndCloseSoundEffectArchive_0205e92c(&gSoundEffectManager_02108760);
        ResetAndCloseMusicArchive_0209c278(&gMusicManager_02109bf4);
        func_0209c2b8(&gMusicManager_02109bf4);
    } else {
        ResetAndCloseMusicArchive_0209c278(&gMusicManager_02109bf4);
        OpenMusicArchive_0209c290(&gMusicManager_02109bf4);
        LoadSoundEffectSet_0205ea20(&gSoundEffectManager_02108760, 0x64);
    }
    return 1;
}

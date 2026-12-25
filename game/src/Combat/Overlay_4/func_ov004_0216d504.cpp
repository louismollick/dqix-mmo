#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
enum { Enum_ov004_0216d504_3953 = 0xc9d };
#else
enum { Enum_ov004_0216d504_3953 = 0xf71 };
#endif

extern "C" void LoadSaveData_020aaf84(void*, int, int, int);
extern "C" unsigned char GetMusicVolumeLevel_0209ca98(char* manager);
extern "C" unsigned char GetSoundEffectVolumeLevel_0205ea18(unsigned char* manager);
extern "C" void SetMusicVolumeLevel_0209ca70(void* manager, int volumeLevel);
struct SoundEffectManager_02108760_2;
extern "C" void SetSoundEffectVolumeLevel_0205e9f4(struct SoundEffectManager_02108760_2* manager, int volumeLevel);
extern "C" void SetTitleIdleTimeoutEnabled_02012028(void* gameState, unsigned char isEnabled);
extern "C" void SetGameMode_0200fb94(char* gameState, unsigned char mode);
extern "C" void SetTitleState_02012010(void* gameState, int state);
extern "C" void QueueMenuScriptEntry_ov011_021848a0(void* menu, int entryId);

#if defined(jpn)
struct Struct_ov004_02171034_4 { unsigned char unknown_0_[6]; unsigned char unknown_1_; unsigned char unknown_4_; unsigned char unknown_8_[4]; unsigned char* pSaveProgress_10_; };
#else
struct Struct_ov004_02171034_4 {
    unsigned char unknown_0_[1];
    unsigned char unknown_1_;
    unsigned char unknown_2_[2];
    unsigned char unknown_4_;
    unsigned char unknown_5_[0xb];
    unsigned char* pSaveProgress_10_;
};
#endif
extern Struct_ov004_02171034_4 data_ov004_02171034;
extern char gMusicManager_02109bf4;
extern unsigned char gSoundEffectManager_02108760;

// USA: func_ov004_0216d504
extern "C" ARM int func_ov004_0216d504(void* arg0) {
    LoadSaveData_020aaf84(data_ov004_02171034.pSaveProgress_10_, 0, 0, 0);
    data_ov004_02171034.unknown_4_ = GetMusicVolumeLevel_0209ca98(&gMusicManager_02109bf4);
    data_ov004_02171034.unknown_1_ = GetSoundEffectVolumeLevel_0205ea18(&gSoundEffectManager_02108760);
    SetMusicVolumeLevel_0209ca70(&gMusicManager_02109bf4, 3);
    SetSoundEffectVolumeLevel_0205e9f4((struct SoundEffectManager_02108760_2*)&gSoundEffectManager_02108760, 3);

    GameState* var0 = GameState::GetInstance();
    SetTitleIdleTimeoutEnabled_02012028(var0, 0);
    ((unsigned char*)var0 + 0x7000)[Enum_ov004_0216d504_3953] = 0;
    SetGameMode_0200fb94((char*)var0, 0);
    SetTitleState_02012010(var0, 5);

    QueueMenuScriptEntry_ov011_021848a0(arg0, 0x3e7);
    return 0;
}

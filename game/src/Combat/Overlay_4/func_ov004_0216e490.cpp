#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int LoadSaveData_020aaf84(void* arg0, int arg1, int isQuickSave, int isCheckOnly);
struct Struct_02000c9c_11;
extern "C" void ClearErrorScreenRequest_0201155c(struct Struct_02000c9c_11* gameState);
extern "C" unsigned char GetMusicVolumeLevel_0209ca98(char* manager);
extern "C" unsigned char GetSoundEffectVolumeLevel_0205ea18(unsigned char* manager);
extern "C" void SetMusicVolumeLevel_0209ca70(void* manager, int volumeLevel);
struct SoundEffectManager_02108760_2;
extern "C" void SetSoundEffectVolumeLevel_0205e9f4(struct SoundEffectManager_02108760_2* manager, int volumeLevel);
extern "C" int LoadWifiSaveBlock_020ac864(int isSecondCopy);
extern "C" void QueueMenuScriptEntry_ov011_021848a0(void* menu, int entryId);
extern "C" int ClearSaveHeader_020aba5c(int isSecondCopy);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void CloseMessageWindow_02043124(char* window);
extern "C" void* FindMenuWindowById_ov004_0216ae9c(void* menu, int id);
extern "C" void SetMenuWindowTextSpacing_ov023_021f8960(char* window, short characterSpacing, unsigned short lineSpacing);
extern "C" void SetGameMode_0200fb94(char* gameState, unsigned char mode);

extern unsigned char data_ov004_02171034[];
extern int gMusicManager_02109bf4;
extern int gSoundEffectManager_02108760;

// USA: LoadQuickSave_ov004_0216e490
extern "C" ARM int LoadQuickSave_ov004_0216e490(void* menu) {
    GameState* gameState = GameState::GetInstance();
#if defined(jpn)
    data_ov004_02171034[3] = 0;
    int isLoaded = LoadSaveData_020aaf84(*(void**)&data_ov004_02171034[0xc], 0, 1, 0);
#else
    data_ov004_02171034[5] = 0;
    int isLoaded = LoadSaveData_020aaf84(*(void**)&data_ov004_02171034[0x10], 0, 1, 0);
#endif
    if (isLoaded == 0) {
        ClearErrorScreenRequest_0201155c((struct Struct_02000c9c_11*)gameState);
#if defined(jpn)
        data_ov004_02171034[3] = 1;
#else
        data_ov004_02171034[5] = 1;
#endif
    } else {
        unsigned char musicVolumeLevel = GetMusicVolumeLevel_0209ca98((char*)&gMusicManager_02109bf4);
#if defined(jpn)
        data_ov004_02171034[7] = musicVolumeLevel;
#else
        data_ov004_02171034[4] = musicVolumeLevel;
#endif
        unsigned char soundEffectVolumeLevel = GetSoundEffectVolumeLevel_0205ea18((unsigned char*)&gSoundEffectManager_02108760);
#if defined(jpn)
        data_ov004_02171034[6] = soundEffectVolumeLevel;
#else
        data_ov004_02171034[1] = soundEffectVolumeLevel;
#endif
        SetMusicVolumeLevel_0209ca70(&gMusicManager_02109bf4, 3);
        SetSoundEffectVolumeLevel_0205e9f4((struct SoundEffectManager_02108760_2*)&gSoundEffectManager_02108760, 3);
        if (LoadWifiSaveBlock_020ac864(1) == 0) {
#if defined(jpn)
            data_ov004_02171034[3] = 1;
#else
            data_ov004_02171034[5] = 1;
#endif
        }
    }

#if defined(jpn)
    if (data_ov004_02171034[3] != 0) {
#else
    if (data_ov004_02171034[5] != 0) {
#endif
        QueueMenuScriptEntry_ov011_021848a0(menu, 0x3e7);
        return 0;
    }
#if defined(jpn)
    if (data_ov004_02171034[1] == 1) {
#else
    if (data_ov004_02171034[0] == 1) {
#endif
        if (ClearSaveHeader_020aba5c(1) == 0) {
            char* messageWindow = (char*)GetMessageWindow_020421a0();
            ResetMessageWindow_02043204(messageWindow);
            CloseMessageWindow_02043124(messageWindow);
            void* window = FindMenuWindowById_ov004_0216ae9c(menu, 0xd4);
            SetMenuWindowTextSpacing_ov023_021f8960((char*)window, 0, 7);
            QueueMenuScriptEntry_ov011_021848a0(menu, 0x1f5);
            return 0;
        } else {
            SetGameMode_0200fb94((char*)gameState, 5);
#if defined(jpn)
            data_ov004_02171034[0] = 0;
#else
            data_ov004_02171034[2] = 0;
#endif
            QueueMenuScriptEntry_ov011_021848a0(menu, 0x3e7);
            return 0;
        }
    }
    return 0;
}

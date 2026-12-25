#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/OverlayId.h"

struct MusicManager_02000c9c_16;
struct SoundEffectManager_02000c9c_17;

extern "C" void QueueMenuScriptEntry_ov011_021848a0(void* menu, int entryId);
extern "C" SafeAllocator* func_ov011_021845f8(void* arg0, int arg1);
extern "C" void LoadOverlay_020a1940(unsigned int overlayId);
extern "C" int VerifyWifiAccountRecord_ov031_0221156c(void* accountRecord);
extern "C" void CloseSoundEffectArchive_0205e8d4(void* manager);
extern "C" void CloseSoundArchive_0203a950(void* manager);
extern "C" int func_ov031_02212cbc(void* arg0);
extern "C" int func_ov031_02211608(void* arg0);
extern "C" void InitMusicManager_0209c174(MusicManager_02000c9c_16* manager);
extern "C" void OpenMusicArchive_0209c290(void* manager);
extern "C" void InitSoundEffectManager_0205e88c(SoundEffectManager_02000c9c_17* manager);
extern "C" void LoadSoundEffectSet_0205ea20(void* arg0, int soundSet);
extern char gSoundEffectManager_02108760;
extern char gMusicManager_02109bf4;

struct Struct_ov004_0216f634_2 {
    char unknown_0_[0x30];
    unsigned char isUploadAllowed_30_;
    char unknown_31_;
    unsigned char hasUserInfo_32_;
    unsigned char isUserInfoMatching_33_;
    signed char userInfoStatus_34_;
};

struct Struct_ov004_02171048_6 {
    int unknown_0_;
    Struct_ov004_0216f634_2* pScreen_4_;
};

extern Struct_ov004_02171048_6 data_ov004_02171048;

struct Struct_ov004_0216f634 {
    int unknown_0_;
    char accountRecord_4_[0x40];
};

// USA: CheckAdventureLogUploadConditions_ov004_0216f634
extern "C" ARM int CheckAdventureLogUploadConditions_ov004_0216f634(void* menu) {
    if (data_ov004_02171048.pScreen_4_->isUploadAllowed_30_ == 0) {
        QueueMenuScriptEntry_ov011_021848a0(menu, 0xd3);
    } else {
        GameState* gameState = GameState::GetInstance();
        CloseSoundEffectArchive_0205e8d4(&gSoundEffectManager_02108760);
        CloseSoundArchive_0203a950(&gMusicManager_02109bf4);
        LoadOverlay_020a1940(OVERLAY_ID(31));
        SafeAllocator* heap = func_ov011_021845f8(menu, 0);
        if (heap == NULL) {
            return 0;
        }
        data_ov004_02171048.pScreen_4_->userInfoStatus_34_ = func_ov031_02212cbc(((SafeAllocator*)((char*)heap + 4))->Allocate(0x700));
        char accountRecord[0x40];
#if defined(jpn)
        memcpy(accountRecord, &((Struct_ov004_0216f634*)((char*)gameState + 0x6120))->accountRecord_4_, 0x40);
#else
        memcpy(accountRecord, &((Struct_ov004_0216f634*)((char*)gameState + 0x6380))->accountRecord_4_, 0x40);
#endif
        data_ov004_02171048.pScreen_4_->hasUserInfo_32_ = VerifyWifiAccountRecord_ov031_0221156c(accountRecord) != 0;
        data_ov004_02171048.pScreen_4_->isUserInfoMatching_33_ = func_ov031_02211608(accountRecord) != 0;
        LoadOverlay_020a1940(OVERLAY_ID(32));
        InitMusicManager_0209c174((MusicManager_02000c9c_16*)&gMusicManager_02109bf4);
        OpenMusicArchive_0209c290(&gMusicManager_02109bf4);
        InitSoundEffectManager_0205e88c((SoundEffectManager_02000c9c_17*)&gSoundEffectManager_02108760);
        LoadSoundEffectSet_0205ea20(&gSoundEffectManager_02108760, 100);
        if (data_ov004_02171048.pScreen_4_->userInfoStatus_34_ == 3) {
            QueueMenuScriptEntry_ov011_021848a0(menu, 0xd4);
            return 0;
        }
        QueueMenuScriptEntry_ov011_021848a0(menu, 100);
    }
    return 0;
}

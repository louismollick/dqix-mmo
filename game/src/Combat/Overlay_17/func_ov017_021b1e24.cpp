#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/OverlayId.h"

#include "Resource/GameResources.h"

struct Struct_ov017_021b1e24;

extern "C" void LoadOverlay_020a1940(unsigned int overlayId);
extern "C" void func_ov031_02243518(void* arg0, int arg1);
extern "C" void func_ov031_02243690(Struct_ov017_021b1e24* arg0);
extern "C" void ResetAndCloseSoundEffectArchive_0205e92c(void* manager);
extern "C" void ResetAndCloseMusicArchive_0209c278(void* manager);
extern "C" void OpenMusicArchive_0209c290(void* manager);
extern "C" void LoadSoundEffectSet_0205ea20(void* arg0, int soundSet);
extern char gSoundEffectManager_02108760;
extern char gMusicManager_02109bf4;

struct Struct_ov017_021b1e24_2 {
    char unknown_0_[0x28];
    SafeAllocator* pAllocator_28_;
    char unknown_2c_[0x30 - 0x2c];
    int isFinished_30_;
    char unknown_34_[0x37c - 0x34];
    int unknown_37c_;
    int unknown_380_;
};

struct Struct_ov017_021b1e24_3 {
    char unknown_0_;
    unsigned char isFinished_1_;
    char unknown_2_[8 - 2];
    SafeAllocator* pAllocator_8_;
    SafeAllocator allocator_c_;
    unsigned char step_20_;
    unsigned char modeFlags_21_;
    char unknown_22_[0x24 - 0x22];
    Struct_ov017_021b1e24_2* pWirelessSession_24_;
    char unknown_28_[0x32 - 0x28];
    unsigned char unknown_32_;
    char unknown_33_;
    int pDownloadBuffer_34_;
    int downloadBufferSize_38_;
};

static inline void inline_ov017_021b1e24(Struct_ov017_021b1e24_2* arg0, int arg1, int arg2) {
    arg0->unknown_37c_ = arg1;
    arg0->unknown_380_ = arg2;
}

// USA: UpdateWirelessTask_ov017_021b1e24
extern "C" ARM void UpdateWirelessTask_ov017_021b1e24(Struct_ov017_021b1e24_3* wirelessTask) {
    GameState::GetInstance();
    GetGameResources();
    if (wirelessTask->step_20_ == 0) {
        if (wirelessTask->pAllocator_8_ == NULL || wirelessTask->unknown_32_ != 0) {
            wirelessTask->isFinished_1_ = 1;
            return;
        }
        wirelessTask->pWirelessSession_24_ = (Struct_ov017_021b1e24_2*)wirelessTask->pAllocator_8_->Allocate(0xa3c);
        if (wirelessTask->pWirelessSession_24_ == NULL) {
            wirelessTask->isFinished_1_ = 1;
            return;
        }
        unsigned int blockSize = wirelessTask->pAllocator_8_->GetMaxPossibleAllocation();
        wirelessTask->allocator_c_.CreateTypeA(wirelessTask->pAllocator_8_->Allocate(blockSize), blockSize);
        wirelessTask->allocator_c_.Reset();
        ResetAndCloseSoundEffectArchive_0205e92c(&gSoundEffectManager_02108760);
        ResetAndCloseMusicArchive_0209c278(&gMusicManager_02109bf4);
        LoadOverlay_020a1940(OVERLAY_ID(31));
        func_ov031_02243518(wirelessTask->pWirelessSession_24_, wirelessTask->modeFlags_21_);
        wirelessTask->pWirelessSession_24_->pAllocator_28_ = &wirelessTask->allocator_c_;
        inline_ov017_021b1e24(wirelessTask->pWirelessSession_24_, wirelessTask->pDownloadBuffer_34_, wirelessTask->downloadBufferSize_38_);
        func_ov031_02243690((Struct_ov017_021b1e24*)wirelessTask->pWirelessSession_24_);
        wirelessTask->step_20_++;
        return;
    }
    if (wirelessTask->step_20_ != 1) {
        return;
    }
    func_ov031_02243690((Struct_ov017_021b1e24*)wirelessTask->pWirelessSession_24_);
    if (wirelessTask->pWirelessSession_24_->isFinished_30_ == 0) {
        return;
    }
    LoadOverlay_020a1940(OVERLAY_ID(32));
    ResetAndCloseMusicArchive_0209c278(&gMusicManager_02109bf4);
    OpenMusicArchive_0209c290(&gMusicManager_02109bf4);
    ResetAndCloseSoundEffectArchive_0205e92c(&gSoundEffectManager_02108760);
    LoadSoundEffectSet_0205ea20(&gSoundEffectManager_02108760, 100);
    SignedAllocatorHeader* allocatorHeader = wirelessTask->allocator_c_.GetSignedAllocator();
    if (allocatorHeader != NULL) {
        wirelessTask->allocator_c_.Destroy();
        wirelessTask->pAllocator_8_->Free(allocatorHeader);
    }
    wirelessTask->isFinished_1_ = 1;
}

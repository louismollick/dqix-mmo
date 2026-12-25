#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "NitroSDK/Graphics.h"
#include "Resource/Brightness.h"
#include "Graphics/BGLayer.h"
#include "Resource/PAC.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

extern "C" int GetResources_0200fb8c(int* gameState);
extern "C" void* func_020d6c00(void);
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
extern "C" void SuspendMapDisplay_020dc2bc(void);
struct BGLayer_02020cb8_5;
struct BGLayer_0204af38;
struct BGLayer_0204b12c;
struct BGLayer_0204b010;
struct BGLayer_0204b988;
struct BGLayer_02020cb8_2;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;

extern char data_ov003_0217fcb5[];
extern char data_ov003_0217fcc7[];

struct Struct_ov003_021541b0 {
    SafeAllocator* pAllocator_0_;
    char unknown_4_[0x18 - 0x04];
    char bgLayer_18_[0x34 - 0x18];
    unsigned char isSubScreen_34_0_ : 4;
    unsigned char bgIndex_34_4_ : 4;
    char unknown_35_[0x50 - 0x35];
    int loadTaskId_50_;
    int unknown_54_;
    unsigned char isSubScreenTaken_58_;
    signed char unknown_59_;
    unsigned char state_5a_;
    unsigned char step_5b_;
    unsigned char unknown_5c_;
    unsigned char loadFlags_5d_;

    bool inline_ov003_021541b0() const { return unknown_59_ >= 0 && unknown_59_ <= 3; }
};

// USA: UpdateVocationDisplayLoad_ov003_021541b0
extern "C" ARM void UpdateVocationDisplayLoad_ov003_021541b0(struct Struct_ov003_021541b0* vocationDisplay) {
    GameResources* gameResources = (GameResources*)GetResources_0200fb8c((int*)GameState::GetInstance());
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();

    if (vocationDisplay->step_5b_ == 0) {
        if (vocationDisplay->inline_ov003_021541b0()) {
            vocationDisplay->isSubScreenTaken_58_ = 1;
            SetSubBrightness(gameResources, -16, 1);
            vocationDisplay->step_5b_++;
        }
    } else if (vocationDisplay->step_5b_ == 1) {
        if (IsSubBrightnessTransitionActive(gameResources) == 0) {
            SetGlobalFlags_020466e4((unsigned int*)func_020d6c00(), 1);
            SuspendMapDisplay_020dc2bc();
            vocationDisplay->step_5b_++;
        }
    } else if (vocationDisplay->step_5b_ == 2) {
        BG0CNTSUB = (BG0CNTSUB & 0x43) | 0xf00;
        BG0CNTSUB &= ~3;
        BG1CNTSUB = (BG1CNTSUB & ~3) | 1;
        BG2CNTSUB = (BG2CNTSUB & ~3) | 2;
        BG3CNTSUB = (BG3CNTSUB & ~3) | 3;
        DISPCNTSUB = (DISPCNTSUB & ~0x1f00) | 0x1100;

        SafeAllocator* allocator = vocationDisplay->pAllocator_0_;
        allocator->Reset();
        vocationDisplay->isSubScreen_34_0_ = 1;
        vocationDisplay->bgIndex_34_4_ = 0;
        ((BGLayer*)((unsigned char*)vocationDisplay->bgLayer_18_))->ConfigureTextMode(0);
        ((BGLayer*)(vocationDisplay->bgLayer_18_))->SetPriority(0);
        ((BGLayer*)((struct BGLayer_02020cb8_5*)vocationDisplay->bgLayer_18_))->SetOffset(0, 0);
        ((BGLayer*)((struct BGLayer_0204af38*)vocationDisplay->bgLayer_18_))->AllocateSprites(14, (SafeAllocator*)(allocator));
        ((BGLayer*)((struct BGLayer_0204b12c*)vocationDisplay->bgLayer_18_))->AllocateIndexBuffer((SafeAllocator*)(allocator));
#if defined(jpn)
        vocationDisplay->loadTaskId_50_ = backgroundLoader->QueueLoadFile(data_ov003_0217fcb5, 0);
#else
        vocationDisplay->loadTaskId_50_ = backgroundLoader->QueueLoadFileInGP2(data_ov003_0217fcb5, data_ov003_0217fcc7, 0);
#endif
        vocationDisplay->step_5b_++;
    } else if (vocationDisplay->step_5b_ == 3) {
        if (backgroundLoader->GetTaskStatus(vocationDisplay->loadTaskId_50_) != 0) {
            SafeAllocator* allocator = vocationDisplay->pAllocator_0_;
            void* innerName;
            void* pacFile;
            unsigned int pacFileSize;
            backgroundLoader->GetLoadedFileByID(vocationDisplay->loadTaskId_50_, &pacFile, &pacFileSize);
            int fileCount = GetNumFilesInPAC((const void*)((struct PacEntry_02020cb8_4*)pacFile));
            for (int i = 0; i < fileCount; i++) {
                int innerLength;
                void* innerFile = GetFileInPACByIndex((void*)((struct PacEntry_02020aec*)pacFile), i, (const char**)(&innerName), (unsigned int*)(&innerLength));
                ((BGLayer*)vocationDisplay->bgLayer_18_)->ProcessGraphicsFile((const void*)innerFile, (SafeAllocator*)allocator, innerLength);
            }
            backgroundLoader->RemoveTask(vocationDisplay->loadTaskId_50_);
            vocationDisplay->loadTaskId_50_ = -1;
            ((BGLayer*)((struct BGLayer_0204b010*)vocationDisplay->bgLayer_18_))->PrepareIndexBuffer((void*)(0));
            ((BGLayer*)((struct BGLayer_0204b988*)vocationDisplay->bgLayer_18_))->BlitSpriteByIndex(0, 0, 0, 0xffff);
            ((BGLayer*)((struct BGLayer_02020cb8_2*)vocationDisplay->bgLayer_18_))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            vocationDisplay->state_5a_ = 1;
            vocationDisplay->step_5b_ = 0;
            vocationDisplay->loadFlags_5d_ |= 2;
        }
    }
}

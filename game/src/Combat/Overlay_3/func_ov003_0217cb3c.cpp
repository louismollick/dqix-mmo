#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Graphics.h"
#include "Graphics/BGLayer.h"
#include "Resource/PAC.h"

struct BGLayer_02020cb8;
struct BGLayer_02020cb8_5;
struct BGLayer_0204b12c;
struct BGLayer_0204af38;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct BGLayer_0204b8d0;
struct BGLayer_02020cb8_2;

struct Struct_ov003_0217cb3c {
    char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    char unknown_1d_[3];
};

struct Struct_ov003_0217cb3c_2 {
    char unknown_0_[0x18];
    SafeAllocator subBGAllocator_18_;
    SafeAllocator mainBGAllocator_2c_;
    Struct_ov003_0217cb3c subBGLayer_40_;
    Struct_ov003_0217cb3c mainBGLayer_60_;
    char unknown_80_[0xb4];
    int bgLoadTaskIds_134_[2];
};

// USA: SetUpEnemyAppearanceBG_ov003_0217cb3c
extern "C" ARM void SetUpEnemyAppearanceBG_ov003_0217cb3c(Struct_ov003_0217cb3c_2* legacyBossMapGift, int isMainScreen, int isScriptBG) {
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    Struct_ov003_0217cb3c* bgLayer;
    SafeAllocator* bgAllocator;

    if (isMainScreen != 0) {
        BG1CNT = (BG1CNT & 0x43) | 0xf00;
        bgLayer = &legacyBossMapGift->mainBGLayer_60_;
        DISPCNT = (DISPCNT & ~0x1f00) | 0x300;
        bgAllocator = &legacyBossMapGift->mainBGAllocator_2c_;
        ((BGLayer*)((BGLayer_02020cb8*)bgLayer))->Reset();
        bgLayer->isSubScreen_1c_0_ = 0;
        bgLayer->bgIndex_1c_4_ = 1;
        ((BGLayer*)(bgLayer))->SetPriority(1);
    } else {
        BG0CNTSUB = (BG0CNTSUB & 0x43) | 0xf00;
        bgLayer = &legacyBossMapGift->subBGLayer_40_;
        DISPCNTSUB = (DISPCNTSUB & ~0x1f00) | 0x100;
        bgAllocator = &legacyBossMapGift->subBGAllocator_18_;
        ((BGLayer*)((BGLayer_02020cb8*)bgLayer))->Reset();
        bgLayer->isSubScreen_1c_0_ = 1;
        bgLayer->bgIndex_1c_4_ = 0;
        ((BGLayer*)(bgLayer))->SetPriority(0);
    }

    bgAllocator->Reset();

    int loadTaskId;
    if (isScriptBG != 0) {
        loadTaskId = legacyBossMapGift->bgLoadTaskIds_134_[1];
    } else {
        loadTaskId = legacyBossMapGift->bgLoadTaskIds_134_[0];
    }

    ((BGLayer*)((unsigned char*)bgLayer))->ConfigureTextMode(0);
    ((BGLayer*)((BGLayer_02020cb8_5*)bgLayer))->SetOffset(0, 0);
    ((BGLayer*)((BGLayer_0204b12c*)bgLayer))->AllocateIndexBuffer((SafeAllocator*)(bgAllocator));
    ((BGLayer*)((BGLayer_0204af38*)bgLayer))->AllocateSprites(1, (SafeAllocator*)(bgAllocator));

    void* innerName;
    void* fileData;
    unsigned int fileSize;
    backgroundLoader->GetLoadedFileByID(loadTaskId, &fileData, &fileSize);
    int numFiles = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)fileData));
    for (int i = 0; i < numFiles; i++) {
        unsigned int innerLength;
        void* innerFile = GetFileInPACByIndex((void*)((PacEntry_02020aec*)fileData), i, (const char**)(&innerName), (unsigned int*)((int*)&innerLength));
        if (innerFile != NULL) {
            ((BGLayer*)bgLayer)->ProcessGraphicsFile((const void*)innerFile, (SafeAllocator*)bgAllocator, innerLength);
        }
    }

    ((BGLayer*)((BGLayer_0204b8d0*)bgLayer))->BlitSpriteByIndex(0, 0, 0, 0, 0, 0x20, 0x18, 0xffff);
    ((BGLayer*)((BGLayer_02020cb8_2*)bgLayer))->CleanCacheAndUploadIndexBuffer((const void*)(NULL));
}

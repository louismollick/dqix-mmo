#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"
#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "Resource/GameResources.h"
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/PAC.h"
#if defined(jpn)
#include "NitroSDK/Cache.h"
#include "NitroSDK/LoadToVRAM.h"
#endif

struct GameResources;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct BGLayer_02020cb8;
struct BGLayer_02020cb8_5;
struct BGLayer_02020cb8_6;
struct Struct_ov003_02172a14;

extern "C" void InitTextWindow_0204c684(void *textWindow);
#if defined(jpn)
struct Struct_ov003_02172a14_5;
extern "C" Struct_ov003_02172a14_5 *GetZone3D_02012fe4(void);
#else
extern "C" Struct_ov003_02172a14 *GetZone3D_02012fe4(void);
#endif
extern "C" void __clear(void *arg0, int arg1);
#if defined(jpn)
extern "C" void func_02050678(void *arg0, int arg1, int arg2, char *arg3, int arg4, int arg5, short *arg6, short *arg7);
#else
extern "C" void func_0204f41c(void *arg0, int arg1, int arg2, char *arg3, int arg4, int arg5, short *arg6, short *arg7, int arg8);
#endif
#if defined(jpn)
#else
#endif
extern "C" void ColorEffect_ConfigureAlphaBlend(int control, int a, int b, int c, int d);
void SetMainBrightness(GameResources *resources, int a, int b);
extern "C" void LoadStringList_020728ac(void *stringList, void *allocator, void *scriptData, unsigned int scriptSize, int idFilter, int idFilterCount, int skippedStringCount);

#if defined(jpn)
extern char gCanvassingSpritePath_ov003_jpn_0217eb38[];
extern char gCanvassingBGPath_ov003_jpn_0217eb4c[];
extern char gProfileStringPath_ov003_jpn_0217eb66[];
extern char gCanvassingStringPath_ov003_jpn_0217eb81[];
#else
extern char gCanvassingSpritePath_ov003_021809b0[];
extern char gCanvassingSpriteFileName_ov003_021809c4[];
extern char gCanvassingBGPath_ov003_021809d4[];
extern char gCanvassingBGFileName_ov003_021809e6[];
extern char gProfileStringPath_ov003_021809f8[];
extern char gProfileStringFileName_ov003_02180a0d[];
extern char gCanvassingStringPath_ov003_02180a1e[];
extern char gCanvassingStringFileName_ov003_02180a38[];
#endif
extern char gFourDigitDecimalFormat_ov003_021809f4[];

struct Struct_02000c9c_88 {
    unsigned char unknown_0_[0xb34];
    int unknown_b34_;
};

struct Struct_ov003_02172a14 {
#if defined(jpn)
    unsigned char unknown_0_[0x1000];
#else
    unsigned char unknown_0_[0x1840];
#endif
    Struct_02000c9c_88 unknown_1840_;
};

#if defined(jpn)
struct Struct_ov003_02172a14_5 {
    unsigned char unknown_0_[0x860];
    Struct_ov003_02172a14 questersRest_860_;
};
#endif

static inline Struct_02000c9c_88 *inline_ov003_0216e714_2(Struct_ov003_02172a14 *arg0) { return &arg0->unknown_1840_; }
static inline int inline_ov003_02172a14(Struct_02000c9c_88 *arg0) { return arg0->unknown_b34_; }

struct Struct_ov003_02172a14_2 {
    unsigned char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    unsigned char unknown_1d_[3];
};

struct Struct_ov003_02172a14_3 {
    void *unknown_0_;
    void *unknown_4_;
    void *pCharacterData_8_;
    char unknown_c_[0xa8 - 0xc];
    short width_a8_;
    short height_aa_;
    char unknown_ac_[0xb4 - 0xac];
    short characterAdvance_b4_;
    short lineHeight_b6_;
    char unknown_b8_[0xe0 - 0xb8];
};

struct Struct_ov003_02172a14_4 {
#if defined(jpn)
    char unknown_0_[0xe8];
#else
    char unknown_0_[0xec];
#endif
    unsigned char state_ec_;
    char unknown_ed_;
    unsigned char step_ee_;
#if defined(jpn)
    char unknown_ef_[0xf4 - 0xeb];
#else
    char unknown_ef_;
#endif
    int loadTaskId_f0_;
#if defined(jpn)
    char unknown_f4_[0x134 - 0xf8];
#else
    char unknown_f4_[0x128 - 0xf4];
#endif
    int pMetatiles_128_;
    int pSpriteList_12c_;
    char spriteSet_130_[0x16c - 0x130];
    int pSpriteList_16c_;
    int pMetatiles_170_;
    char unknown_174_[0x17c - 0x174];
    short metatileCount_17c_;
    char unknown_17e_[2];
    unsigned char isSubScreen_180_;
    char unknown_181_[0x184 - 0x181];
    char titleStringAllocator_184_[0x198 - 0x184];
    char stringAllocator_198_[0x1ac - 0x198];
    char spriteAllocator_1ac_[0x1d0 - 0x1ac];
    char titleStringList_1d0_[0x1d8 - 0x1d0];
    char stringList_1d8_[8];
};

// USA: LoadCanvassingScreen_ov003_02172a14
extern "C" ARM void LoadCanvassingScreen_ov003_02172a14(Struct_ov003_02172a14_4 *canvassingScreen) {
    GameResources *gameResources       = GetGameResources();
    BackgroundLoader *backgroundLoader = BackgroundLoader::GetInstance();
    FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
    if (canvassingScreen->step_ee_ == 0) {
        canvassingScreen->isSubScreen_180_ = 0;
        canvassingScreen->pMetatiles_170_ = canvassingScreen->pMetatiles_128_;
#if defined(jpn)
        canvassingScreen->metatileCount_17c_ = 0xc;
#else
        canvassingScreen->metatileCount_17c_ = 0xd;
#endif
        canvassingScreen->pSpriteList_16c_ = canvassingScreen->pSpriteList_12c_;
#if defined(jpn)
        canvassingScreen->loadTaskId_f0_ = backgroundLoader->QueueLoadFile(gCanvassingSpritePath_ov003_jpn_0217eb38, 0);
#else
        canvassingScreen->loadTaskId_f0_ = backgroundLoader->QueueLoadFileInGP2(gCanvassingSpritePath_ov003_021809b0, gCanvassingSpriteFileName_ov003_021809c4, 0);
#endif
        canvassingScreen->step_ee_ = 1;
    }
    if (canvassingScreen->step_ee_ == 1) {
        if (backgroundLoader->GetTaskStatus(canvassingScreen->loadTaskId_f0_) == 0) return;
        void *spriteInnerName;
        void *spriteFileData;
        unsigned int spriteFileSize;
        int spriteInnerLength;
        backgroundLoader->GetLoadedFileByID(canvassingScreen->loadTaskId_f0_, &spriteFileData, &spriteFileSize);
        int spriteNumFiles = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4 *) spriteFileData));
        for (int i = 0; i < spriteNumFiles; i++) {
            void *spriteInnerFile = GetFileInPACByIndex((void*)((PacEntry_02020aec *) spriteFileData), i, (const char**)(&spriteInnerName), (unsigned int*)(&spriteInnerLength));
            ((OBJSpriteSet*)(canvassingScreen->spriteSet_130_))->LoadFromNitroFile((void*)(spriteInnerFile), spriteInnerLength, (SafeAllocator*)(canvassingScreen->spriteAllocator_1ac_));
        }
        backgroundLoader->RemoveTask(canvassingScreen->loadTaskId_f0_);
        canvassingScreen->loadTaskId_f0_ = -1;
#if defined(jpn)
        canvassingScreen->loadTaskId_f0_ = backgroundLoader->QueueLoadFile(gCanvassingBGPath_ov003_jpn_0217eb4c, 0);
#else
        canvassingScreen->loadTaskId_f0_ = backgroundLoader->QueueLoadFileInGP2(gCanvassingBGPath_ov003_021809d4, gCanvassingBGFileName_ov003_021809e6, 0);
#endif
        canvassingScreen->step_ee_ = 2;
    }
    if (canvassingScreen->step_ee_ == 2) {
        if (backgroundLoader->GetTaskStatus(canvassingScreen->loadTaskId_f0_) == 0) return;
        void *bgInnerName;
        void *bgFileData;
        unsigned int bgFileSize;
        void *innerFiles[3];
        int innerLengths[3];
        Struct_ov003_02172a14_3 textWindow;
        char textBuffer[0x40];
        Struct_ov003_02172a14_2 bgLayer;
        short textWidth;
        short textHeight;
        backgroundLoader->GetLoadedFileByID(canvassingScreen->loadTaskId_f0_, &bgFileData, &bgFileSize);
        int bgNumFiles = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4 *) bgFileData));
        for (int i = 0; i < bgNumFiles; i++) {
            innerFiles[i] = GetFileInPACByIndex((void*)((PacEntry_02020aec *) bgFileData), i, (const char**)(&bgInnerName), (unsigned int*)(&innerLengths[i]));
        }
        InitTextWindow_0204c684(&textWindow);
        textWindow.pCharacterData_8_ = (char *) innerFiles[0] + 0x10;
        textWindow.width_a8_  = 0x20;
        textWindow.height_aa_ = 0x18;
        textWindow.characterAdvance_b4_  = 8;
        textWindow.lineHeight_b6_  = 8;
#if defined(jpn)
        Struct_ov003_02172a14 *var22 = &GetZone3D_02012fe4()->questersRest_860_;
#else
        Struct_ov003_02172a14 *var22 = GetZone3D_02012fe4();
#endif
        __clear(textBuffer, 0x40);
        int guestTotal = inline_ov003_02172a14(inline_ov003_0216e714_2(var22));
        if (guestTotal > 9999) guestTotal = 9999;
        sprintf(textBuffer, gFourDigitDecimalFormat_ov003_021809f4, guestTotal);
#if defined(jpn)
        func_02050678(&textWindow, 0x99, 0x49, textBuffer, 8, 1, &textWidth, &textHeight);
#else
        func_0204f41c(&textWindow, 0xb0, 0x48, textBuffer, 8, 1, &textWidth, &textHeight, 0);
#endif
        ((BGLayer*)((BGLayer_02020cb8 *) &bgLayer))->Reset();
        bgLayer.isSubScreen_1c_0_ = 0;
        bgLayer.bgIndex_1c_4_ = 1;
        ((BGLayer*)((unsigned char *) &bgLayer))->ConfigureTextMode(0);
        ((BGLayer*)((BGLayer_02020cb8_5 *) &bgLayer))->SetOffset(0, 0);
#if defined(jpn)
        for (int i = 0; i < bgNumFiles; i++) {
            if (i == 2) {
                char *screenFile = (char *) innerFiles[i];
                unsigned int screenDataSize = *(unsigned int *) (screenFile + 0xc);
                CleanInvalidateCacheRange((const void*)(screenFile + 0x10), screenDataSize);
                LoadToMainBG1ScreenData(screenFile + 0x10, 0, screenDataSize);
            } else {
                ((BGLayer*)(&bgLayer))->ProcessGraphicsFile((const void*)innerFiles[i], (SafeAllocator*)0, innerLengths[i]);
            }
        }
        ((BGLayer*)(&bgLayer))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        ((BGLayer*)(&bgLayer))->MaybeDestroy();
#else
        for (int i = 0; i < bgNumFiles; i++) {
            ((BGLayer*)(&bgLayer))->ProcessGraphicsFileMetadata((const void*)((char *) innerFiles[i]));
            ((BGLayer*)((BGLayer_02020cb8_6 *) &bgLayer))->StageGraphicsFileBuffer((const void*)((char *) innerFiles[i]));
        }
#endif
        ColorEffect_ConfigureAlphaBlend(0x04000050, 1, 0x12, 0x1f, 0x1f);
        SetMainBrightness(gameResources, 0, 0x18);
        backgroundLoader->RemoveTask(canvassingScreen->loadTaskId_f0_);
        canvassingScreen->loadTaskId_f0_ = -1;
#if defined(jpn)
        canvassingScreen->loadTaskId_f0_ = backgroundLoader->QueueLoadFile(gProfileStringPath_ov003_jpn_0217eb66, 0);
#else
        canvassingScreen->loadTaskId_f0_ = backgroundLoader->QueueLoadFileInGP2(gProfileStringPath_ov003_021809f8, gProfileStringFileName_ov003_02180a0d, 0);
#endif
        canvassingScreen->step_ee_ = 3;
    }
    if (canvassingScreen->step_ee_ == 3) {
        if (backgroundLoader->GetTaskStatus(canvassingScreen->loadTaskId_f0_) == 0) return;
        void *titleFileData;
        unsigned int titleFileSize;
        backgroundLoader->GetLoadedFileByID(canvassingScreen->loadTaskId_f0_, &titleFileData, &titleFileSize);
        LoadStringList_020728ac(canvassingScreen->titleStringList_1d0_, canvassingScreen->titleStringAllocator_184_, titleFileData, titleFileSize, 0, 0, 0);
        backgroundLoader->RemoveTask(canvassingScreen->loadTaskId_f0_);
#if defined(jpn)
        canvassingScreen->loadTaskId_f0_ = backgroundLoader->QueueLoadFile(gCanvassingStringPath_ov003_jpn_0217eb81, 0);
#else
        canvassingScreen->loadTaskId_f0_ = backgroundLoader->QueueLoadFileInGP2(gCanvassingStringPath_ov003_02180a1e, gCanvassingStringFileName_ov003_02180a38, 0);
#endif
        canvassingScreen->step_ee_ = 4;
    }
    if (canvassingScreen->step_ee_ == 4) {
        if (backgroundLoader->GetTaskStatus(canvassingScreen->loadTaskId_f0_) == 0) return;
        void *stringFileData;
        unsigned int stringFileSize;
        backgroundLoader->GetLoadedFileByID(canvassingScreen->loadTaskId_f0_, &stringFileData, &stringFileSize);
        LoadStringList_020728ac(canvassingScreen->stringList_1d8_, canvassingScreen->stringAllocator_198_, stringFileData, stringFileSize, 0, 0, 0);
        backgroundLoader->RemoveTask(canvassingScreen->loadTaskId_f0_);
        canvassingScreen->loadTaskId_f0_ = -1;
        canvassingScreen->step_ee_ = 5;
    }
    if (canvassingScreen->step_ee_ == 5) {
        RequestSingleFontLoad_02094b30(fontLoader, 0x1ff, 0);
        if (UpdateFontLoad_02094b4c(fontLoader) != 0) {
            canvassingScreen->state_ec_ = 2;
            canvassingScreen->step_ee_  = 0;
        }
    }
}

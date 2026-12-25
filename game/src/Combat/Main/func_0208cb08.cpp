#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "Resource/Brightness.h"
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#define REG_SUB_BG_0208cb08 (*(volatile Struct_0208cb08_2*)0x04001000)
struct Struct_0208cb08_2 {
    unsigned int displayControl_0_;
    unsigned int unknown_4_;
    unsigned short bgControls_8_[4];
};
struct QueueNode_02015438;
struct BGControlSave_02074b64 { unsigned char unknown_0_[0x14]; };
struct BGLayer_0204b12c;
struct BGLayer_0204af38;
struct BGLayer_02020cb8_5;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct Struct_0208cb08_3 {
    unsigned char unknown_0_[0x1c];
    unsigned char screenAndBGIndex_1c_;
    unsigned char unknown_1d_[3];
};
struct Struct_0208cb08_4 {
    SafeAllocator stringListAllocator_0_;
    SafeAllocator bgLayerAllocator_14_;
    unsigned char unknown_28_[0x14];
    SafeAllocator spriteAllocator_3c_;
};
struct Struct_0208cb08_5 {
    Struct_0208cb08_4* pAllocators_0_;
    unsigned char stringList_4_[0x28];
    BGControlSave_02074b64 bgControlSave_2c_;
    Struct_0208cb08_3 bgLayer_40_;
    unsigned char spriteSet_60_[0x40];
    void* pMetatiles_a0_;
    unsigned char unknown_a4_[8];
    unsigned short metatileCount_ac_;
    unsigned char unknown_ae_[2];
    unsigned char isSubScreen_b0_;
    unsigned char unknown_b1_[3];
    char* pMetatiles_b4_;
    unsigned int unknown_b8_;
    int loadTaskId_bc_;
    unsigned char unknown_c0_[0x12];
    short questNumber_d2_;
    unsigned char state_d4_, subStep_d5_, loadStep_d6_;
    unsigned char unknown_d7_[3];
    unsigned short displayFlags_da_;
};
extern "C" int GetResources_0200fb8c(int*);
extern "C" unsigned int* func_020d6c00();
extern "C" void SetGlobalFlags_020466e4(unsigned int*, unsigned int);
extern "C" int GetQueueHeadType_02046b24(QueueNode_02015438**);
extern "C" void SaveSubBGControl_02074b64(BGControlSave_02074b64*);
extern "C" void SuspendMapDisplay_020dc2bc();
void SetSubBrightness(GameResources*, int, int);
int IsSubBrightnessTransitionActive(GameResources*);
extern "C" void SetBG0SubControl_0208c9cc(int, int, int, int, int);
extern "C" void LoadQuestDisplay_0208bf78(Struct_0208cb08_5*);
extern char data_020f11a2[], data_020f11b3[], data_020f11c0[], data_020f11da[];

#if defined(jpn)
extern char data_020f129e[], data_020f12b2[];
#endif

// USA: UpdateQuestDisplayOpening_0208cb08
extern "C" ARM void UpdateQuestDisplayOpening_0208cb08(Struct_0208cb08_5* display) {
    if (display->questNumber_d2_ < 0) return;
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    GameResources* gameResources = (GameResources*)GetResources_0200fb8c((int*)GameState::GetInstance());
    if (display->subStep_d5_ == 0) {
        SetFlags00(gameResources, 0x6000);
        SetGlobalFlags_020466e4(func_020d6c00(), 1);
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        int fontSetId = 0x67;
        if (GetQueueHeadType_02046b24((QueueNode_02015438**)gameResources->unknown_ptr_array_36fc[0]) != 0x2d) {
            if (display->questNumber_d2_ < 0) fontSetId = 0x32;
            else {
                int fontSetIndex = display->questNumber_d2_ / 20;
                if (fontSetIndex > 9) fontSetIndex = 9;
                fontSetId = fontSetIndex + 0x32;
            }
        }
        RequestSingleFontLoad_02094b30(fontLoader, fontSetId, 0);
        ++display->subStep_d5_;
    } else if (display->subStep_d5_ == 1) {
        if (UpdateFontLoad_02094b4c(GetFontLoader_02094a00())) ++display->subStep_d5_;
    } else if (display->subStep_d5_ == 2) {
        SaveSubBGControl_02074b64(&display->bgControlSave_2c_);
        SuspendMapDisplay_020dc2bc();
        if (!(display->displayFlags_da_ & 0x10)) SetSubBrightness(gameResources, -16, 8);
        ++display->subStep_d5_;
    } else if (display->subStep_d5_ == 3) {
        if (IsSubBrightnessTransitionActive(gameResources)) return;
        Struct_0208cb08_4* allocators = display->pAllocators_0_;
        allocators->bgLayerAllocator_14_.Reset();
        ((BGLayer*)((unsigned char*)&display->bgLayer_40_))->ConfigureTextMode(0);
        display->bgLayer_40_.screenAndBGIndex_1c_ = (display->bgLayer_40_.screenAndBGIndex_1c_ & ~0xf) | 1;
        display->bgLayer_40_.screenAndBGIndex_1c_ &= ~0xf0;
        ((BGLayer*)(&display->bgLayer_40_))->SetPriority(0);
        ((BGLayer*)((BGLayer_0204b12c*)&display->bgLayer_40_))->AllocateIndexBuffer((SafeAllocator*)(&allocators->bgLayerAllocator_14_));
        ((BGLayer*)((BGLayer_0204af38*)&display->bgLayer_40_))->AllocateSprites(1, (SafeAllocator*)(&allocators->bgLayerAllocator_14_));
        ((BGLayer*)((BGLayer_02020cb8_5*)&display->bgLayer_40_))->SetOffset(0, 0);
        SetBG0SubControl_0208c9cc(0, 0, 15, 0, 0);
        display->isSubScreen_b0_ = 1;
        display->pMetatiles_a0_ = display->pMetatiles_b4_;
        display->metatileCount_ac_ = 3;
#if defined(jpn)
        display->loadTaskId_bc_ = backgroundLoader->QueueLoadFile(data_020f129e, 0);
#else
        display->loadTaskId_bc_ = backgroundLoader->QueueLoadFileInGP2(data_020f11a2, data_020f11b3, 0);
#endif
        ++display->subStep_d5_;
    } else if (display->subStep_d5_ == 4) {
        if (!backgroundLoader->GetTaskStatus(display->loadTaskId_bc_)) return;
        Struct_0208cb08_4* allocators = display->pAllocators_0_;
        allocators->spriteAllocator_3c_.Reset();
        void* fileName;
        void* pac;
        unsigned int pacSize;
        backgroundLoader->GetLoadedFileByID(display->loadTaskId_bc_, &pac, &pacSize);
        int fileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)pac));
        int i = 0;
        int spriteFileSize;
        for (; i < fileCount; ++i) {
            void* spriteFile = GetFileInPACByIndex((void*)((PacEntry_02020aec*)pac), i, (const char**)(&fileName), (unsigned int*)(&spriteFileSize));
            ((OBJSpriteSet*)(display->spriteSet_60_))->LoadFromNitroFile((void*)(spriteFile), spriteFileSize, (SafeAllocator*)((int)&allocators->spriteAllocator_3c_));
        }
        ((OBJSpriteSet*)(display->spriteSet_60_))->AssignOBJIndices((OBJSpriteSet::Metatile*)(display->pMetatiles_b4_), 3, 0x40);
        backgroundLoader->RemoveTask(display->loadTaskId_bc_);
        display->loadTaskId_bc_ = -1;
        ++display->subStep_d5_;
    } else if (display->subStep_d5_ == 5) {
#if defined(jpn)
        display->loadTaskId_bc_ = backgroundLoader->QueueLoadFile(data_020f12b2, 0);
#else
        display->loadTaskId_bc_ = backgroundLoader->QueueLoadFileInGP2(data_020f11c0, data_020f11da, 0);
#endif
        ++display->subStep_d5_;
    } else if (display->subStep_d5_ == 6) {
        if (!backgroundLoader->GetTaskStatus(display->loadTaskId_bc_)) return;
        Struct_0208cb08_4* allocators = display->pAllocators_0_;
        void* stringFileData;
        unsigned int stringFileSize;
        backgroundLoader->GetLoadedFileByID(display->loadTaskId_bc_, &stringFileData, &stringFileSize);
        if (allocators) {
            allocators->stringListAllocator_0_.Reset();
            ((StringList*)(display->stringList_4_))->LoadFromMemory((SafeAllocator*)(&allocators->stringListAllocator_0_), (const void*)(stringFileData), stringFileSize);
        }
        backgroundLoader->RemoveTask(display->loadTaskId_bc_);
        display->loadTaskId_bc_ = -1;
        ++display->subStep_d5_;
    } else if (display->subStep_d5_ == 7) {
        LoadQuestDisplay_0208bf78(display);
        ++display->subStep_d5_;
    } else if (display->subStep_d5_ == 8) {
        if (!display->loadStep_d6_) {
            REG_SUB_BG_0208cb08.bgControls_8_[0] &= ~3;
            REG_SUB_BG_0208cb08.bgControls_8_[1] = (REG_SUB_BG_0208cb08.bgControls_8_[1] & ~3) | 2;
            REG_SUB_BG_0208cb08.bgControls_8_[2] = (REG_SUB_BG_0208cb08.bgControls_8_[2] & ~3) | 3;
            REG_SUB_BG_0208cb08.bgControls_8_[3] = (REG_SUB_BG_0208cb08.bgControls_8_[3] & ~3) | 1;
            REG_SUB_BG_0208cb08.displayControl_0_ = (REG_SUB_BG_0208cb08.displayControl_0_ & ~0x1f00) | 0x1900;
            if (GetQueueHeadType_02046b24((QueueNode_02015438**)gameResources->unknown_ptr_array_36fc[0]) == 0x2d) {
                if (!IsSubBrightnessTransitionActive(gameResources)) SetSubBrightness(gameResources, 0, 25);
            } else if (!(display->displayFlags_da_ & 0x10)) SetSubBrightness(gameResources, 0, 8);
            ++display->subStep_d5_;
        } else LoadQuestDisplay_0208bf78(display);
    } else if (display->subStep_d5_ == 9) {
        if (!IsSubBrightnessTransitionActive(gameResources)) {
            display->state_d4_ = 1;
            display->subStep_d5_ = 0;
        }
    }
}

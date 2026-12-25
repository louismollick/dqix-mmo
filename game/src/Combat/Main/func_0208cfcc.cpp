#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "Resource/GameResources.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/PAC.h"

struct Struct_0208baec_2 { unsigned char unknown_0_[0xc]; int scaleX_c_, scaleY_10_, positionX_14_, positionY_18_; unsigned short normalizedAngle_1c_; unsigned short unknown_1e_; unsigned short rotScaleDataIndex_20_; unsigned char destinationObjIndex_22_; unsigned char unknown_23_[5]; };

struct Struct_0208cfcc { char unknown_0_[0x3c]; SafeAllocator spriteAllocator_3c_; };
struct Struct_0208cfcc_2 { char unknown_0_[0x40]; Struct_0208baec_2* pMetatiles_40_; char unknown_44_[8]; unsigned short metatileCount_4c_; char unknown_4e_[2]; unsigned char isSubScreen_50_; char unknown_51_[3]; };
struct QuestDisplay_02065990_2 {
    Struct_0208cfcc* unknown_0_;
    char unknown_4_[0x5c];
    Struct_0208cfcc_2 spriteSet_60_;
    Struct_0208baec_2* pMetatiles_b4_;
    char unknown_b8_[8];
    int unknown_c0_;
    int unknown_c4_;
    int shakePhase_c8_;
    float keyframeProgress_cc_;
    unsigned short elapsedTicks_d0_;
    short questNumber_d2_;
    unsigned char unknown_d4_;
    unsigned char subStep_d5_;
    unsigned char loadStep_d6_;
    unsigned char unknown_d7_;
    unsigned char keyframe_d8_;
    signed char countdown_d9_;
    unsigned short displayFlags_da_;
};
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
#if defined(jpn)
extern char gQuestDisplaySpritePath_jpn_020f12cc[];
#endif
extern char gQuestDisplaySpritePath_020f11eb[];
extern char gQuestDisplaySpriteFileName_020f11fe[];
extern char gSoundEffectManager_02108760[];
void SetSubBrightness(GameResources*, int, int);
extern "C" void ReloadQuestDisplay_0208bf28(QuestDisplay_02065990_2*, int, unsigned char);
int IsSubBrightnessTransitionActive(GameResources*);
extern "C" void LoadExtraSoundSet_0205eb54(void*, int, int);
extern "C" void PlayExtraSoundEffect_0205eb90(void*, int, int);
extern "C" void UnloadExtraSoundSet_0205eb80(void*);

static inline int inline_0208cfcc(QuestDisplay_02065990_2* arg0) { return (arg0->displayFlags_da_ & 0x100) == 0; }

// USA: UpdateQuestDisplayResult_0208cfcc
extern "C" ARM void UpdateQuestDisplayResult_0208cfcc(QuestDisplay_02065990_2* display) {
    Struct_0208cfcc* allocators;
    BackgroundLoader* backgroundLoader;
    GameResources* gameResources = GetGameResources();
    backgroundLoader = BackgroundLoader::GetInstance();
    if (display->subStep_d5_ == 0) {
        int isQuestFailed = inline_0208cfcc(display) == 0;
        unsigned int waitTicks = 300;
        if (isQuestFailed) waitTicks = 150;
        if (display->elapsedTicks_d0_ < waitTicks) display->elapsedTicks_d0_ += GameState::GetInstance()->GetTickCount();
        else if (isQuestFailed) {
            SetSubBrightness(gameResources, -4, 4);
#if defined(jpn)
            display->unknown_c0_ = backgroundLoader->QueueLoadFile(gQuestDisplaySpritePath_jpn_020f12cc, 0);
#else
            display->unknown_c0_ = backgroundLoader->QueueLoadFileInGP2(gQuestDisplaySpritePath_020f11eb, gQuestDisplaySpriteFileName_020f11fe, 0);
#endif
            display->subStep_d5_++;
        } else {
            ReloadQuestDisplay_0208bf28(display, display->questNumber_d2_, 0);
            display->displayFlags_da_ |= 4;
            display->shakePhase_c8_ = 0;
            display->unknown_d7_ = 0;
            display->subStep_d5_ = 2;
        }
    } else if (display->subStep_d5_ == 1) {
        if (backgroundLoader->GetTaskStatus(display->unknown_c0_)) {
            allocators = display->unknown_0_;
            allocators->spriteAllocator_3c_.Reset();
            void* fileName;
            void* pac;
            unsigned int pacSize;
            backgroundLoader->GetLoadedFileByID(display->unknown_c0_, &pac, &pacSize);
            int fileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)pac));
            ((OBJSpriteSet*)((char*)&display->spriteSet_60_))->Reset();
            display->spriteSet_60_.isSubScreen_50_ = 1;
            display->spriteSet_60_.pMetatiles_40_ = display->pMetatiles_b4_;
            display->spriteSet_60_.metatileCount_4c_ = 3;
            for (int i = 0; i < fileCount; i++) {
                int spriteFileSize;
                void* spriteFile = GetFileInPACByIndex((void*)((PacEntry_02020aec*)pac), i, (const char**)(&fileName), (unsigned int*)(&spriteFileSize));
                ((OBJSpriteSet*)(&display->spriteSet_60_))->LoadFromNitroFile((void*)(spriteFile), spriteFileSize, (SafeAllocator*)(&allocators->spriteAllocator_3c_));
            }
            ((OBJSpriteSet*)(&display->spriteSet_60_))->AssignOBJIndices((OBJSpriteSet::Metatile*)((char*)display->pMetatiles_b4_), 3, 64);
            backgroundLoader->RemoveTask(display->unknown_c0_);
            display->unknown_c0_ = -1;
            display->displayFlags_da_ |= 4;
            display->shakePhase_c8_ = 0;
            display->unknown_d7_ = 0;
            display->subStep_d5_++;
        }
    } else if (display->subStep_d5_ == 2) {
        if (!IsSubBrightnessTransitionActive(GetGameResources())) {
            ((OBJSpriteSet*)((int)&display->spriteSet_60_))->SetMetatileTransformFlags((OBJSpriteSet::Metatile*)((char*)&display->pMetatiles_b4_[0]), 1, 1);
            ((OBJSpriteSet*)((int)&display->spriteSet_60_))->SetMetatileTransformFlags((OBJSpriteSet::Metatile*)((char*)&display->pMetatiles_b4_[1]), 1, 1);
            display->keyframe_d8_ = 0;
            display->keyframeProgress_cc_ = 0;
            display->displayFlags_da_ &= ~1;
            display->subStep_d5_++;
        }
    } else if (display->subStep_d5_ == 3) {
        display->displayFlags_da_ |= 8;
        if (display->keyframeProgress_cc_ < 1.0f) display->keyframeProgress_cc_ += 0.2f;
        else {
            display->keyframeProgress_cc_ = 1.0f;
            LoadExtraSoundSet_0205eb54(gSoundEffectManager_02108760, 110, 110);
            PlayExtraSoundEffect_0205eb90(gSoundEffectManager_02108760, 0, 0);
            display->subStep_d5_++;
            display->countdown_d9_ = 30;
        }
    } else if (display->subStep_d5_ == 4) {
        display->displayFlags_da_ |= 128;
        display->subStep_d5_++;
    } else if (display->subStep_d5_ == 5) {
        if (!(display->displayFlags_da_ & 128)) {
            display->keyframeProgress_cc_ += 0.2f;
            if (1.0f < display->keyframeProgress_cc_) {
                display->keyframeProgress_cc_ = 1.0f;
                display->subStep_d5_++;
            }
        }
    } else if (display->subStep_d5_ == 6 && display->countdown_d9_ == 0) {
        UnloadExtraSoundSet_0205eb80(gSoundEffectManager_02108760);
        display->unknown_d4_ = 1;
        display->subStep_d5_ = 0;
    }
}

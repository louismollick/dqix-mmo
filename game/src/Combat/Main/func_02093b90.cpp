#include <globaldefs.h>
#include "std_library_functions.h"
#include "Resource/Brightness.h"
#include "NitroSDK/Cache.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02046708 func_02047528
#endif

#if defined(jpn)
#define func_0203bd08 func_0203b760
#endif

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

#if defined(jpn)
#define ENTRY_TEXT_02093b90 0xc
#define TEXT_LEN_02093b90 0x30
#define DRAW_ARGS_02093b90 10, 15
#else
#define ENTRY_TEXT_02093b90 0x30
#define TEXT_LEN_02093b90 128
#define DRAW_ARGS_02093b90 15, 0
#endif

struct GlobalFlags_02012de8;
struct AllocatorUnion;
struct SoundEffectManager_02108760;
struct Struct_02093b90 {
    char unknown_0_[ENTRY_TEXT_02093b90];
    short noticeId_30_;
    signed char unknown_32_;
    unsigned char isSoundPlayed_33_;
};
struct Struct_02093b90_2 {
    Struct_02093b90 unknown_0_[16];
    int unknown_340_;
    float unknown_344_;
    unsigned char text_348_[TEXT_LEN_02093b90];
    unsigned char unknown_3c8_0_:7, isSubScreen_3c8_7_:1;
    unsigned char isRunning_3c9_0_:1, unknown_3c9_1_:7;
    unsigned char displayTicks_3ca_;
    signed char noticeCount_3cb_;
    unsigned char unknown_3cc_, flags_3cd_;
};
struct Struct_02093b90_3 {
    unsigned int characterOffset_0_;
    unsigned short x_4_, y_6_, width_8_, height_a_;
};
struct Canvas_020200c0_4 { void* pCharacterData_0_; Struct_02093b90_3* pRects_4_; unsigned char rectCount_8_; };
extern AllocatorUnion gMainHeap_02114e20;
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern "C" char* func_0203bd08();
extern "C" unsigned char IsMainScreenOnBottom_020938cc();
extern "C" void SetOAMUploadEnabled_0203be58(char*, int, int);
extern "C" GlobalFlags_02012de8* func_020d6c00();
extern "C" int func_02046708(GlobalFlags_02012de8*, unsigned int);
extern "C" void func_020941b0(Struct_02093b90_2*);
extern "C" int LoadWirelessSignalSprites_020941f8(Struct_02093b90_2*);
extern "C" int LoadNoticeText_020943dc(Struct_02093b90_2*);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion*, unsigned int);
extern "C" int GetOBJCharBoundaryShift_0209378c(int);
extern "C" int GetOBJVRAMSize_020937f0(int);
extern "C" void InitCanvas_0205b20c(Canvas_020200c0_4*);
extern "C" void SetCanvasCharacterData_0205b220(void*, int);
extern "C" void SetCanvasRects_0205b228(void*, int, unsigned char);
extern "C" void DrawCanvasText_0205b234(void*, int, int, void*, int, int);
extern "C" void LoadToMainObjVRAM(const void*, unsigned int, unsigned int);
extern "C" void LoadToSubObjVRAM(const void*, unsigned int, unsigned int);
extern "C" void func_02012da4(AllocatorUnion*, void*);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" void func_020945ac(Struct_02093b90_2*);

static inline unsigned char* inline_02093b90(Struct_02093b90_2* arg0) { return arg0->text_348_; }

// USA: UpdateNoticeQueue_02093b90
extern "C" ARM void UpdateNoticeQueue_02093b90(Struct_02093b90_2* noticeQueue, int tickCount) {
    char* oamManager = func_0203bd08();
    SetOAMUploadEnabled_0203be58(oamManager, IsMainScreenOnBottom_020938cc(), 1);
    GlobalFlags_02012de8* globalFlags = func_020d6c00();
    if (func_02046708(globalFlags, 0x20)) {
        func_020941b0(noticeQueue);
        return;
    }
    if (!noticeQueue->isRunning_3c9_0_) return;
    unsigned char isMainScreenOnBottom = IsMainScreenOnBottom_020938cc();
    if (noticeQueue->isSubScreen_3c8_7_ != isMainScreenOnBottom) {
        func_020941b0(noticeQueue);
        noticeQueue->isSubScreen_3c8_7_ = isMainScreenOnBottom;
        return;
    }
    if (IsBrightnessOutsideValidRange(GetGameResources(), true)) {
        func_020941b0(noticeQueue);
        return;
    }
    if (LoadWirelessSignalSprites_020941f8(noticeQueue)) return;
    noticeQueue->unknown_344_ += 0.2f;
    if (6.28f <= noticeQueue->unknown_344_) noticeQueue->unknown_344_ -= 6.28f;
    if (noticeQueue->noticeCount_3cb_ <= 0) return;
    if (LoadNoticeText_020943dc(noticeQueue)) return;
    if (func_02046708(globalFlags, 0x8000)) return;
    if (noticeQueue->text_348_[0]) {
        void* characterData = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x800);
        if (!characterData) return;
        int isSubScreen = noticeQueue->isSubScreen_3c8_7_;
        if (characterData) {
          unsigned char* text = inline_02093b90(noticeQueue);
          if (text) {
            GetOBJCharBoundaryShift_0209378c(isSubScreen);
            int objVRAMSize = GetOBJVRAMSize_020937f0(isSubScreen);
            if (objVRAMSize) {
                memset(characterData, 0x11111111, 0x800);
                Struct_02093b90_3 rects[8];
                unsigned char i;
                unsigned char rectX;
                unsigned int characterOffset;
                characterOffset=0;
                rectX=0;
                i=0;
                for (;i<8; ++i) {
                    int rectIndex = i;
                    Struct_02093b90_3* rect = &rects[rectIndex];
                    rects[i].characterOffset_0_=0;

                    rect->x_4_=0;
                    rect->y_6_=0;
                    rect->width_8_=0;
                    rect->height_a_=0;
                    rects[i].characterOffset_0_=characterOffset;
                    rect->x_4_=rectX;
                    rect->y_6_=0;
                    rect->width_8_=32;
                    rectX+=32;
                    rect->height_a_=16;
                    characterOffset+=256;
                }
                Canvas_020200c0_4 canvas;
                InitCanvas_0205b20c(&canvas);
                SetCanvasCharacterData_0205b220(&canvas, (int)characterData);
                SetCanvasRects_0205b228(&canvas, (int)rects, 8);
                DrawCanvasText_0205b234(&canvas, 16, 3, text, DRAW_ARGS_02093b90);
                CleanInvalidateCacheRange((const void*)(characterData), 0x800);
                if (isSubScreen==0) LoadToMainObjVRAM(characterData, objVRAMSize-0x800, 0x800);
                else LoadToSubObjVRAM(characterData, objVRAMSize-0x800, 0x800);
            }
          }
        }
        func_02012da4(&gMainHeap_02114e20,characterData);
        memset(noticeQueue->text_348_,0,TEXT_LEN_02093b90);
        noticeQueue->flags_3cd_ |=4;
        if (!noticeQueue->unknown_0_[0].isSoundPlayed_33_) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760,29,0);
            noticeQueue->unknown_0_[0].isSoundPlayed_33_=1;
        }
        return;
    }
    noticeQueue->displayTicks_3ca_ += tickCount;
    unsigned int displayDuration;
    switch ((unsigned char)noticeQueue->noticeCount_3cb_) {
    case 0: case 1: displayDuration=180; break;
    case 2: displayDuration=120; break;
    default: displayDuration=60; break;
    }
    if (noticeQueue->noticeCount_3cb_>0 && noticeQueue->unknown_0_[0].noticeId_30_==0x4e23) displayDuration=150;
    if (displayDuration>=noticeQueue->displayTicks_3ca_) return;
    void* blankCharacterData = AllocateRoundedSize_02012d88(&gMainHeap_02114e20,0x800);
    if (blankCharacterData) {
        int isSubScreen=noticeQueue->isSubScreen_3c8_7_;
        if (blankCharacterData) {
            int objVRAMSize=GetOBJVRAMSize_020937f0(isSubScreen);
            if (objVRAMSize) {
                memset(blankCharacterData,0x11111111,0x800);
                CleanInvalidateCacheRange((const void*)(blankCharacterData), 0x800);
                if (isSubScreen==0) LoadToMainObjVRAM(blankCharacterData,objVRAMSize-0x800,0x800);
                else LoadToSubObjVRAM(blankCharacterData,objVRAMSize-0x800,0x800);
            }
        }
        func_02012da4(&gMainHeap_02114e20,blankCharacterData);
    }
    func_020945ac(noticeQueue);
    noticeQueue->displayTicks_3ca_=0;
}

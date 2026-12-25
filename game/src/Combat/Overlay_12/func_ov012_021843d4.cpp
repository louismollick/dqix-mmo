#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Graphics.h"
#include "std_library_functions.h"
#include "Graphics/BGLayer.h"
#include "Resource/StringList.h"

struct StringList_020727d8;
struct StringTable_0201099c_14;
struct TextWindowManager_0205cfd4;
struct BGLayer_02020cb8;

extern "C" void SaveMainBGControl_02074af4(void* save);
extern "C" void InitPlayerInfoPanel_ov023_021e7220(void* panel, int page);
extern "C" void ResetStringList_020727d8(StringList_020727d8* stringList);
extern "C" void InitTextWindowManager_0205cfd4(TextWindowManager_0205cfd4* windowManager);
extern "C" void InitTextWindow_0204c684(void* textWindow);
extern "C" void func_ov012_021845f8(void* arg0);

struct Struct_02000c9c_40 { char unknown_0_[0x20]; };
struct Struct_02000c9c_41 { char unknown_0_[0xe0]; };

struct Struct_ov012_021843d4
{
    void* pKeyboard_0_;
    void* pKeyList_4_;
    char unknown_8_[0x10];
    unsigned char unknown_18_;
    unsigned char unknown_19_;
    char unknown_1a_[2];
    int savedMainScreenLayers_1c_;
    SafeAllocator allocators_20_[7];
    char unknown_ac_[0xbc];
    Struct_02000c9c_40 bgLayers_168_[3];
    Struct_02000c9c_41 textWindows_1c8_[13];
    char unknown_d28_[0x614];
    char unknown_133c_[8];
    char unknown_1344_[0x18];
    void* pSpriteSet_135c_;
    void* pSpriteList_1360_;
    void* pMetatiles_1364_;
    void* pSubScreenSpriteSet_1368_;
    void* pSubScreenMetatiles_136c_;
    unsigned char unknown_1370_;
    unsigned char activeWindowId_1371_;
    char unknown_1372_[2];
    char* pTextBuffer_1374_;
    const char* pNewline_1378_;
    void* pCharacterData_137c_;
    int loadTaskIds_1380_[6];
    int cursorChange_1398_;
    int unknown_139c_;
    unsigned char unknown_13a0_;
    char unknown_13a1_[3];
    int unknown_13a4_;
    signed char pressedArrowIndex_13a8_;
    signed char unknown_13a9_;
    unsigned char unknown_13aa_;
    unsigned char enabledArrowFlags_13ab_;
    void* unknown_13ac_;
    char* pName_13b0_;
    void* pProfileScript_13b4_;
    unsigned int profileScriptSize_13b8_;
    char* pProfileText_13bc_;
    signed char* pDQLocationIds_13c0_;
    unsigned short dqLocationCount_13c4_0_ : 5;
    unsigned short accoladeCount_13c4_5_ : 11;
    char unknown_13c6_[2];
    unsigned short* pAccoladeIds_13c8_;
    unsigned int* pEarnedAccoladeBits_13cc_;
    char* pInputText_13d0_;
    unsigned int cursorIndex_13d4_;
    int cursorIndices_13d8_[6];
    int unknown_13f0_;
    unsigned int cursorIndex_13f4_;
    unsigned int cursorIndex_13f8_;
    unsigned short birthYear_13fc_;
    unsigned char birthMonth_13fe_;
    unsigned char birthDay_13ff_;
    char unknown_1400_[0x40];
    char unknown_1440_[0x40];
    unsigned char unknown_1480_[0x3c];
    unsigned char unknown_14bc_;
    unsigned char unknown_14bd_;
    char unknown_14be_[2];
};

// USA: func_ov012_021843d4
extern "C" ARM void func_ov012_021843d4(Struct_ov012_021843d4* arg0)
{
    arg0->pKeyboard_0_ = 0;
    arg0->pKeyList_4_ = 0;
    arg0->unknown_18_ = 0;
    arg0->unknown_19_ = 0;
    SaveMainBGControl_02074af4(arg0->unknown_8_);
    arg0->savedMainScreenLayers_1c_ = (DISPCNT & 0x1f00) >> 8;
    DISPCNT = (DISPCNT & ~0x1f00) | 0x100;
    arg0->unknown_14bc_ = 0;
    arg0->allocators_20_[0].ResetAllocatorPointer();
    arg0->allocators_20_[1].ResetAllocatorPointer();
    arg0->allocators_20_[2].ResetAllocatorPointer();
    arg0->allocators_20_[3].ResetAllocatorPointer();
    arg0->allocators_20_[5].ResetAllocatorPointer();
    arg0->allocators_20_[6].ResetAllocatorPointer();
    InitPlayerInfoPanel_ov023_021e7220(arg0->unknown_d28_, 2);
    ResetStringList_020727d8((StringList_020727d8*)arg0->unknown_133c_);
    ((StringList*)((StringTable_0201099c_14*)arg0->unknown_1344_))->Reset();
    arg0->pSpriteSet_135c_ = 0;
    arg0->pMetatiles_1364_ = 0;
    arg0->pSpriteList_1360_ = 0;
    arg0->pSubScreenSpriteSet_1368_ = 0;
    arg0->pSubScreenMetatiles_136c_ = 0;
    InitTextWindowManager_0205cfd4((TextWindowManager_0205cfd4*)arg0->unknown_ac_);
    for (int var0 = 0; var0 < 3; var0++)
        ((BGLayer*)((BGLayer_02020cb8*)&arg0->bgLayers_168_[var0]))->Reset();
    for (int var1 = 0; var1 < 13; var1++)
        InitTextWindow_0204c684(&arg0->textWindows_1c8_[var1]);
    arg0->unknown_1370_ = 0;
    arg0->activeWindowId_1371_ = 0;
    arg0->pTextBuffer_1374_ = 0;
    arg0->pCharacterData_137c_ = 0;
    arg0->pNewline_1378_ = 0;
    arg0->unknown_139c_ = 0;
    arg0->unknown_13a0_ = 0;
    arg0->cursorChange_1398_ = 0;
    for (int var2 = 0; var2 < (int)(sizeof(arg0->loadTaskIds_1380_) / sizeof(arg0->loadTaskIds_1380_[0])); var2++)
        arg0->loadTaskIds_1380_[var2] = -1;
    arg0->pressedArrowIndex_13a8_ = -1;
    arg0->unknown_13a9_ = 0;
    arg0->unknown_13aa_ = 0;
    arg0->enabledArrowFlags_13ab_ = 0;
    arg0->unknown_13ac_ = 0;
    arg0->pName_13b0_ = 0;
    arg0->pProfileScript_13b4_ = 0;
    arg0->profileScriptSize_13b8_ = 0;
    arg0->pProfileText_13bc_ = 0;
    arg0->pDQLocationIds_13c0_ = 0;
    arg0->dqLocationCount_13c4_0_ = 0;
    arg0->accoladeCount_13c4_5_ = 0;
    arg0->pAccoladeIds_13c8_ = 0;
    arg0->pEarnedAccoladeBits_13cc_ = 0;
    arg0->pInputText_13d0_ = 0;
    arg0->cursorIndex_13d4_ = 0;
    arg0->cursorIndex_13f4_ = 0;
    arg0->cursorIndex_13f8_ = 0;
    arg0->birthYear_13fc_ = 0;
    arg0->birthMonth_13fe_ = 0;
    arg0->birthDay_13ff_ = 0;
    arg0->cursorIndices_13d8_[0] = -1;
    arg0->cursorIndices_13d8_[1] = -1;
    arg0->cursorIndices_13d8_[2] = -1;
    arg0->cursorIndices_13d8_[3] = -1;
    arg0->cursorIndices_13d8_[4] = -1;
    arg0->cursorIndices_13d8_[5] = -1;
    memset(arg0->unknown_1400_, 0, sizeof(arg0->unknown_1400_));
    memset(arg0->unknown_1440_, 0, sizeof(arg0->unknown_1440_));
    func_ov012_021845f8(arg0->unknown_1480_);
    arg0->unknown_14bd_ = 0;
}

#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov003_02173d40_216 = 0xd4 };
enum { Enum_ov003_02173d40_250 = 0x108 };
enum { Enum_ov003_02173d40_268 = 0x11a };
enum { Enum_ov003_02173d40_288 = 0x12c };
enum { Enum_ov003_02173d40_296 = 0x134 };
enum { Enum_ov003_02173d40_300 = 0x138 };
enum { Enum_ov003_02173d40_304 = 0x13c };
enum { Enum_ov003_02173d40_388 = 0x190 };
enum { Enum_ov003_02173d40_448 = 0x1cc };
enum { Enum_ov003_02173d40_456 = 0x1d4 };
enum { Enum_ov003_02173d40_2494 = 0x7ee };
enum { Enum_ov003_02173d40_728 = 0x228 };
enum { Enum_ov003_02173d40_732 = 0x22c };
enum { Enum_ov003_02173d40_736 = 0x230 };
#else
enum { Enum_ov003_02173d40_216 = 0xd8 };
enum { Enum_ov003_02173d40_250 = 0xfa };
enum { Enum_ov003_02173d40_268 = 0x10c };
enum { Enum_ov003_02173d40_288 = 0x120 };
enum { Enum_ov003_02173d40_296 = 0x128 };
enum { Enum_ov003_02173d40_300 = 0x12c };
enum { Enum_ov003_02173d40_304 = 0x130 };
enum { Enum_ov003_02173d40_388 = 0x184 };
enum { Enum_ov003_02173d40_448 = 0x1c0 };
enum { Enum_ov003_02173d40_456 = 0x1c8 };
enum { Enum_ov003_02173d40_2494 = 0x9be };
enum { Enum_ov003_02173d40_728 = 0x2d8 };
enum { Enum_ov003_02173d40_732 = 0x2dc };
enum { Enum_ov003_02173d40_736 = 0x2e0 };
#endif
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"
#include "Resource/Brightness.h"
#include "Graphics/OBJSpriteSet.h"
#include "NitroSDK/Cache.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

extern "C" int GetMessageWindow_020421a0(void);
extern "C" void* func_020d6c00(void);
struct GlobalFlags_02038598_4;
extern "C" void ClearGlobalFlags_020466f4(struct GlobalFlags_02038598_4* globalFlags, unsigned int mask);
struct Struct_0205a244;
extern "C" void func_020a64e8(void* arg0);
struct BGControlSave_02074bd0;
extern "C" void RestoreMainBGControl_02074bd0(struct BGControlSave_02074bd0* save);
struct BGControlSave_02074bf4;
extern "C" void RestoreSubBGControl_02074bf4(struct BGControlSave_02074bf4* save);
struct StringList_020727d8 {
    void* unknown_0_;
    short unknown_4_;
    short unknown_6_;
};
extern "C" void DestroyStringList_020727ec(struct StringList_020727d8* stringList);
void CleanCacheRange(const void* addr, unsigned int size);
extern "C" int LoadToMainBG1CharacterData(const void* src, unsigned int offset, unsigned int size);
extern "C" void* GetMainBG1ScreenBase(void);
unsigned long long GetCurrentTimestamp(void);

struct Struct_ov003_02173d40 {
    unsigned char unknown_0_[Enum_ov003_02173d40_216];
    unsigned char scrollingBackground_d8_[Enum_ov003_02173d40_250 - Enum_ov003_02173d40_216];
    unsigned char bgControlSave_fa_[Enum_ov003_02173d40_268 - Enum_ov003_02173d40_250];
    unsigned char subBGControlSave_10c_[Enum_ov003_02173d40_288 - Enum_ov003_02173d40_268];
    int savedMainScreenLayers_120_;
    int savedSubScreenLayers_124_;
    unsigned char unknown_128_[Enum_ov003_02173d40_300 - Enum_ov003_02173d40_296];
    struct Struct_0205a244* pSpriteList_12c_;
    unsigned char spriteSet_130_[Enum_ov003_02173d40_388 - Enum_ov003_02173d40_304];
    SafeAllocator allocators_184_[3];
    unsigned char unknown_1c0_[Enum_ov003_02173d40_456 - Enum_ov003_02173d40_448];
    struct StringList_020727d8 stringLists_1c8_[3];
};

// USA: CloseCanvassingScreen_ov003_02173d40
extern "C" ARM void CloseCanvassingScreen_ov003_02173d40(Struct_ov003_02173d40* canvassingScreen) {
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    unsigned char* messageWindow = (unsigned char*)GetMessageWindow_020421a0();
    ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)func_020d6c00(), 0x1000);
    messageWindow[0x1000 + Enum_ov003_02173d40_2494] = 0;
    ((OBJSpriteSet::List*)(canvassingScreen->pSpriteList_12c_))->Destroy();
    ((OBJSpriteSet*)(canvassingScreen->spriteSet_130_))->Destroy();
    func_020a64e8(canvassingScreen->scrollingBackground_d8_);
    *(volatile int*)0x4001010 = 0;
    RestoreMainBGControl_02074bd0((struct BGControlSave_02074bd0*)canvassingScreen->bgControlSave_fa_);
    RestoreSubBGControl_02074bf4((struct BGControlSave_02074bf4*)canvassingScreen->subBGControlSave_10c_);

    volatile unsigned int* mainDisplayControl = (volatile unsigned int*)0x4000000;
    *mainDisplayControl = (*mainDisplayControl & ~0x1f00) | (canvassingScreen->savedMainScreenLayers_120_ << 8);
    volatile unsigned int* subDisplayControl = (volatile unsigned int*)0x4001000;
    *subDisplayControl = (*subDisplayControl & ~0x1f00) | (canvassingScreen->savedSubScreenLayers_124_ << 8);

    ClearFlags00(gameResources, 4);
    ClearFlags04(gameResources, 0x81e);
    DestroyStringList_020727ec(&canvassingScreen->stringLists_1c8_[0]);
    DestroyStringList_020727ec(&canvassingScreen->stringLists_1c8_[1]);
    DestroyStringList_020727ec(&canvassingScreen->stringLists_1c8_[2]);
    canvassingScreen->allocators_184_[0].Destroy();
    canvassingScreen->allocators_184_[1].Destroy();
    canvassingScreen->allocators_184_[2].Destroy();

    unsigned char blankTile[0x20];
    memset(blankTile, 0, 0x20);
    CleanCacheRange(blankTile, 0x20);
    CleanInvalidateCacheRange((const void*)(blankTile), 0x20);
    LoadToMainBG1CharacterData(blankTile, 0, 0x20);
    memset(GetMainBG1ScreenBase(), 0, 0x800);

    *(int*)(messageWindow + Enum_ov003_02173d40_728) = 0;
    *(int*)(messageWindow + Enum_ov003_02173d40_732) = 0;
    *(int*)(messageWindow + Enum_ov003_02173d40_736) = 0;
    gameState->mainTimestamp_ = GetCurrentTimestamp();
    gameState->altTimestamp_ = GetCurrentTimestamp();
}

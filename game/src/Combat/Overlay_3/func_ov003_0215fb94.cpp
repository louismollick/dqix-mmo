#include <globaldefs.h>
#include "Combat/MenuNodeChain.h"
#if defined(jpn)
enum { Enum_ov003_0215fb94_552 = 0x110 };
enum { Enum_ov003_0215fb94_208 = 0x10 };
enum { Enum_ov003_0215fb94_2456 = 0x868 };
enum { Enum_ov003_0215fb94_728 = 0x228 };
enum { Enum_ov003_0215fb94_742 = 0x236 };
#else
enum { Enum_ov003_0215fb94_552 = 0x228 };
enum { Enum_ov003_0215fb94_208 = 0xd0 };
enum { Enum_ov003_0215fb94_2456 = 0x998 };
enum { Enum_ov003_0215fb94_728 = 0x2d8 };
enum { Enum_ov003_0215fb94_742 = 0x2e6 };
#endif
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "Resource/Brightness.h"
#include "NitroSDK/Cache.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

struct GlobalFlags_02038598_4;
struct BGControlSave_02074bd0;
struct MenuLayout_0207fcb8;
struct MenuLayout_0207fd44_2;
struct MenuLayout_0207fd88;

extern "C" void* func_020d6c00(void);
extern "C" void ClearGlobalFlags_020466f4(struct GlobalFlags_02038598_4* globalFlags, unsigned int mask);
extern "C" void RestoreMainBGControl_02074bd0(struct BGControlSave_02074bd0* save);
extern "C" void ClearMenuLayoutBGScreenData_0207fcb8(struct MenuLayout_0207fcb8* menuLayout);
extern "C" void FlushMenuLayoutBGScreenData_0207fd44(struct MenuLayout_0207fd44_2* menuLayout);
extern "C" void CopyMenuLayoutBGScreenDataToVRAM_0207fd88(struct MenuLayout_0207fd88* menuLayout);
extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);
extern "C" int LoadToMainBG1CharacterData(int arg0, int arg1, unsigned int arg2);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void CloseMessageWindow_02043124(char* window);

struct Struct_ov003_0215fb94 {
    unsigned char unknown_0_[Enum_ov003_0215fb94_552];
    SafeAllocator objectAllocator_228_;
    SafeAllocator memberInfoPanelAllocator_23c_;
    unsigned char unknown_250_[0x14];
    SafeAllocator bgAllocator_264_;
    SafeAllocator textWindowAllocator_278_;
    SafeAllocator menuLayoutAllocator_28c_;
    SafeAllocator spriteAllocator_2a0_;
    SafeAllocator stringAllocator_2b4_;
    SafeAllocator yesNoWindowAllocator_2c8_;
    unsigned char unknown_2dc_[0x18];
    unsigned char bgControlSave_2f4_[0x30];
    MenuLayout_0207f7f0* pMenuLayout_324_;
    unsigned char unknown_328_[0x8];
    int savedMainScreenLayers_330_;
    unsigned char unknown_334_[0x64];
    void* pCharacterData_398_;
    unsigned char unknown_39c_[Enum_ov003_0215fb94_208];
    int loadTaskId_46c_;
};

// USA: ClosePattyPavoMenu_ov003_0215fb94
extern "C" ARM void ClosePattyPavoMenu_ov003_0215fb94(Struct_ov003_0215fb94* pattyMenu) {
    ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)func_020d6c00(), 0x80000);
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    if (pattyMenu->loadTaskId_46c_ >= 0) {
        backgroundLoader->RemoveTask(pattyMenu->loadTaskId_46c_);
        pattyMenu->loadTaskId_46c_ = -1;
    }

    GameResources* gameResources = GetGameResources();
    volatile unsigned int* displayControl = (volatile unsigned int*)0x4000000;
    *displayControl = (*displayControl & ~0x1f00) | (pattyMenu->savedMainScreenLayers_330_ << 8);
    ClearFlags04(gameResources, 0xc0);
    *displayControl = (*displayControl & ~0x1f00) | 0x100;
    *(volatile unsigned short*)0x4000050 = 0;

    RestoreMainBGControl_02074bd0((struct BGControlSave_02074bd0*)pattyMenu->bgControlSave_2f4_);

    MenuLayout_0207f7f0* menuLayout = pattyMenu->pMenuLayout_324_;
    if (menuLayout != NULL) {
        ClearMenuLayoutBGScreenData_0207fcb8((struct MenuLayout_0207fcb8*)menuLayout);
        FlushMenuLayoutBGScreenData_0207fd44((struct MenuLayout_0207fd44_2*)menuLayout);
        CopyMenuLayoutBGScreenDataToVRAM_0207fd88((struct MenuLayout_0207fd88*)menuLayout);
        CancelMenuLayout_0207f8bc(menuLayout);
    }

    if (pattyMenu->pCharacterData_398_ != NULL) {
        memset(pattyMenu->pCharacterData_398_, 0, 0x20);
        CleanInvalidateCacheRange((const void*)(pattyMenu->pCharacterData_398_), 0x20);
        LoadToMainBG1CharacterData((int)pattyMenu->pCharacterData_398_, 0, 0x20);
    }
    pattyMenu->pCharacterData_398_ = NULL;

    char* messageWindow = (char*)GetMessageWindow_020421a0();
    if (*(int*)(messageWindow + Enum_ov003_0215fb94_2456) != 0) {
        ResetMessageWindow_02043204(messageWindow);
        CloseMessageWindow_02043124(messageWindow);
    }
    *(int*)(messageWindow + Enum_ov003_0215fb94_728) = 0;
    messageWindow[Enum_ov003_0215fb94_742] = 1;

    pattyMenu->yesNoWindowAllocator_2c8_.Destroy();
    pattyMenu->stringAllocator_2b4_.Destroy();
    pattyMenu->spriteAllocator_2a0_.Destroy();
    pattyMenu->menuLayoutAllocator_28c_.Destroy();
    pattyMenu->textWindowAllocator_278_.Destroy();
    pattyMenu->bgAllocator_264_.Destroy();
    pattyMenu->memberInfoPanelAllocator_23c_.Destroy();
    pattyMenu->objectAllocator_228_.Destroy();
}

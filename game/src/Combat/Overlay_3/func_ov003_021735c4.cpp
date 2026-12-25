#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov003_021735c4_198 = 0xc4 };
enum { Enum_ov003_021735c4_200 = 0xc6 };
enum { Enum_ov003_021735c4_216 = 0xd4 };
#else
enum { Enum_ov003_021735c4_198 = 0xc6 };
enum { Enum_ov003_021735c4_200 = 0xc8 };
enum { Enum_ov003_021735c4_216 = 0xd8 };
#endif
#include "Filesystem/BackgroundLoader.h"
#include "Resource/GameResources.h"
#include "Resource/Brightness.h"
#include "NitroSDK/BGBases.h"
#include "NitroSDK/Cache.h"
#include "NitroSDK/LoadToVRAM.h"
#include "Resource/PAC.h"

struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;

extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);
extern "C" void UpdateSlimeBG_020a620c(void* scrollingBackground);
extern "C" int func_020a64a8(unsigned char* arg0);

extern char data_ov003_02180a76[];

struct Struct_ov003_021735c4 {
    char unknown_0_[Enum_ov003_021735c4_198];
    short scrollY_c6_;
    char unknown_c8_[Enum_ov003_021735c4_216 - Enum_ov003_021735c4_200];
    unsigned char scrollingBackground_d8_[0x15];
    unsigned char subScreenState_ed_;
    char unknown_ee_;
    unsigned char subScreenStep_ef_;
    #if defined(jpn)
    char unknown_ec_[12];
#else
    char unknown_f0_[4];
#endif
    int subScreenLoadTaskId_f4_;
};

// USA: LoadNamePlateSubScreen_ov003_021735c4
extern "C" ARM void LoadNamePlateSubScreen_ov003_021735c4(struct Struct_ov003_021735c4* canvassingScreen) {
    GameResources* gameResources = GetGameResources();
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    UpdateSlimeBG_020a620c(canvassingScreen->scrollingBackground_d8_);

    if (canvassingScreen->subScreenStep_ef_ == 0) {
        canvassingScreen->subScreenLoadTaskId_f4_ = backgroundLoader->QueueLoadFile(data_ov003_02180a76, 0);
        canvassingScreen->subScreenStep_ef_ = 1;
    } else if (canvassingScreen->subScreenStep_ef_ == 1) {
        if (backgroundLoader->GetTaskStatus(canvassingScreen->subScreenLoadTaskId_f4_) != 0) {
            void* innerName;
            void* fileData;
            unsigned int fileSize;
            unsigned char* innerFiles[3];
            int innerLengths[3];
            backgroundLoader->GetLoadedFileByID(canvassingScreen->subScreenLoadTaskId_f4_, &fileData, &fileSize);
            int numFiles = GetNumFilesInPAC((const void*)((struct PacEntry_02020cb8_4*)fileData));
            for (int i = 0; i < numFiles; i++) {
                innerFiles[i] = (unsigned char*)GetFileInPACByIndex((void*)((struct PacEntry_02020aec*)fileData), i, (const char**)(&innerName), (unsigned int*)(&innerLengths[i]));
            }
            memset((void*)GetSubBG0ScreenBase(), 0, 0x800);
            unsigned char* paletteFile = innerFiles[2];
            CleanInvalidateCacheRange((const void*)(paletteFile + 0x4c), 0x40);
            LoadToSubBGStandardPalette(paletteFile + 0x4c, 0x40, 0x40);
            canvassingScreen->scrollY_c6_ = -0xc0;
            *(volatile unsigned int*)0x4001010 = (canvassingScreen->scrollY_c6_ << 16) & 0x1ff0000;
            backgroundLoader->RemoveTask(canvassingScreen->subScreenLoadTaskId_f4_);
            canvassingScreen->subScreenLoadTaskId_f4_ = -1;
            if (func_020a64a8(canvassingScreen->scrollingBackground_d8_) == 0) {
                canvassingScreen->subScreenStep_ef_ = 2;
            } else {
                SetSubBrightness(gameResources, 0, 0x18);
                canvassingScreen->subScreenStep_ef_ = 3;
            }
        }
    } else if (canvassingScreen->subScreenStep_ef_ == 2) {
        if (func_020a64a8(canvassingScreen->scrollingBackground_d8_) != 0) {
            SetSubBrightness(gameResources, 0, 0x18);
            canvassingScreen->subScreenStep_ef_ = 3;
        }
    } else if (canvassingScreen->subScreenStep_ef_ == 3) {
        if (IsSubBrightnessTransitionActive(gameResources) == 0) {
            canvassingScreen->subScreenState_ed_ = 2;
            canvassingScreen->subScreenStep_ef_ = 0;
        }
    }
}

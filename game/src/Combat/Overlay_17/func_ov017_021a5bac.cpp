#if defined(jpn)
enum { Enum_ov017_021a5bac_16832 = 0x3fa0, Enum_ov017_021a5bac_16824 = 0x3f98, Enum_ov017_021a5bac_16828 = 0x3f9c, Enum_ov017_021a5bac_16820 = 0x3f94, Enum_ov017_021a5bac_16532 = 0x3e74, Enum_ov017_021a5bac_16528 = 0x3e70 };
#else
enum { Enum_ov017_021a5bac_16832 = 0x41c0, Enum_ov017_021a5bac_16824 = 0x41b8, Enum_ov017_021a5bac_16828 = 0x41bc, Enum_ov017_021a5bac_16820 = 0x41b4, Enum_ov017_021a5bac_16532 = 0x4094, Enum_ov017_021a5bac_16528 = 0x4090 };
#endif

#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "std_library_functions.h"

extern "C" unsigned int GetMainBG1CharacterBase(void);

struct Struct_ov017_021a5ad0;
extern "C" void func_ov017_021a5ad0(struct Struct_ov017_021a5ad0* arg0, int arg1, int arg2);
extern "C" void func_ov017_021a5b08(struct Struct_ov017_021a5ad0* arg0, int arg1);

struct TextWindowManager_0205d1e0;
extern "C" void ClearTextWindowManagerBGScreenData_0205d1e0(struct TextWindowManager_0205d1e0* windowManager);
struct TextWindowManager_0205d274;
extern "C" void FlushTextWindowManagerBGScreenData_0205d274(struct TextWindowManager_0205d274* windowManager);
struct TextWindowManager_0205d2bc;
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(struct TextWindowManager_0205d2bc* windowManager);
struct TextWindowManager_0205d048;
extern "C" void ResetTextWindowManager_0205d048(struct TextWindowManager_0205d048* windowManager);

extern "C" void func_ov017_021a5b48(unsigned char* arg0);

// USA: UnloadPutMapAwayButton_ov017_021a5bac
#pragma opt_common_subs off
extern "C" ARM void UnloadPutMapAwayButton_ov017_021a5bac(unsigned char* gameResources) {
    if (*(int*)(gameResources + Enum_ov017_021a5bac_16832) == 0) {
        return;
    }

    if (*(int*)(gameResources + Enum_ov017_021a5bac_16824) != 0) {
        volatile unsigned int* displayControl = (volatile unsigned int*)0x4000000;
        *displayControl = (*displayControl & ~0x1f00) | 0x100;

        if (*(int*)(gameResources + Enum_ov017_021a5bac_16828) >= 0) {
            ((BackgroundLoader*)((int)BackgroundLoader::GetInstance()))->RemoveTask((int)(*(int*)(gameResources + Enum_ov017_021a5bac_16828)));
            *(int*)(gameResources + Enum_ov017_021a5bac_16828) = -1;
        }

        volatile unsigned short* blendControl = (volatile unsigned short*)0x4000050;
        *blendControl = 0;
        volatile unsigned short* bg0Control = (volatile unsigned short*)0x4000008;
        *bg0Control = (*bg0Control & ~3) | 1;

        if (*(int*)(gameResources + Enum_ov017_021a5bac_16820) != 0) {
            memset((void*)GetMainBG1CharacterBase(), 0, 0x20);
            func_ov017_021a5ad0((struct Struct_ov017_021a5ad0*)(gameResources + Enum_ov017_021a5bac_16532), 2, 0x800);

            void* windowManager = *(void**)(gameResources + Enum_ov017_021a5bac_16528);
            ClearTextWindowManagerBGScreenData_0205d1e0((struct TextWindowManager_0205d1e0*)windowManager);
            FlushTextWindowManagerBGScreenData_0205d274((struct TextWindowManager_0205d274*)windowManager);
            CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((struct TextWindowManager_0205d2bc*)windowManager);

            func_ov017_021a5b08((struct Struct_ov017_021a5ad0*)(gameResources + Enum_ov017_021a5bac_16532), 2);

            ResetTextWindowManager_0205d048((struct TextWindowManager_0205d048*)windowManager);

            *displayControl = (*displayControl & ~0x1f00) | 0x1300;
        }
    }

    func_ov017_021a5b48(gameResources);
}

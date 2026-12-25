#if defined(jpn)
#define R(j,u) (j)
#define func_ov013_021864f0 func_ov013_02187820
#define func_ov013_0218678c func_ov013_02187ab8
#define func_ov013_0218683c func_ov013_02187b68
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Cache.h"

extern "C" int GetFontLoader_02094a00(void);
struct FontLoader_02094ab0;
extern "C" void CancelFontLoad_02094ab0(struct FontLoader_02094ab0* loader);

struct BGControlSave_02074bd0;
extern "C" void RestoreMainBGControl_02074bd0(struct BGControlSave_02074bd0* save);

struct TextWindowManager_0205d1e0;
extern "C" void ClearTextWindowManagerBGScreenData_0205d1e0(struct TextWindowManager_0205d1e0*);
struct TextWindowManager_0205d274;
extern "C" void FlushTextWindowManagerBGScreenData_0205d274(struct TextWindowManager_0205d274*);
struct TextWindowManager_0205d2bc;
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(struct TextWindowManager_0205d2bc*);
extern "C" void ResetTextWindowManager_0205d048(void*);

extern "C" void LoadToMainBG1CharacterData(int, int, unsigned int);

// USA: CloseProfileMenu_ov012_02185af0
extern "C" ARM void CloseProfileMenu_ov012_02185af0(unsigned char* profileMenu) {
    CancelFontLoad_02094ab0((struct FontLoader_02094ab0*)GetFontLoader_02094a00());

    volatile unsigned int* mainDisplayControl = (volatile unsigned int*)0x4000000;
    *mainDisplayControl = (*mainDisplayControl & ~0x1f00) | 0x100;
    *(volatile unsigned short*)((char*)mainDisplayControl + 0x50) = 0;

    RestoreMainBGControl_02074bd0((struct BGControlSave_02074bd0*)(profileMenu + R(0,8)));

    ClearTextWindowManagerBGScreenData_0205d1e0((struct TextWindowManager_0205d1e0*)(profileMenu + R(0x90,0xac)));
    FlushTextWindowManagerBGScreenData_0205d274((struct TextWindowManager_0205d274*)(profileMenu + R(0x90,0xac)));
    CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((struct TextWindowManager_0205d2bc*)(profileMenu + R(0x90,0xac)));
    ResetTextWindowManager_0205d048((void*)(profileMenu + R(0x90,0xac)));

    memset(*(void**)(profileMenu + R(0x134c,0x137c)), 0, 0x20);
    CleanInvalidateCacheRange((const void*)(*(void**)(profileMenu + R(0x134c,0x137c))), 0x20);
    LoadToMainBG1CharacterData((int)*(void**)(profileMenu + R(0x134c,0x137c)), 0, 0x20);

    *(int*)(profileMenu + R(0x1344,0x1374)) = 0;
    *(int*)(profileMenu + R(0x134c,0x137c)) = 0;

    void* allocators[5];
    allocators[0] = profileMenu + R(0x18,0x20);
    allocators[1] = profileMenu + R(0x2c,0x34);
    allocators[2] = profileMenu + R(0x40,0x48);
    allocators[3] = profileMenu + R(0x54,0x5c);
    allocators[4] = profileMenu + R(0x68,0x70);

    for (int i = 0; i < 5; i++) {
        SafeAllocator* allocator = (SafeAllocator*)allocators[i];
        if (allocator->GetSignedAllocator()) {
            allocator->Destroy();
        }
    }
}

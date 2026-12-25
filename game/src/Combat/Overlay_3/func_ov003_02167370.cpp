#include <globaldefs.h>
#include "Combat/MenuNodeChain.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "Graphics/BGLayer.h"

#if defined(jpn)
enum { Enum_ov003_02167370_100 = 0x34 };
enum { Enum_ov003_02167370_96 = 0x30 };
#else
enum { Enum_ov003_02167370_100 = 0x64 };
enum { Enum_ov003_02167370_96 = 0x60 };
#endif

struct BGControlSave_02074bf4;
extern "C" void RestoreSubBGControl_02074bf4(struct BGControlSave_02074bf4* save);
extern "C" int DisableSubBGVRAMBanks(void);
extern "C" void MapVRAMBanksToSubBG(int);
extern "C" void MapVRAMBanksToSubObj(int value);
struct BGLayer_02020cb8_3;
struct TextWindow_0204c754;
extern "C" void ResetTextWindow_0204c754(struct TextWindow_0204c754* textWindow);

// USA: func_ov003_02167370
extern "C" ARM void func_ov003_02167370(char* arg0) {
    int var0 = (int)BackgroundLoader::GetInstance();
    if (*(int*)(arg0 + Enum_ov003_02167370_100) >= 0) {
        ((BackgroundLoader*)(var0))->RemoveTask((int)(*(int*)(arg0 + Enum_ov003_02167370_100)));
        *(int*)(arg0 + Enum_ov003_02167370_100) = -1;
    }

    volatile unsigned int* var1 = (volatile unsigned int*)0x4001010;
    var1[0] = 0;
    var1[1] = 0;

    if (*(void**)(arg0 + 0x10) != 0) {
        CancelMenuLayout_0207f8bc(*(MenuLayout_0207f7f0**)(arg0 + 0x10));
    }
    RestoreSubBGControl_02074bf4((struct BGControlSave_02074bf4*)(arg0 + 0x1c));

    volatile unsigned int* var2 = (volatile unsigned int*)0x4001000;
    *var2 = (*var2 & ~0x1f00) | (*(int*)(arg0 + Enum_ov003_02167370_96) << 8);

    DisableSubBGVRAMBanks();
    MapVRAMBanksToSubBG(*(int*)(arg0 + 0x14));
    MapVRAMBanksToSubObj(*(int*)(arg0 + 0x18));

    if (*(void**)(arg0 + 8) != 0) {
        ((BGLayer*)(*(struct BGLayer_02020cb8_3**)(arg0 + 8)))->MaybeDestroy();
        *(int*)(arg0 + 8) = 0;
    }
    if (*(void**)(arg0 + 0xc) != 0) {
        ResetTextWindow_0204c754(*(struct TextWindow_0204c754**)(arg0 + 0xc));
        *(int*)(arg0 + 0xc) = 0;
    }
    if (*(void**)(arg0 + 0x10) != 0) {
        CancelMenuLayout_0207f8bc(*(MenuLayout_0207f7f0**)(arg0 + 0x10));
        *(int*)(arg0 + 0x10) = 0;
    }
    if (*(int*)arg0 != 0) {
        *(int*)arg0 = 0;
    }
    if (*(int*)(arg0 + 4) == 0) return;

    for (int var3 = 0; var3 < 3; var3++) {
        if (((SafeAllocator*)(*(char**)(arg0 + 4) + var3 * 0x14))->GetSignedAllocator() != 0) {
            ((SafeAllocator*)(*(char**)(arg0 + 4) + var3 * 0x14))->Destroy();
        }
    }
}

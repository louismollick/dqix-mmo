#if defined(jpn)
enum {Enum_ov023_021e2f38_1584=0x568, Enum_ov023_021e2f38_292=0x120, Enum_ov023_021e2f38_288=0x11c, Enum_ov023_021e2f38_728=0x228, Enum_ov023_021e2f38_732=0x22c, Enum_ov023_021e2f38_736=0x230};
#else
enum {Enum_ov023_021e2f38_1584=0x630, Enum_ov023_021e2f38_292=0x124, Enum_ov023_021e2f38_288=0x120, Enum_ov023_021e2f38_728=0x2d8, Enum_ov023_021e2f38_732=0x2dc, Enum_ov023_021e2f38_736=0x2e0};
#endif
#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "Graphics/OBJSpriteSet.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

extern "C" void* func_020d6c00(void);
struct GlobalFlags_02038598_4;
extern "C" void ClearGlobalFlags_020466f4(struct GlobalFlags_02038598_4*, unsigned int);
extern "C" void func_ov005_02154198(void*);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void RequestBMDJEntryVisibilityRestore_02017d68(void* zone);
extern "C" void DestroyCharacterModel_ov023_021e4f18(void* characterModel);
extern "C" int GetMessageWindow_020421a0(void);
struct MessageWindow_02045cac;
extern "C" void ClearMessageGlyphs_02045cac(struct MessageWindow_02045cac*);
extern "C" void ResetMessageWindow_02043204(char*);
extern "C" void CloseMessageWindow_02043124(int);

// USA: ReleaseEquipMenuResources_ov023_021e2f38
extern "C" ARM void ReleaseEquipMenuResources_ov023_021e2f38(void* equipMenu) {
    char* equipMenuBytes = (char*)equipMenu;

    ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)func_020d6c00(), 0xf);

    int backgroundLoader = (int)BackgroundLoader::GetInstance();
    if (*(int*)(equipMenuBytes + Enum_ov023_021e2f38_1584) > 0) {
        ((BackgroundLoader*)(backgroundLoader))->RemoveTask((int)(*(int*)(equipMenuBytes + Enum_ov023_021e2f38_1584)));
        *(int*)(equipMenuBytes + Enum_ov023_021e2f38_1584) = -1;
    }

    FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
    ClearLoadedFontSets_02094b40(fontLoader);
    CancelFontLoad_02094ab0(fontLoader);

    if (*(void**)(equipMenuBytes + 0x0) != 0) {
        func_ov005_02154198(*(void**)(equipMenuBytes + 0x0));
        *(void**)(equipMenuBytes + 0x0) = 0;
        RequestBMDJEntryVisibilityRestore_02017d68(GetZone3D_02012fe4());
    }

    DestroyCharacterModel_ov023_021e4f18(*(void**)(equipMenuBytes + Enum_ov023_021e2f38_292));
    if (*(void**)(equipMenuBytes + Enum_ov023_021e2f38_288) != 0) {
        DestroyCharacterModel_ov023_021e4f18(*(void**)(equipMenuBytes + Enum_ov023_021e2f38_288));
    }
    if (*(void**)(equipMenuBytes + 0xc8) != 0) {
        ((OBJSpriteSet*)(*(void**)(equipMenuBytes + 0xc8)))->Destroy();
    }

    ((SafeAllocator*)(equipMenuBytes + 0x90))->Destroy();
    ((SafeAllocator*)(equipMenuBytes + 0x7c))->Destroy();
    ((SafeAllocator*)(equipMenuBytes + 0x68))->Destroy();
    ((SafeAllocator*)(equipMenuBytes + 0x54))->Destroy();
    ((SafeAllocator*)(equipMenuBytes + 0x40))->Destroy();
    ((SafeAllocator*)(equipMenuBytes + 0x2c))->Destroy();

    *(int*)(equipMenuBytes + 0xc0) = 0;
    *(int*)(equipMenuBytes + 0xc4) = 0;

    int messageWindow = GetMessageWindow_020421a0();
    ClearMessageGlyphs_02045cac((struct MessageWindow_02045cac*)messageWindow);
    ResetMessageWindow_02043204((char*)messageWindow);
    CloseMessageWindow_02043124(messageWindow);

    *(int*)((char*)messageWindow + Enum_ov023_021e2f38_728) = 0;
    *(int*)((char*)messageWindow + Enum_ov023_021e2f38_732) = 0;
    *(int*)((char*)messageWindow + Enum_ov023_021e2f38_736) = 0;
}

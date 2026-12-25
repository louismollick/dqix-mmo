#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/StringList.h"

#if defined(jpn)
enum { Enum_ov003_0217db88_144 = 0x8c };
enum { Enum_ov003_0217db88_148 = 0x90 };
enum { Enum_ov003_0217db88_152 = 0x94 };
enum { Enum_ov003_0217db88_56 = 0x34 };
enum { Enum_ov003_0217db88_164 = 0xa0 };
enum { Enum_ov003_0217db88_184 = 0xb4 };
enum { Enum_ov003_0217db88_60 = 0x38 };
enum { Enum_ov003_0217db88_204 = 0xc8 };
#else
enum { Enum_ov003_0217db88_144 = 0x90 };
enum { Enum_ov003_0217db88_148 = 0x94 };
enum { Enum_ov003_0217db88_152 = 0x98 };
enum { Enum_ov003_0217db88_56 = 0x38 };
enum { Enum_ov003_0217db88_164 = 0xa4 };
enum { Enum_ov003_0217db88_184 = 0xb8 };
enum { Enum_ov003_0217db88_60 = 0x3c };
enum { Enum_ov003_0217db88_204 = 0xcc };
#endif


extern "C" void ResetTextWindowManager_0205d048(void* windowManager);
struct BGLayer_02020cb8_3;
struct TextWindow_0204c754;
extern "C" void ResetTextWindow_0204c754(struct TextWindow_0204c754* textWindow);
struct Struct_0205a244;
struct StringTable_0201099c_14;

// USA: DestroyRoomSelectMenu_ov003_0217db88
extern "C" ARM void DestroyRoomSelectMenu_ov003_0217db88(void* roomSelectMenu) {
    unsigned char* roomSelectMenuBytes = (unsigned char*)roomSelectMenu;

    ResetTextWindowManager_0205d048(*(void**)(roomSelectMenuBytes + Enum_ov003_0217db88_144));

    int bgLayerIndex;
    for (bgLayerIndex = 0; bgLayerIndex < 2; bgLayerIndex++) {
        ((BGLayer*)((struct BGLayer_02020cb8_3*)(*(char**)(roomSelectMenuBytes + Enum_ov003_0217db88_148) + bgLayerIndex * 0x20)))->MaybeDestroy();
    }

    int textWindowIndex;
    for (textWindowIndex = 0; textWindowIndex < 1; textWindowIndex++) {
        ResetTextWindow_0204c754((struct TextWindow_0204c754*)(*(char**)(roomSelectMenuBytes + Enum_ov003_0217db88_152) + textWindowIndex * 0xe0));
    }

    ((OBJSpriteSet::List*)((struct Struct_0205a244*)(*(void**)(roomSelectMenuBytes + Enum_ov003_0217db88_56))))->Destroy();

    if (((SafeAllocator*)(roomSelectMenuBytes + Enum_ov003_0217db88_164))->GetSignedAllocator() != NULL) {
        ((SafeAllocator*)(roomSelectMenuBytes + Enum_ov003_0217db88_164))->Destroy();
    }
    if (((SafeAllocator*)(roomSelectMenuBytes + Enum_ov003_0217db88_184))->GetSignedAllocator() != NULL) {
        ((SafeAllocator*)(roomSelectMenuBytes + Enum_ov003_0217db88_184))->Destroy();
    }
    ((OBJSpriteSet*)(roomSelectMenuBytes + Enum_ov003_0217db88_60))->Destroy();
    ((StringList*)((struct StringTable_0201099c_14*)(roomSelectMenuBytes + Enum_ov003_0217db88_204)))->Destroy();

    volatile unsigned int* displayControl = (volatile unsigned int*)0x4000000;
    *displayControl = (*displayControl & ~0x1f00) | ((unsigned int)*(int*)roomSelectMenuBytes << 8);
}

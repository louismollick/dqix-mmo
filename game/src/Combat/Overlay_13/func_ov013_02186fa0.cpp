#define R(j,u) (u)
#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "Filesystem/BackgroundLoader.h"
#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"
#include "Graphics/BGLayer.h"
#include "NitroSDK/Cache.h"

struct BGLayer_0204af14;

struct BGControlSave_02074bd0;
extern "C" void RestoreMainBGControl_02074bd0(struct BGControlSave_02074bd0* save);

struct BGControlSave_02074bf4;
extern "C" void RestoreSubBGControl_02074bf4(struct BGControlSave_02074bf4* save);

// USA: DestroySkillEntriesPanel_ov013_02186fa0
extern "C" ARM void DestroySkillEntriesPanel_ov013_02186fa0(unsigned char* panel) {
    FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
    ClearLoadedFontSet_02094b38(fontLoader, 0x68);
    CancelFontLoad_02094ab0(fontLoader);

    if (panel[R(0x50,0x64)] == 0) {
        void* sprite = ((void*)((BGLayer*)((struct BGLayer_0204af14*)(panel + 0x28)))->GetSprite(0));
        void* indexBuffer;
        if (sprite != 0 && (indexBuffer = *(void**)((char*)sprite + 0xc)) != 0) {
            memset(indexBuffer, 0, 0x600);
            CleanInvalidateCacheRange((const void*)(indexBuffer), 0x20);
            LoadToMainBG1CharacterData((const void*)((int)indexBuffer), 0, 0x20);
            // The sprite has 24 rows. Upload the layer's own cleared 32-row
            // map so the last eight rows never read past the sprite.
            BGLayer* layer = (BGLayer*)(panel + 0x28);
            layer->PrepareIndexBuffer(nullptr);
            layer->CleanCacheAndUploadIndexBuffer(nullptr);
        }

        RestoreMainBGControl_02074bd0((struct BGControlSave_02074bd0*)(panel + 0x14));
        {
            volatile unsigned int* mainDisplayControl = (unsigned int*)0x4000000;
            *mainDisplayControl = (*mainDisplayControl & ~0x1f00) | (*(unsigned int*)(panel + R(0x4c,0x60)) << 8);
        }
    } else {
        RestoreSubBGControl_02074bf4((struct BGControlSave_02074bf4*)(panel + 0x14));
        {
            volatile unsigned int* subDisplayControl = (unsigned int*)0x4001000;
            *subDisplayControl = (*subDisplayControl & ~0x1f00) | (*(unsigned int*)(panel + R(0x4c,0x60)) << 8);
        }
    }

    if (*(int*)(panel + R(0x48,0x5c)) >= 0) {
        int loader = (int)BackgroundLoader::GetInstance();
        ((BackgroundLoader*)(loader))->RemoveTask((int)(*(int*)(panel + R(0x48,0x5c))));
        *(int*)(panel + R(0x48,0x5c)) = -1;
    }

    if (*(void**)(panel + 0x0) == 0) return;

    unsigned char i;
    for (i = 0; i < R(4,5); i++) {
        ((SafeAllocator*)(*(void**)(panel + 0x0)))[i].Destroy();
    }
}

#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/PAC.h"

#if defined(jpn)
enum { Enum_ov012_021861e0_19 = 17, Enum_ov012_021861e0_4964 = 0x133c, Enum_ov012_021861e0_4960 = 0x1338, Enum_ov012_021861e0_4956 = 0x1334, Enum_ov012_021861e0_5008 = 0x135c, Enum_ov012_021861e0_92 = 0x54 };
#else
enum { Enum_ov012_021861e0_19 = 19, Enum_ov012_021861e0_4964 = 0x1364, Enum_ov012_021861e0_4960 = 0x1360, Enum_ov012_021861e0_4956 = 0x135c, Enum_ov012_021861e0_5008 = 0x1390, Enum_ov012_021861e0_92 = 0x5c };
#endif

struct Sprite_02043368_2;
struct SpriteAnimationList_02043368;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;

// USA: LoadProfileMenuSprites_ov012_021861e0
extern "C" ARM void LoadProfileMenuSprites_ov012_021861e0(char* profileMenu) {
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    for (unsigned char i = 0; i < Enum_ov012_021861e0_19; ++i)
        ((OBJSpriteSet::Metatile*)((Sprite_02043368_2*)(*(char**)(profileMenu + Enum_ov012_021861e0_4964) + i * 0x28)))->Reset();
    ((OBJSpriteSet::List*)(*(SpriteAnimationList_02043368**)(profileMenu + Enum_ov012_021861e0_4960)))->Reset();
    ((OBJSpriteSet*)(*(char**)(profileMenu + Enum_ov012_021861e0_4956)))->Reset();
    *(unsigned char*)(*(char**)(profileMenu + Enum_ov012_021861e0_4956) + 0x50) = 0;
    char* spriteSetForMetatiles = *(char**)(profileMenu + Enum_ov012_021861e0_4956);
    *(void**)(spriteSetForMetatiles + 0x40) = *(void**)(profileMenu + Enum_ov012_021861e0_4964);
    *(short*)(spriteSetForMetatiles + 0x4c) = Enum_ov012_021861e0_19;
    void* spriteList = *(void**)(profileMenu + Enum_ov012_021861e0_4960);
    char* spriteSetForList = *(char**)(profileMenu + Enum_ov012_021861e0_4956);
    *(void**)(spriteSetForList + 0x3c) = spriteList;

    void* fileName;
    void* pacData;
    unsigned int pacSize;
    int fileSize;
    loader->GetLoadedFileByID(*(int*)(profileMenu + Enum_ov012_021861e0_5008), &pacData, &pacSize);
    int fileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)pacData));
    ((SafeAllocator*)(profileMenu + Enum_ov012_021861e0_92))->Reset();
    for (int i = 0; i < fileCount; ++i) {
        void* fileData = GetFileInPACByIndex((void*)((PacEntry_02020aec*)pacData), i, (const char**)(&fileName), (unsigned int*)(&fileSize));
        ((OBJSpriteSet*)(*(char**)(profileMenu + Enum_ov012_021861e0_4956)))->LoadFromNitroFile((void*)(fileData), fileSize, (SafeAllocator*)(profileMenu + Enum_ov012_021861e0_92));
    }
    loader->RemoveTask(*(int*)(profileMenu + Enum_ov012_021861e0_5008));
    *(int*)(profileMenu + Enum_ov012_021861e0_5008) = -1;
}

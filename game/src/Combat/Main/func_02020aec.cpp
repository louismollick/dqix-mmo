#include <globaldefs.h>
#if defined(jpn)
#define IS_JPN 1
#else
#define IS_JPN 0
#endif

#include "Filesystem/BackgroundLoader.h"
#include "Combat/MapDisplay.h"
#include "Graphics/OBJSpriteSet.h"

#if defined(jpn)
#define func_0203be4c func_0203b8a4
#endif

#if defined(jpn)
#define func_0203bd08 func_0203b760
#endif

struct Struct_020534ac;

extern "C" void* GetSpriteTextManager_0203bd14();
extern "C" void* func_0203bd08(void);
extern "C" void* func_0203be4c(void);

struct PacEntry_02020aec;


// USA: LoadMinimapSprites_02020aec
extern "C" ARM void LoadMinimapSprites_02020aec(Struct_02020554* subScreenDisplay, Type_02020aec loadTaskId, SafeAllocator* allocator) {
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    void* fileData = 0;
    unsigned int length = 0;
    #if defined(jpn)
    loader->GetLoadedFileByID(loadTaskId, &fileData, &length);
#else
    loader->GetLoadedFileByID(*loadTaskId, &fileData, &length);
#endif

    char* spriteTextManager = (char*)GetSpriteTextManager_0203bd14();
    *(int*)(spriteTextManager + (IS_JPN ? 0x608 : 0x508)) = 0x2000;
    func_0203bd08();

    char* subOAMEntries = (char*)func_0203be4c() + 0x2c0;
    spriteTextManager = (char*)GetSpriteTextManager_0203bd14();
    *(char**)spriteTextManager = subOAMEntries;

    ((OBJSpriteSet*)(&subScreenDisplay->spriteSet_94_))->LoadFromPAC((void*)((PacEntry_02020aec*)fileData), length, (SafeAllocator*)(allocator));

    loader = BackgroundLoader::GetInstance();
#if defined(jpn)
    loader->RemoveTask(loadTaskId);
#else
    loader->RemoveTask(*loadTaskId);
    *loadTaskId = -1;
#endif

    ((OBJSpriteSet*)((int)&subScreenDisplay->spriteSet_94_))->SetMetatileTransformFlags((OBJSpriteSet::Metatile*)((char*)&subScreenDisplay->metatiles_e8_[9]), 1, 1);
    ((OBJSpriteSet*)((int)&subScreenDisplay->spriteSet_94_))->SetMetatileTransformFlags((OBJSpriteSet::Metatile*)((char*)&subScreenDisplay->metatiles_e8_[11]), 1, 1);
}

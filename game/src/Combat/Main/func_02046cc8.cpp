#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Resource/GameResources.h"
#include "Graphics/TextureArena.h"
#include "NitroSDK/Graphics3D/Graphics3D.h"
void Nitro3D_SetModelPolygonID(Nitro3DModel* model, int id);

#if defined(jpn)
enum { Enum_02046cc8_716 = 0x27c };
#else
enum { Enum_02046cc8_716 = 0x2cc };
#endif


struct TextureVRAMArea_0203d028;
struct Struct_02040774_2;
extern "C" void SetObject3DPosition_020407b4(struct Struct_02040774_2* object, int x, int y, int z);

// USA: LoadBattleTransitionObject_02046cc8
extern "C" ARM int LoadBattleTransitionObject_02046cc8(void* transitionEffect) {
    char* textureVRAMAreas;
    void* gameResources;
    BackgroundLoader* loader;
    SafeAllocator* allocator;
    void* fileData;
    unsigned int fileSize;
    ObjectArchiveLoadInfo loadInfo;

    if (*(int*)((char*)transitionEffect + 0xe8) != 0) {
        return 1;
    }
    if (*(int*)((char*)transitionEffect + 0xec) < 0) {
        return 0;
    }

    GameState::GetInstance();
    gameResources = GetGameResources();
    allocator = *(SafeAllocator**)((char*)transitionEffect + 0x38);
    if (allocator == NULL) {
        allocator = (SafeAllocator*)((char*)transitionEffect + 0x24);
    }
    loader = BackgroundLoader::GetInstance();

    if (loader->GetTaskStatus(*(int*)((char*)transitionEffect + 0xec)) != 0) {
        textureVRAMAreas = (char*)gameResources + Enum_02046cc8_716;
        if (*(unsigned char*)((char*)transitionEffect + 0x1d) != 0) {
            ((TextureArena*)((struct TextureVRAMArea_0203d028*)(textureVRAMAreas + 0xc40)))->Reset();
            ((TextureArena*)(textureVRAMAreas + 0xc40))->Restore();

            loader->GetLoadedFileByID(*(int*)((char*)transitionEffect + 0xec), &fileData, &fileSize);
            if (fileData != NULL && allocator->GetSignedAllocator() != NULL) {
                Object3D* object = (Object3D*)((char*)transitionEffect + 0x3c);
                object->Initialize();
                loadInfo.fileData = fileData;
                loadInfo.unk_8 = fileSize;
                loadInfo.allocator = allocator;
                loadInfo.unk_10 = 1;
                object->LoadFromCHRArchive(&loadInfo);
                void* model = *(void**)((char*)transitionEffect + 0x44);
                Nitro3D_SetModelPolygonID((Nitro3DModel*)(*(void**)((char*)model + 0x54)), 0x3d);
                SetObject3DPosition_020407b4((struct Struct_02040774_2*)object, 0, -0xa000, 0x1000);
                object->MaybeSetBCFGAnimation(0, 0);
            }
            ((TextureArena*)(textureVRAMAreas + 0xc40))->Save();
        }
        loader->RemoveTask(*(int*)((char*)transitionEffect + 0xec));
        *(int*)((char*)transitionEffect + 0xec) = -1;
        return 1;
    }
    return 0;
}

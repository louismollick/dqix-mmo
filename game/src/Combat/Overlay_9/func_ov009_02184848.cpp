#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif
struct CompanionCreationMenu_ov009_021842a0;

extern "C" void* func_020d6c00(void);
struct GlobalFlags_02038598_4;
extern "C" void ClearGlobalFlags_020466f4(struct GlobalFlags_02038598_4* globalFlags, unsigned int mask);
extern "C" void DestroyCharacterModel_ov023_021e4f18(void* characterModel);
extern "C" int GetMessageWindow_020421a0();
struct MessageWindow_02045cac;
extern "C" void ClearMessageGlyphs_02045cac(struct MessageWindow_02045cac* window);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void CloseMessageWindow_02043124(char* window);
extern "C" void* GetSpriteTextManager_0203bd14();
extern "C" void func_0203c4c4(char* arg0);
struct BGLayer_0204b010;
struct BGLayer_02020cb8_3;
struct TextWindowManager_0205d048;
extern "C" void ResetTextWindowManager_0205d048(struct TextWindowManager_0205d048* windowManager);
extern "C" void* __clear(void* arg0, int arg1);

// USA: DestroyCompanionCreation_ov009_02184848
extern "C" ARM void DestroyCompanionCreation_ov009_02184848(CompanionCreationMenu_ov009_021842a0* menu) {
    char* menuBytes = (char*)menu;
    if (*(unsigned char*)(menuBytes + R(0xd59,0xd95)) == 1) {
        ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)func_020d6c00(), 0xf);
    }

    DestroyCharacterModel_ov023_021e4f18(*(void**)(menuBytes + R(0x7b4,0x7f0)));
    DestroyCharacterModel_ov023_021e4f18(*(void**)(menuBytes + R(0x7b8,0x7f4)));

    void* messageWindow = (void*)GetMessageWindow_020421a0();
    ClearMessageGlyphs_02045cac((struct MessageWindow_02045cac*)messageWindow);
    ResetMessageWindow_02043204((char*)messageWindow);
    CloseMessageWindow_02043124((char*)messageWindow);

    if (*(void**)(menuBytes + R(0x79c,0x7d8)) != 0) {
        ((OBJSpriteSet*)(*(void**)(menuBytes + R(0x79c,0x7d8))))->Destroy();
    }
    if (*(void**)(menuBytes + R(0x7a8,0x7e4)) != 0) {
        ((OBJSpriteSet*)(*(void**)(menuBytes + R(0x7a8,0x7e4))))->Destroy();
    }
    func_0203c4c4((char*)GetSpriteTextManager_0203bd14());

    {
        void* bgLayers[6];
        bgLayers[0] = menuBytes + R(0xfc,0x138);
        bgLayers[1] = menuBytes + R(0x11c,0x158);
        bgLayers[2] = menuBytes + R(0x13c,0x178);
        bgLayers[3] = menuBytes + R(0x15c,0x198);
        bgLayers[4] = menuBytes + R(0x17c,0x1b8);
        bgLayers[5] = menuBytes + R(0x19c,0x1d8);
        for (int i = 0; i < 6; i++) {
            void* bgLayer = bgLayers[i];
            ((BGLayer*)((BGLayer_0204b010*)bgLayer))->PrepareIndexBuffer((void*)(0));
            ((BGLayer*)(bgLayer))->CleanIndexBufferCache((const void*)(0));
            ((BGLayer*)(bgLayer))->UploadIndexBuffer((const void*)(0));
            ((BGLayer*)((struct BGLayer_02020cb8_3*)bgLayer))->MaybeDestroy();
        }
    }

    ResetTextWindowManager_0205d048((struct TextWindowManager_0205d048*)(menuBytes + R(0x1bc,0x1f8)));
    ResetTextWindowManager_0205d048((struct TextWindowManager_0205d048*)(menuBytes + R(0x278,0x2b4)));
    *(int*)(menuBytes + R(0xd8,0xf8)) = 0;
    *(int*)(menuBytes + R(0x794,0x7d0)) = 0;
    *(int*)(menuBytes + R(0x798,0x7d4)) = 0;

    if (*(void**)(menuBytes + R(0xa4,0xb8)) != 0) {
        ((SafeAllocator*)(*(void**)(menuBytes + R(0xa4,0xb8))))->Destroy();
        ((SafeAllocator*)((char*)(*(void**)(menuBytes + R(0xa4,0xb8))) + 0x14))->Destroy();
    }
    if (*(void**)(menuBytes + R(0xa0,0xb4)) != 0) {
        ((SafeAllocator*)(*(void**)(menuBytes + R(0xa0,0xb4))))->Destroy();
    }

    SafeAllocator* allocators[R(9,10)];
    __clear(allocators, R(0x24,0x28));
#if defined(jpn)
    allocators[0] = (SafeAllocator*)(menuBytes + 0x8c);
    allocators[1] = (SafeAllocator*)(menuBytes + 0x78);
    allocators[2] = (SafeAllocator*)(menuBytes + 0x64);
    allocators[3] = (SafeAllocator*)(menuBytes + 0x50);
    allocators[4] = (SafeAllocator*)(menuBytes + 0x3c);
    allocators[5] = (SafeAllocator*)(menuBytes + 0x28);
    allocators[6] = (SafeAllocator*)(menuBytes + 0x14);
    allocators[7] = (SafeAllocator*)menuBytes;
#else
    allocators[0] = (SafeAllocator*)(menuBytes + 0xa0);
    allocators[1] = (SafeAllocator*)(menuBytes + 0x8c);
    allocators[2] = (SafeAllocator*)(menuBytes + 0x78);
    allocators[3] = (SafeAllocator*)(menuBytes + 0x64);
    allocators[4] = (SafeAllocator*)(menuBytes + 0x50);
    allocators[5] = (SafeAllocator*)(menuBytes + 0x3c);
    allocators[6] = (SafeAllocator*)(menuBytes + 0x28);
    allocators[7] = (SafeAllocator*)(menuBytes + 0x14);
    allocators[8] = (SafeAllocator*)menuBytes;
#endif

    int allocatorIndex = 0;
    while (allocators[allocatorIndex] != 0) {
        if (allocators[allocatorIndex]->GetSignedAllocator() != 0) {
            allocators[allocatorIndex]->Destroy();
        }
        allocatorIndex++;
    }
}

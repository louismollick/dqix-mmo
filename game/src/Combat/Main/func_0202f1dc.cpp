#include <globaldefs.h>
#include "World/ZoneLootableRecord.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "Graphics/SPRSprite.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

struct Struct_02012fa4;
extern "C" void ResetWindowFrame_0202f1a4(char* frame);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);

extern AllocatorUnion gMainHeap_02114e20;

// USA: ReleaseWindowFrame_0202f1dc
extern "C" ARM void ReleaseWindowFrame_0202f1dc(char* frame) {
    char* sprite;
    int i;
    sprite = frame;
    for (i = 0; i < 8; i++) {
        ((SPRSprite*)((struct Struct_02012fa4*)sprite))->Release();
        sprite += 0x88;
    }

    if (*(SafeAllocator**)(frame + 0x444) != NULL) {
        SignedAllocatorHeader* allocatorHeader = (*(SafeAllocator**)(frame + 0x444))->GetSignedAllocator();
        (*(SafeAllocator**)(frame + 0x444))->Destroy();
        func_02012da4(&gMainHeap_02114e20, allocatorHeader);
        func_02012da4(&gMainHeap_02114e20, *(SafeAllocator**)(frame + 0x444));
    }

    ResetWindowFrame_0202f1a4(frame);
}

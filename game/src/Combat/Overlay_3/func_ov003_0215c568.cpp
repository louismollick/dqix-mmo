#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

#if defined(jpn)
#define func_020c9be0 func_020cb6ac
#endif


#if defined(jpn)
enum { Enum_ov003_0215c568_16384 = 0x3000 };
enum { Enum_ov003_0215c568_124 = 0x94 };
enum { Enum_ov003_0215c568_92 = 0x28 };
#else
enum { Enum_ov003_0215c568_16384 = 0x4000 };
enum { Enum_ov003_0215c568_124 = 0x7c };
enum { Enum_ov003_0215c568_92 = 0x5c };
#endif


extern "C" void func_020c9be0(void);
extern "C" int GetMessageWindow_020421a0(void);

// USA: CreateInnAllocators_ov003_0215c568
extern "C" ARM void CreateInnAllocators_ov003_0215c568(void* inn, SafeAllocator* allocator) {
    if (allocator == 0) return;

    void* buffer = allocator->Allocate(0x2000);
    if (buffer == 0) func_020c9be0();
    ((SafeAllocator*)inn)->CreateTypeA(buffer, 0x2000);

    buffer = allocator->Allocate(0x800);
    if (buffer == 0) func_020c9be0();
    ((SafeAllocator*)((char*)inn + 0x14))->CreateTypeA(buffer, 0x800);

    buffer = allocator->Allocate(Enum_ov003_0215c568_16384);
    if (buffer == 0) func_020c9be0();
    ((SafeAllocator*)((char*)inn + 0x28))->CreateTypeA(buffer, Enum_ov003_0215c568_16384);

    buffer = allocator->Allocate(0x400);
    if (buffer == 0) func_020c9be0();
    ((SafeAllocator*)((char*)inn + 0x3c))->CreateTypeA(buffer, 0x400);

    buffer = allocator->Allocate(0x2000);
    if (buffer == 0) func_020c9be0();
    ((SafeAllocator*)((char*)inn + 0x50))->CreateTypeA(buffer, 0x2000);

    int messageWindow = GetMessageWindow_020421a0();
    *(int*)((char*)inn + Enum_ov003_0215c568_124) = *(int*)(messageWindow + Enum_ov003_0215c568_92);
}

#if defined(jpn)
#define R(j,u) (j)
#define func_ov006_02155480 func_ov006_02156b68
#define data_ov011_021889a0 data_ov011_02189700
#define data_ov013_02187dd8 data_ov013_02188cf0
#define func_ov006_02154fe4 func_ov006_02156730
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

// USA: CreateSkillPointAllocationWindowsAllocators_ov013_02184cf0
extern "C" ARM void CreateSkillPointAllocationWindowsAllocators_ov013_02184cf0(void* allocationWindows, SafeAllocator* allocator) {
    if (allocator == 0) return;

    if (*(unsigned char*)((char*)allocationWindows + R(0x5cc,0x640)) != 0) {
        void* stringListBuffer = allocator->Allocate(0xc00);
        ((SafeAllocator*)((char*)allocationWindows + R(0x598,0x60c)))->CreateTypeA(stringListBuffer, 0xc00);
        return;
    }

    unsigned int freeSize = allocator->GetMaxPossibleAllocation();
    void* buffer = allocator->Allocate(freeSize);
    ((SafeAllocator*)allocationWindows)->CreateTypeA(buffer, freeSize);
    ((SafeAllocator*)allocationWindows)->Reset();
    void* stringListBuffer = ((SafeAllocator*)allocationWindows)->Allocate(0xc00);
    ((SafeAllocator*)((char*)allocationWindows + R(0x598,0x60c)))->CreateTypeA(stringListBuffer, 0xc00);
}

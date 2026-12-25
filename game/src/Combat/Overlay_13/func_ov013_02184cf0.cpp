#define R(j,u) (u)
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

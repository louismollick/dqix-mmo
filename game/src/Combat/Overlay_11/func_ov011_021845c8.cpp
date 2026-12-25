#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

extern "C" void InitHeapNode_ov011_021842a0(void* heap);

// USA: CreateMenuHeap_ov011_021845c8
extern "C" ARM void CreateMenuHeap_ov011_021845c8(char* menu, void* bufferStart, unsigned int bufferSize) {
    InitHeapNode_ov011_021842a0(menu);
    ((SafeAllocator*)(menu + 4))->CreateTypeB(bufferStart, bufferSize, 4);
}

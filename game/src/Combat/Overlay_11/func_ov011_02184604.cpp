#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

extern "C" void RemoveMenuObjectsInHeap_ov023_021f6844(void* objectList, unsigned int heapId);

// USA: DestroyMenuHeapTree_ov011_02184604
extern "C" ARM void DestroyMenuHeapTree_ov011_02184604(void* menu, unsigned char* heap) {
    if (!heap) return;
    DestroyMenuHeapTree_ov011_02184604(menu, *(unsigned char**)(heap + 0x18));
    DestroyMenuHeapTree_ov011_02184604(menu, *(unsigned char**)(heap + 0x1c));
    RemoveMenuObjectsInHeap_ov023_021f6844((unsigned char*)menu + 0x118, *(unsigned int*)(heap + 0x0));
    ((SafeAllocator*)(heap + 0x4))->Destroy();
}

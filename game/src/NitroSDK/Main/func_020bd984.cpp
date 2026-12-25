#include <globaldefs.h>
#include "NitroSDK/Memory/HMRFAllocator.h"

extern "C" void func_020bd99c(void* arg0);

struct Struct_0203a950 { HMRFAllocator* pAllocator_0_; };

// USA: DestroySoundHeap_020bd984
extern "C" ARM void DestroySoundHeap_020bd984(struct Struct_0203a950* heap) {
    func_020bd99c(heap);
    heap->pAllocator_0_->RemoveFromTree();
}

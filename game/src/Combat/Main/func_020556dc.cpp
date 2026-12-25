#include <globaldefs.h>
extern "C" void func_02056d10(struct Struct_020556dc*);
#include "Memory/SafeAllocator.h"


// USA: AllocateBeffEmitter_020556dc
extern "C" ARM bool AllocateBeffEmitter_020556dc(void** outEmitter, SafeAllocator* allocator) {
    void* emitter;
    if (allocator == NULL) return false;
    emitter = allocator->Allocate(0x170);
    *outEmitter = emitter;
    if (emitter == NULL) return false;
    func_02056d10((struct Struct_020556dc*)(emitter));
    return true;
}

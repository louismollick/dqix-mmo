#include <globaldefs.h>

extern "C" int DequeueValue_020c7ea0(void*, void*, int);
extern "C" void func_020c7f44(void*, void*, int);
extern "C" void InvalidateDataCacheRange(const void* addr, unsigned int size);

extern int data_021142e8;

// USA: PopFreeWirelessCommandBuffer_020d4064
extern "C" ARM void* PopFreeWirelessCommandBuffer_020d4064(void) {
    void* commandBuffer;
    if (DequeueValue_020c7ea0(&data_021142e8, &commandBuffer, 0) == 0) {
        return NULL;
    }
    InvalidateDataCacheRange((const void*)((int)commandBuffer), 2);
    if (*(unsigned short*)commandBuffer & 0x8000) {
        return commandBuffer;
    }
    func_020c7f44(&data_021142e8, commandBuffer, 1);
    return NULL;
}

#include <globaldefs.h>

// USA: GetCurrentAllocator_ov025_021e8a54
extern "C" ARM void* GetCurrentAllocator_ov025_021e8a54(char* bactResources) {
    unsigned char level = *(unsigned char*)(bactResources + 0x30);
    return *(void**)(bactResources + 0x10 + level * 4);
}

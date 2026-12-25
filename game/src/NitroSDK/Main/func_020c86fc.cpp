#include <globaldefs.h>

extern "C" int GetFreeMemoryStart_020c8534(int regionIndex);
extern "C" int GetFreeMemoryEnd_020c8520(int regionIndex);
extern "C" void SetFreeMemoryStart_020c86e8(int regionIndex, int freeStart);

// USA: AllocateFromFreeMemoryStart_020c86fc
extern "C" ARM int AllocateFromFreeMemoryStart_020c86fc(int regionIndex, int size, int alignment) {
    int freeStart = GetFreeMemoryStart_020c8534(regionIndex);
    if (freeStart == 0) return 0;
    int allocationStart = (freeStart + alignment - 1) & ~(alignment - 1);
    int allocationEnd = allocationStart + size;
    int newFreeStart = (allocationEnd + alignment - 1) & ~(alignment - 1);
    int freeEnd = GetFreeMemoryEnd_020c8520(regionIndex);
    if ((unsigned int)newFreeStart > (unsigned int)freeEnd) return 0;
    SetFreeMemoryStart_020c86e8(regionIndex, newFreeStart);
    return allocationStart;
}

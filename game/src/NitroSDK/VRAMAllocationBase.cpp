#include "NitroSDK/VRAMAllocation.h"

// The four g_pfn slots live in the original data. Expose their defaults to the table linker.
unsigned int InvalidTextureVRAMAlloc(unsigned int, CBool, int)
{
    return 0;
}

int InvalidTextureVRAMFree(unsigned int)
{
    return -1;
}

unsigned int InvalidPaletteVRAMAlloc(unsigned int, CBool, int)
{
    return 0;
}

int InvalidPaletteVRAMFree(unsigned int)
{
    return -1;
}

#include <globaldefs.h>

#pragma opt_arithtransformation off

// USA: ReleaseOBJIndices_ov023_021f6c3c
extern "C" ARM void ReleaseOBJIndices_ov023_021f6c3c(void* objectList, unsigned int isSubScreen, unsigned int firstIndex,
                                unsigned int count) {
    if (firstIndex >= 0x80) {
        return;
    }
    unsigned short i = 0;
    while (i < count) {
        unsigned int* usedBits = (unsigned int*)((char*)objectList + 8 + (isSubScreen << 4));
        unsigned int word = usedBits[firstIndex >> 2];
        unsigned int clearMask = ~(1u << (firstIndex & 3));
        usedBits[firstIndex >> 2] = word & clearMask;
        firstIndex++;
        i++;
    }
}

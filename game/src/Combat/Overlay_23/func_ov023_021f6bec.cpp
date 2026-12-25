#include <globaldefs.h>

// USA: ReserveOBJIndices_ov023_021f6bec
extern "C" ARM void ReserveOBJIndices_ov023_021f6bec(void* objectList, int isSubScreen, unsigned int firstIndex, unsigned int count) {
    if (firstIndex >= 0x80) return;
    int* usedBits = (int*)((char*)objectList + 8 + (isSubScreen << 4));
    unsigned short i = 0;
    while (i < count) {
        int wordIndex = firstIndex / 4;
        usedBits[wordIndex] |= 1 << (firstIndex & 3);
        firstIndex++;
        i++;
    }
}

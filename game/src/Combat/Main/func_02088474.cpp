#include <globaldefs.h>

// USA: SetInactive_02088474
extern "C" ARM void SetInactive_02088474(void* stats, int cause, int actionId) {
    unsigned char* statsBytes = (unsigned char*)stats;

    statsBytes[0x21] = 0;

    unsigned int statusFlags = *(unsigned int*)(statsBytes + 0x18);
    statusFlags &= ~0x20;
    *(unsigned int*)(statsBytes + 0x18) = statusFlags;

    statusFlags = *(unsigned int*)(statsBytes + 0x14);
    unsigned int causeBits = (unsigned int)cause << 28;
    statusFlags &= ~0x80000;
    *(unsigned int*)(statsBytes + 0x14) = statusFlags;

    unsigned int statusFields = *(unsigned short*)(statsBytes + 0x22);
    statusFields &= ~0x3c;
    *(unsigned short*)(statsBytes + 0x22) = (unsigned short)statusFields;

    statusFlags = *(unsigned int*)(statsBytes + 0x14);
    statusFlags &= ~0x800000;
    *(unsigned int*)(statsBytes + 0x14) = statusFlags;

    statsBytes[0x24] = 0;

    if (actionId == 0x1fc || actionId == 0x20f) {
        unsigned int statusFlagsWithoutTension = *(unsigned int*)(statsBytes + 0x14);
        statusFlagsWithoutTension &= ~0x1000000;
        *(unsigned int*)(statsBytes + 0x14) = statusFlagsWithoutTension;
        actionId = 0;
        statsBytes[0x24] = (unsigned char)actionId;
    }

    statusFlags = *(unsigned int*)(statsBytes + 0x14);
    statusFlags |= 0x80000;
    *(unsigned int*)(statsBytes + 0x14) = statusFlags;

    statusFields = *(unsigned short*)(statsBytes + 0x22);
    statusFields &= ~0x3c;
    statusFields |= causeBits >> 26;
    *(unsigned short*)(statsBytes + 0x22) = (unsigned short)statusFields;
}

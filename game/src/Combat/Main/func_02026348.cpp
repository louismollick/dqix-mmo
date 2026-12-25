#include <globaldefs.h>

#if defined(jpn)
#define data_020fdcce data_020fda36
#define LIST_VALUES 0x6ac
#define LIST_COUNT 0x6b0
#else
#define LIST_VALUES 0x758
#define LIST_COUNT 0x75c
#endif
extern unsigned char data_020fdcce;

// USA: SetSubScreenPartyOrder_02026348
extern "C" ARM void SetSubScreenPartyOrder_02026348(char* subScreenDisplay, unsigned char* partyOrder, int partyCount) {
    int i;
    if ((unsigned int)partyCount > 4) {
        subScreenDisplay[LIST_COUNT] = 0;
        return;
    }
    for (i = 0; i < partyCount; i++) {
        char* slot = subScreenDisplay + i;
        unsigned char objectIndex = partyOrder[i];
        slot[LIST_VALUES] = objectIndex;
        (&data_020fdcce)[objectIndex << 5] = 1;
    }
    subScreenDisplay[LIST_COUNT] = partyCount;
}


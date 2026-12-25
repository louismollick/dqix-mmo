#include <globaldefs.h>

extern "C" void* GetMenuLayoutWindowEntryByIndex_0207f100(unsigned char* windowEntries, short index);

// USA: FindMenuLayoutWindowEntryByTextId_020810b4
extern "C" ARM void* FindMenuLayoutWindowEntryByTextId_020810b4(unsigned char* menuLayout, short textId) {
    short windowCount = *(short*)(menuLayout + 0x10);
    short i;
    for (i = 0; i < windowCount; i++) {
        unsigned char* windowEntry = (unsigned char*)GetMenuLayoutWindowEntryByIndex_0207f100(menuLayout + 0xc, i);
        if (windowEntry == NULL) {
            continue;
        }
        {
            unsigned char j = 0;
            while (j < windowEntry[0x13]) {
                short* textIds = *(short**)(windowEntry + 0);
                if (textId == textIds[j]) {
                    return windowEntry;
                }
                j = j + 1;
            }
        }
    }
    return NULL;
}

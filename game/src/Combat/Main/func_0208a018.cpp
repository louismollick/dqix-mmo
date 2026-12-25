#include <globaldefs.h>

// USA: GetPresetEntryByIndex_0208a018
extern "C" ARM void* GetPresetEntryByIndex_0208a018(unsigned char* table, int index) {
    unsigned char* entries = *(unsigned char**)table;
    if (entries == 0) {
        return NULL;
    }
    if (*(short*)(table + 4) <= index) {
        return NULL;
    }
    return entries + index * 0x40;
}

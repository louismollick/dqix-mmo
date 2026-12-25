#include "Util/ElementIndexTable.h"
#include <globaldefs.h>

// USA: GetBMDJEntryRecord_0201f2a4
extern "C" ARM struct Struct_02019568* GetBMDJEntryRecord_0201f2a4(struct Struct_020177d4* entryTable, int entryIndex) {
    if (entryIndex < 0 || entryTable->entryCount_10_ <= entryIndex) {
        return 0;
    }
    return &entryTable->pRecords_c_[entryIndex];
}

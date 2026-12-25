#include <globaldefs.h>
#include "Resource/MonsterDefinition.h"
#include "std_library_functions.h"

// USA: InitMonsterTableFromFile_0206f170
extern "C" ARM int InitMonsterTableFromFile_0206f170(Struct_0206ef48* monsterTable, Struct_0206efd8* fileData,
                                      unsigned char* isAlreadyResolved, Type_0206f110 callback) {
    int entriesSize;
    *isAlreadyResolved = 0;
    if (fileData == NULL) return 0;

    memcpy(&monsterTable->table_0_.header_0_, &fileData->header_0_, sizeof(Struct_0206f01c));
    monsterTable->table_0_.pEntries_4_ = reinterpret_cast<Struct_0206ef40*>(fileData + 1);
    entriesSize = GetMonsterTableEntriesSize_0206f0f8(&monsterTable->table_0_.header_0_);
    monsterTable->pStrings_8_ = reinterpret_cast<char*>(fileData) + (entriesSize + sizeof(Struct_0206f01c));
    if (monsterTable->table_0_.header_0_.isResolved_3_7_) {
        *isAlreadyResolved = 1;
        return 1;
    }
    ForEachMonsterData_0206f110(monsterTable, callback);
    monsterTable->table_0_.header_0_.isResolved_3_7_ = 1;
    fileData->header_0_.isResolved_3_7_ = 1;
    return 1;
}

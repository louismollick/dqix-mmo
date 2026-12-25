#include <globaldefs.h>
#include "Resource/MonsterDefinition.h"

// USA: ForEachMonsterData_0206f110
extern "C" ARM int ForEachMonsterData_0206f110(Struct_0206ef48* monsterTable, Type_0206f110 callback) {
    int count;
    Struct_0206ef40* monsterData = monsterTable->table_0_.pEntries_4_;
    int i;
    if (monsterData == NULL || (count = monsterTable->table_0_.header_0_.entryCount_0_0_) == 0 || callback == NULL) {
        return 0;
    }
    for (i = 0; i < count; i++, monsterData++) {
        callback(monsterTable, monsterData);
    }
    return 1;
}

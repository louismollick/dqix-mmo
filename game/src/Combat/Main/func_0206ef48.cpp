#include <globaldefs.h>
#include "Resource/MonsterDefinition.h"

// USA: ResolveMonsterDataStrings_0206ef48
extern "C" ARM int ResolveMonsterDataStrings_0206ef48(Struct_0206ef48* monsterTable, Struct_0206ef40* monsterData) {
    monsterData->unknown1_0_ = func_0206ef94(monsterTable, monsterData->unknown1_0_, 0);
#if !defined(jpn)
    monsterData->unknown_14_ = func_0206ef94(monsterTable, monsterData->unknown_14_, 0);
#endif
    monsterData->unknown_4_ = func_0206ef94(monsterTable, monsterData->unknown_4_, 0);
    return 1;
}

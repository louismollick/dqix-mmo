#include <globaldefs.h>
#include "Resource/MonsterDefinition.h"

// USA: GetMonsterTableEntriesSize_0206f0f8
extern "C" ARM int GetMonsterTableEntriesSize_0206f0f8(Struct_0206f01c* header) {
    return header->entryCount_0_0_ * sizeof(Struct_0206ef40);
}

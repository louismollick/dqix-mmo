#include <globaldefs.h>

// USA: ClearZoneMonsterIds_0209bffc
extern "C" ARM void ClearZoneMonsterIds_0209bffc(void* monsterIds) {
    unsigned char* monsterIdsBytes = (unsigned char*)monsterIds;
    *(unsigned short*)(monsterIdsBytes + 0x18) = 0;
}

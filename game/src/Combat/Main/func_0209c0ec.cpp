#include <globaldefs.h>

// USA: GetZoneMonsterIdCount_0209c0ec
extern "C" ARM unsigned short GetZoneMonsterIdCount_0209c0ec(char* monsterIds) {
    return *(unsigned short*)(monsterIds + 0x18);
}

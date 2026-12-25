#include <globaldefs.h>

// USA: GetZoneMonsterId_0209c0a8
extern "C" ARM int GetZoneMonsterId_0209c0a8(void* monsterIds, int index) {
    if (*(unsigned short*)((char*)monsterIds + 0x18) <= index) {
        return -1;
    }
    return ((unsigned short*)monsterIds)[index];
}

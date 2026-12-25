#include <globaldefs.h>

// USA: GetWeaponBugDamageMultiplier_02085a10
extern "C" ARM float GetWeaponBugDamageMultiplier_02085a10(char* memberData) {
    if (*(short*)(memberData + 0x2ac) <= 0) return 1.0f;
    return (float)((*(int*)(memberData + 0x300) << 2) >> 26) / 10.0f;
}

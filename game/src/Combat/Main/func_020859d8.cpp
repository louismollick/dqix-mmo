#include <globaldefs.h>

// USA: GetWeaponPlantDamageMultiplier_020859d8
extern "C" ARM float GetWeaponPlantDamageMultiplier_020859d8(char* memberData) {
    if (*(short*)(memberData + 0x2ac) <= 0) return 1.0f;
    return (float)((*(int*)(memberData + 0x300) << 8) >> 26) / 10.0f;
}

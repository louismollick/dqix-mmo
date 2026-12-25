#include <globaldefs.h>

// USA: IsAttackLoweringWeaponEquipped_020857c0
extern "C" ARM int IsAttackLoweringWeaponEquipped_020857c0(unsigned char* memberData) {
    if (*(short*)(memberData + 0x2ac) <= 0) return 0;
    return (((unsigned int)*(int*)(memberData + 0x2f8) << 29) >> 31) != 0;
}

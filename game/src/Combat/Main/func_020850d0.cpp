#include <globaldefs.h>

// USA: IsDoubleAttackWeaponEquipped_020850d0
extern "C" ARM int IsDoubleAttackWeaponEquipped_020850d0(unsigned char* memberData) {
    if (*(short*)(memberData + 0x2ac) <= 0) return 0;
    return (((unsigned int)*(int*)(memberData + 0x2f4) << 29) >> 31) != 0;
}

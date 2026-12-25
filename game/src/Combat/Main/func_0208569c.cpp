#include <globaldefs.h>

// USA: IsInstantDeathWeaponEquipped_0208569c
extern "C" ARM int IsInstantDeathWeaponEquipped_0208569c(unsigned char* memberData) {
    if (*(short*)(memberData + 0x2ac) <= 0) return 0;
    return (((unsigned int)*(int*)(memberData + 0x2f4) << 3) >> 31) != 0;
}

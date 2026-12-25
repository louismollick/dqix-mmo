#include <globaldefs.h>

// USA: IsConfusionWeaponEquipped_020856c8
extern "C" ARM int IsConfusionWeaponEquipped_020856c8(unsigned char* memberData) {
    if (*(short*)(memberData + 0x2ac) <= 0) return 0;
    return (((unsigned int)*(int*)(memberData + 0x2f4) << 2) >> 31) != 0;
}

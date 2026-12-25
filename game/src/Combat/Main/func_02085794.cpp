#include <globaldefs.h>

// USA: IsParalysisWeaponEquipped_02085794
extern "C" ARM int IsParalysisWeaponEquipped_02085794(unsigned char* memberData) {
    if (*(short*)(memberData + 0x2ac) <= 0) return 0;
    return (((unsigned int)*(int*)(memberData + 0x2f8) << 30) >> 31) != 0;
}

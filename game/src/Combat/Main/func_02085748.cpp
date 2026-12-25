#include <globaldefs.h>

// USA: GetEquippedWeaponAttributeCode_02085748
extern "C" ARM int GetEquippedWeaponAttributeCode_02085748(unsigned char* memberData) {
    if (*(short*)(memberData + 0x2ac) <= 0) return 0;
    return (((unsigned int)*(int*)(memberData + 0x2f4)) << 6) >> 29;
}

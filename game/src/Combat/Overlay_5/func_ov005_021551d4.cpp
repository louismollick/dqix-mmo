#define R(j,u) (u)
#include <globaldefs.h>

extern "C" void func_ov005_02155544(void* arg0);

// USA: ReloadEquipMenuEquippedItems_ov005_021551d4
extern "C" ARM void ReloadEquipMenuEquippedItems_ov005_021551d4(void* equipMenuUI) {
    char* equipMenuUIBytes = (char*)equipMenuUI;
    func_ov005_02155544(equipMenuUIBytes);
    *(unsigned int*)(equipMenuUIBytes + R(0x3d44,0x3dcc)) |= 0x20;
    *(unsigned char*)(equipMenuUIBytes + R(0x3d21,0x3da9)) = 0;
}

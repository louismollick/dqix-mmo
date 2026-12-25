#if defined(jpn)
#define R(j,u) (j)
#define func_ov006_02155480 func_ov006_02156b68
#define data_ov011_021889a0 data_ov011_02189700
#define data_ov013_02187dd8 data_ov013_02188cf0
#define func_ov006_02154fe4 func_ov006_02156730
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

extern "C" void func_ov005_02155544(void* arg0);

// USA: ReloadEquipMenuEquippedItems_ov005_021551d4
extern "C" ARM void ReloadEquipMenuEquippedItems_ov005_021551d4(void* equipMenuUI) {
    char* equipMenuUIBytes = (char*)equipMenuUI;
    func_ov005_02155544(equipMenuUIBytes);
    *(unsigned int*)(equipMenuUIBytes + R(0x3d44,0x3dcc)) |= 0x20;
    *(unsigned char*)(equipMenuUIBytes + R(0x3d21,0x3da9)) = 0;
}

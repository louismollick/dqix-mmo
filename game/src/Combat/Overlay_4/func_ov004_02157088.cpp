#include <globaldefs.h>

extern "C" void* func_ov004_02157054(void* arg0, int arg1);
extern "C" void* func_ov023_021fbdec(void* arg0);

// USA: FindMenuItemInfoPanel_ov004_02157088
extern "C" ARM void* FindMenuItemInfoPanel_ov004_02157088(void* menu, int id) {
    void* object = func_ov004_02157054(menu, id);
    if (!object) return NULL;
    return func_ov023_021fbdec(object);
}

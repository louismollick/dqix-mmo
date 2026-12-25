#include <globaldefs.h>

extern "C" void func_ov004_02154618(void* arg0);
extern "C" void* FindMenuWindowById_ov004_02153944(void* menu, int id);
extern "C" void RedrawMenuWindow_ov023_021f809c(void* window, void* menu);

// USA: func_ov004_02154718
extern "C" ARM void* func_ov004_02154718(void* arg0) {
    void* var0;
    func_ov004_02154618(arg0);
    var0 = FindMenuWindowById_ov004_02153944(arg0, 0x37);
    if (var0) {
        RedrawMenuWindow_ov023_021f809c(var0, arg0);
    }
    return 0;
}

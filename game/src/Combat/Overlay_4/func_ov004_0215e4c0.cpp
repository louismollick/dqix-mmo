#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

extern "C" void* FindMenuObject_ov004_0215e47c(void* menu, int id);
extern "C" short func_ov023_021f6f10(void* arg0);

// USA: FindMenuWindow_ov004_0215e4c0
extern "C" ARM void* FindMenuWindow_ov004_0215e4c0(void* menu, int id) {
    void* object = FindMenuObject_ov004_0215e47c(menu, id);
    if (object == NULL) return NULL;
    if (func_ov023_021f6f10(object) != 6) return NULL;
    return object;
}

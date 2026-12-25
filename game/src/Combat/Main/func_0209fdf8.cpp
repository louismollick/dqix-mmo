#include <globaldefs.h>

extern "C" int GetMessageWindow_020421a0();
extern "C" int GetMessageChoice_020457e0(int);

// USA: func_0209fdf8
extern "C" ARM int func_0209fdf8(void) {
    return GetMessageChoice_020457e0(GetMessageWindow_020421a0());
}

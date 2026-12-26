#include <globaldefs.h>


extern "C" int func_0202cd50(int (*arg0)(void*), int arg1);
extern "C" int func_0202ae4c(void*);

// USA: func_0202b800
extern "C" ARM int func_0202b800(int* arg0) {
    *arg0 = 3;
    return func_0202cd50(func_0202ae4c, 0);
}

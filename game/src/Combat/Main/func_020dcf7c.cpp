#include <globaldefs.h>
#include "Resource/StringList.h"

extern char gItemNameFileName_020f296c;
extern char gItemNamePath_020f297e;
extern "C" void func_020e54bc(int, void*, int, int, unsigned char, int);

// JPN: func_020de968
// USA: func_020dcf7c
extern "C" ARM void func_020dcf7c(int arg0, void* arg1) {
    if (arg0 <= 0) return;
    if (arg1 == NULL) return;
    func_020e54bc((int)arg1, &gItemNameFileName_020f296c, arg0, 0, 1, (int)&gItemNamePath_020f297e);
}

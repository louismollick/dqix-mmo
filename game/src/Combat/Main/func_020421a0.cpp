#include <globaldefs.h>

extern int data_02107800;

enum { Enum_020421a0_28 = 0x1c };

// USA: GetMessageWindow_020421a0
extern "C" ARM int GetMessageWindow_020421a0() {
    return *(int*)((char*)&data_02107800 + Enum_020421a0_28);
}

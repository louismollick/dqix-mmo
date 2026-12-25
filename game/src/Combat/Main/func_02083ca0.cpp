#include <globaldefs.h>

// USA: SetVocation_02083ca0
extern "C" ARM void SetVocation_02083ca0(unsigned char* memberData, int vocation) {
    *(unsigned short*)(memberData + 0x954) |= 1 << vocation;
    *(int*)(memberData + 0x950) = vocation;
}

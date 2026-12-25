#include <globaldefs.h>

// USA: GetLevel_0202053c
extern "C" ARM unsigned short GetLevel_0202053c(void* gameObject) {
    char* memberData = *(char**)((char*)gameObject + 0x150);
    int vocation = *(int*)(memberData + 0x950);
    return *(unsigned short*)(memberData + vocation * 2 + 0x16c);
}

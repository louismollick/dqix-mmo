#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

// USA: GetSelectedVocation_ov003_02156034
extern "C" ARM void* GetSelectedVocation_ov003_02156034(void* abbey) {
    short cursorTextId = *(short*)((char*)abbey + R(0x1e0,0x1e4));
    void** vocations = *(void***)((char*)abbey + 0x20);
    short vocationIndex = (short)(cursorTextId - 0x13);
    return vocations[vocationIndex];
}

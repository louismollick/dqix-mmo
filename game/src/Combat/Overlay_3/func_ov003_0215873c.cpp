#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

// USA: ResetAbbeyEffect_ov003_0215873c
extern "C" ARM void ResetAbbeyEffect_ov003_0215873c(void* abbey) {
    *(int*)((char*)abbey + R(0x208,0x20c)) = -1;
    *(int*)((char*)abbey + R(0x328,0x32c)) = 0;
    *((unsigned char*)abbey + R(0x204,0x208)) = 0;
}

#include <globaldefs.h>

#if defined(jpn)
#define OBJ_OFS 0x18
#else
#define OBJ_OFS 0
#endif

// USA: SetInnPricePerGuest_ov003_0215ca90
extern "C" ARM void SetInnPricePerGuest_ov003_0215ca90(void* inn, int pricePerGuest) {
    *(int*)((char*)inn + 0x3c8 + OBJ_OFS) = pricePerGuest;
    *(int*)((char*)inn + 0x3cc + OBJ_OFS) = pricePerGuest * (*((unsigned char*)inn + 0x3c3 + OBJ_OFS));
}

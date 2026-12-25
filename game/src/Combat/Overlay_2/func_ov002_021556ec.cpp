#include <globaldefs.h>

#if defined(jpn)
#define RG(usa, jpn) (jpn)
#else
#define RG(usa, jpn) (usa)
#endif

// USA: SetFieldMenuItemHandoverFlags_ov002_021556ec
extern "C" ARM void SetFieldMenuItemHandoverFlags_ov002_021556ec(void* fieldMenu, int isItemHandover, int isChosenItemRemoved) {
    unsigned char* fieldMenuUpper = (unsigned char*)fieldMenu + 0x2000;
    fieldMenuUpper[RG(0x485, 0x2b5)] = (unsigned char)isItemHandover;
    fieldMenuUpper[RG(0x486, 0x2b6)] = (unsigned char)isChosenItemRemoved;
}

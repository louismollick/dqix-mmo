#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void ResetOutsideTouchAction_ov023_021f6788(void*);

struct Struct_ov011_0218438c {
    int pHead_0_;
    int loadTaskId_4_;
    char unknown_8_[0x20];
    int pUsedObjVRAMRanges_28_;
    short usedMainObjPaletteBits_2c_;
    short usedSubObjPaletteBits_2e_;
    char outsideTouchActions_30_[3][0x16];
};

// USA: InitMenuObjectList_ov023_021f672c
extern "C" ARM void InitMenuObjectList_ov023_021f672c(struct Struct_ov011_0218438c* objectList) {
    objectList->pHead_0_ = 0;
    objectList->loadTaskId_4_ = -1;
    memset((char*)objectList + 8, 0, 0x20);
    objectList->pUsedObjVRAMRanges_28_ = 0;
    objectList->usedMainObjPaletteBits_2c_ = 0;
    objectList->usedSubObjPaletteBits_2e_ = 1;
    for (int i = 0; i < 3; i++) {
        ResetOutsideTouchAction_ov023_021f6788(objectList->outsideTouchActions_30_[i]);
    }
}

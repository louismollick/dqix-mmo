#include <globaldefs.h>
struct Struct_020838c4 { unsigned char unknown_0_[0x454]; short heldItems_454_[8]; };
// USA: RemoveHeldItem_020838c4
extern "C" ARM int RemoveHeldItem_020838c4(struct Struct_020838c4* memberData, int itemId) {
    int isRemoved;
    int i;
    int j;
    if (itemId < 0) {
        return 0;
    }
    isRemoved = 0;
    for (i = 0; i < 8; i++) {
        if (itemId == memberData->heldItems_454_[i]) {
            memberData->heldItems_454_[i] = -1;
            isRemoved = 1;
            break;
        }
    }
    if (isRemoved) {
        for (j = 0; j < 7; j++) {
            if (memberData->heldItems_454_[j] < 0) {
                memberData->heldItems_454_[j] = memberData->heldItems_454_[j + 1];
                memberData->heldItems_454_[j + 1] = -1;
            }
        }
    }
    return isRemoved;
}

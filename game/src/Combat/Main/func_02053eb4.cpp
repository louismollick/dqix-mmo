#include <globaldefs.h>

// USA: GetBoneIndexForSlot_02053eb4
extern "C" ARM unsigned char GetBoneIndexForSlot_02053eb4(void* object, int slot) {
    return *((unsigned char*)object + slot + 0x1a0);
}

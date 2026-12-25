#include <globaldefs.h>
#include "NitroSDK/Interrupts.h"

extern "C" int IsMultibootChildId_ov027_021d9de8(unsigned int childId);
extern "C" void VectorizedInvertedMemcpy(const void* arg0, void* arg1, unsigned int arg2);

extern char* gMultibootParent_ov027_021e33ec;

// USA: func_ov027_021d8a68
extern "C" ARM void* func_ov027_021d8a68(int arg0) {
    int var0 = DisableIRQInterrupts();
    if (gMultibootParent_ov027_021e33ec == 0) goto fail;
    if (!IsMultibootChildId_ov027_021d9de8(arg0)) goto fail;
    VectorizedInvertedMemcpy(gMultibootParent_ov027_021e33ec + 0x1340 + (arg0 - 1) * 0x16, gMultibootParent_ov027_021e33ec + 0x1772, 0x16);
    SetIRQInterruptState(var0);
    return gMultibootParent_ov027_021e33ec + 0x1772;
fail:
    SetIRQInterruptState(var0);
    return 0;
}

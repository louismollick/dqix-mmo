#include <globaldefs.h>
#include "NitroSDK/DMA.h"
#include "NitroSDK/Interrupts.h"

extern "C" void func_020ca24c(void);

struct Struct_02111684_2 {
    char unknown_0_[4];
    int dmaChannel_4_;
    unsigned int sourceAddr_8_;
    unsigned int remainingLength_c_;
};
extern struct Struct_02111684_2 gGeometryFifoDMATransfer_02111684;

// USA: func_020ca1a0
extern "C" ARM void func_020ca1a0(void) {
    unsigned int var0;
    unsigned int var1;
    if (gGeometryFifoDMATransfer_02111684.remainingLength_c_ == 0) return;
    var1 = gGeometryFifoDMATransfer_02111684.remainingLength_c_;
    if (var1 >= 0x1d8) var1 = 0x1d8;
    var0 = gGeometryFifoDMATransfer_02111684.sourceAddr_8_;
    unsigned int var2 = *(unsigned int*)&gGeometryFifoDMATransfer_02111684.remainingLength_c_ - var1;
    gGeometryFifoDMATransfer_02111684.remainingLength_c_ = var2;
    gGeometryFifoDMATransfer_02111684.sourceAddr_8_ = var0 + var1;
    if (var2 == 0) {
        SetDMACompletionCallback(gGeometryFifoDMATransfer_02111684.dmaChannel_4_, (DMACompletionCallback)func_020ca24c, 0);
        ConfigureDMATransferAtomic(gGeometryFifoDMATransfer_02111684.dmaChannel_4_, var0, 0x04000400, 0xc4400000 | (var1 >> 2));
        AcknowledgeSpecificInterrupts(0x200000);
    } else {
        ConfigureDMATransferAtomic(gGeometryFifoDMATransfer_02111684.dmaChannel_4_, var0, 0x04000400, 0x84400000 | (var1 >> 2));
        AcknowledgeSpecificInterrupts(0x200000);
    }
}

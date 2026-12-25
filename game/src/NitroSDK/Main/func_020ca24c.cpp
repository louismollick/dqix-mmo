#include <globaldefs.h>

unsigned int DisableSpecificInterrupts(unsigned int mask);
void SetInterruptHandler(unsigned int mask, const void* proc);

struct Struct_02111684_3 {
    int unknown_0_;                  // 0x0
    char unknown_4_[0xc];             // 0x4
    void (*unknown_10_)(void*);   // 0x10
    void* pCallbackUserdata_14_;                 // 0x14
    unsigned int unknown_18_;      // 0x18
    unsigned int savedInterruptHandler_1c_;      // 0x1c
};
extern struct Struct_02111684_3 gGeometryFifoDMATransfer_02111684;

// USA: func_020ca24c
extern "C" ARM void func_020ca24c(void) {
    void (*var0)(void*);
    void* var1;

    DisableSpecificInterrupts(0x200000);
    *(volatile unsigned int*)0x4000600 =
        (gGeometryFifoDMATransfer_02111684.unknown_18_ << 30) | (*(volatile unsigned int*)0x4000600 & ~0xc0000000);
    SetInterruptHandler(0x200000, (const void*)gGeometryFifoDMATransfer_02111684.savedInterruptHandler_1c_);

    gGeometryFifoDMATransfer_02111684.unknown_0_ = 0;
    var0 = gGeometryFifoDMATransfer_02111684.unknown_10_;
    var1 = gGeometryFifoDMATransfer_02111684.pCallbackUserdata_14_;
    if (var0 != NULL) {
        var0(var1);
    }
}

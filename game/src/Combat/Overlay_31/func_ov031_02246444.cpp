#include <globaldefs.h>

#if defined(jpn)
extern "C" void VectorizedInvertedMemcpy(void* arg0, void* arg1, int arg2);
extern "C" void EnqueueValue_020c7e0c(void* queue, int value, int flags);
extern int gFoundAccessPointDescription_ov031_02292040;
extern int gWirelessConnectEvents_ov031_02291f60;

// JPN: func_ov031_02246444
extern "C" ARM void func_ov031_02246444(void* arg0) {
    VectorizedInvertedMemcpy(arg0, &gFoundAccessPointDescription_ov031_02292040, 0xc0);
    EnqueueValue_020c7e0c(&gWirelessConnectEvents_ov031_02291f60, 4, 0);
}
#endif

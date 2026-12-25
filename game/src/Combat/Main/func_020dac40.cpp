#include <globaldefs.h>

struct Struct_020dac40_2;
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;

extern "C" void func_020dac68(Struct_020dac40_2*);
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2*, QueueNode_0201bdac*);

struct Struct_020dac40 {
    unsigned char unknown1_0_[0x36fc];
    Queue_0201bdac_2* unknown_36fc_;
    unsigned char unknown_3700_[0xbc4 - 0x6fc - 4];
    void* unknown_3bc4_;
};

// USA: func_020dac40
extern "C" ARM void func_020dac40(Struct_020dac40* arg0) {
    func_020dac68((Struct_020dac40_2*)arg0->unknown_3bc4_);
    AppendToQueue_020469b4(arg0->unknown_36fc_, (QueueNode_0201bdac*)arg0->unknown_3bc4_);
}

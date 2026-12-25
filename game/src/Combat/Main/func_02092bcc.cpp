#include <globaldefs.h>

extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4(void);
extern "C" void func_020936b0(void* arg0);
extern "C" void func_02092e0c(void* arg0);
extern "C" void func_02092f00(void* arg0);

struct Struct_020e6d5c {
    void* handlerAddress_0_;
    int thisAdjustment_4_;
};

struct Struct_020e8d84 {
    unsigned int unknown_0_[10];
};

union Struct_02092bcc {
    struct Struct_020e8d84 stepMethodTable_0_;
    struct Struct_020e6d5c stepMethods_0_[5];
};

extern struct Struct_020e8d84 gCallToArmsStepMethods_020e8d84;
extern struct Struct_020e6d5c gNullMemberFunctionPointer_020e6d5c;

// USA: UpdateCallToArms_02092bcc
extern "C" ARM int UpdateCallToArms_02092bcc(unsigned char* callToArms, int ticks) {
    union Struct_02092bcc stepMethods;
    unsigned char step;
    struct Struct_020e6d5c* stepMethod;
    short messageDelay;

    if (callToArms[0x3a] == 0) {
        if (IsLocalWirelessHostDisconnected_ov017_021959b4() != 0) {
            callToArms[0x3a] = 1;
            func_020936b0(callToArms);
        }
    }

    messageDelay = *(short*)(callToArms + 0x32);
    if (messageDelay > 0) {
        *(short*)(callToArms + 0x32) = messageDelay - ticks;
        if (*(short*)(callToArms + 0x32) < 0) {
            *(short*)(callToArms + 0x32) = 0;
        }
    }

    func_02092e0c(callToArms);
    func_02092f00(callToArms);

    if (callToArms[0x37] & 0x4) {
        return 0;
    }

    stepMethods.stepMethodTable_0_ = gCallToArmsStepMethods_020e8d84;
    {
        int nullThisAdjustment = gNullMemberFunctionPointer_020e6d5c.thisAdjustment_4_;
        void* nullHandlerAddress = gNullMemberFunctionPointer_020e6d5c.handlerAddress_0_;
        ((struct Struct_020e6d5c*)&stepMethods)[4].thisAdjustment_4_ = nullThisAdjustment;
        ((struct Struct_020e6d5c*)&stepMethods)[4].handlerAddress_0_ = nullHandlerAddress;
    }

    step = callToArms[0x34];
    if (stepMethods.stepMethods_0_[step].handlerAddress_0_ == 0) {
        return 1;
    }
    {
        stepMethod = &stepMethods.stepMethods_0_[step];
        void* adjustedThis = callToArms + (stepMethod->thisAdjustment_4_ >> 1);
        void* handlerFunction;
        if (stepMethod->thisAdjustment_4_ & 1) {
            void** vtable = (void**)*(void**)adjustedThis;
            handlerFunction = *(void**)((char*)vtable + (int)stepMethod->handlerAddress_0_);
        } else {
            handlerFunction = stepMethod->handlerAddress_0_;
        }
        ((void (*)(void*))handlerFunction)(adjustedThis);
    }
    return 0;
}

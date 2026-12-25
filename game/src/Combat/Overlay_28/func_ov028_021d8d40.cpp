#include <globaldefs.h>

class Struct_ov001_02155d54 { public: virtual void inline_ov001_02155d54(); };
typedef void (Struct_ov001_02155d54::*Type_020e6d5c_2)(unsigned short);

struct Struct_020e6d5c_11 { unsigned int handlerAddress_0_; unsigned int thisAdjustment_4_; };
struct Struct_ov028_021d9a34 { struct Struct_020e6d5c_11 stateMethods_0_[4]; };
extern struct Struct_ov028_021d9a34 gInitialStaffRollStateMethods_ov028_021d9a34;
extern struct Struct_020e6d5c_11 gNullMemberFunctionPointer_020e6d5c;

union Struct_ov028_021d8d40 { struct Struct_020e6d5c_11* pHandlerEntry_0_; Type_020e6d5c_2* pHandler_0_; };

// USA: UpdateStaffRoll_ov028_021d8d40
extern "C" ARM int UpdateStaffRoll_ov028_021d8d40(Struct_ov001_02155d54* staffRollPlayer, unsigned short elapsedFrames) {
    struct Struct_ov028_021d9a34 stateMethods = gInitialStaffRollStateMethods_ov028_021d9a34;
    stateMethods.stateMethods_0_[3].thisAdjustment_4_ = gNullMemberFunctionPointer_020e6d5c.thisAdjustment_4_;
    stateMethods.stateMethods_0_[3].handlerAddress_0_ = gNullMemberFunctionPointer_020e6d5c.handlerAddress_0_;
    unsigned char state = *(unsigned char*)((char*)staffRollPlayer + 0x80);
    if (stateMethods.stateMethods_0_[state].handlerAddress_0_ == 0) {
        return 1;
    }
    union Struct_ov028_021d8d40 stateMethod;
    stateMethod.pHandlerEntry_0_ = &stateMethods.stateMethods_0_[state];
    (staffRollPlayer->*(*stateMethod.pHandler_0_))(elapsedFrames);
    return 0;
}

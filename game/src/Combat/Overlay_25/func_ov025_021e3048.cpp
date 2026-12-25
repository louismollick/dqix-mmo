#include <globaldefs.h>

struct Struct_ov025_021e3048_2 {
    short* pAction_0_;
    char unknown_4_[0x3c - 4];
};
struct Struct_ov025_021e3048 {
    char unknown_0_[0x540];
    Struct_ov025_021e3048_2 resultDisplaySettings_540_;
};
struct Struct_ov025_021ef988_6 {
#if defined(jpn)
    char unknown_0_[4];
#else
    char unknown1_0_[0xc];
#endif
    Struct_ov025_021e3048* pBACTState_c_;
};
extern Struct_ov025_021ef988_6 data_ov025_021ef988;
extern "C" void QueueResultDisplays_ov025_021e2f54(Struct_ov025_021e3048_2*, short*, char*);
extern "C" void ResetResultDisplaySettings_ov025_021e3084(Struct_ov025_021e3048_2*);

// USA: RunBACTQueueDefaultResultDisplaysCommand_ov025_021e3048
extern "C" ARM int RunBACTQueueDefaultResultDisplaysCommand_ov025_021e3048(void*, short* action, void*, char* battle) {
    Struct_ov025_021e3048* state = data_ov025_021ef988.pBACTState_c_;
    ResetResultDisplaySettings_ov025_021e3084(&state->resultDisplaySettings_540_);
    state->resultDisplaySettings_540_.pAction_0_ = action;
    QueueResultDisplays_ov025_021e2f54(&state->resultDisplaySettings_540_, action, battle);
    return 1;
}

#include <globaldefs.h>

struct Struct_021117ec_2 {
    unsigned char unknown_0_[0x1c];
    int isBusy_1c_;
};
extern struct Struct_021117ec_2 gPowerControl_021117ec;
extern int data_02111808;
int GetProcessorMode(void);
void HandleCommandReceivedFromArm7(void);

// USA: func_020ce148
extern "C" ARM void func_020ce148(void) {
    struct Struct_021117ec_2* var0 = &gPowerControl_021117ec;
    int* var1 = &data_02111808;
    if (var0->isBusy_1c_ == 0) {
        return;
    }
    do {
        if (GetProcessorMode() == 0x12) {
            HandleCommandReceivedFromArm7();
        }
    } while (*var1 != 0);
}

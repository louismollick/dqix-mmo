#include <globaldefs.h>

extern "C" void ExitProgram_0200159c(int);

struct Struct_ov017_021d4980 { int type_0_, value_4_, unknown_8_, unknown_c_; };

// USA: GetCheckedScriptInt_ov017_021d4980
extern "C" ARM void GetCheckedScriptInt_ov017_021d4980(Struct_ov017_021d4980 value) {
    int type = *(volatile int*)&value.type_0_;
    int number = *(volatile int*)&value.value_4_;
    (void)number;
    if (type != 0) {
        ExitProgram_0200159c(-1);
    }
}

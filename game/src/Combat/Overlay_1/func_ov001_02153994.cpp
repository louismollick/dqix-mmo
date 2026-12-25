#include <globaldefs.h>

extern "C" void ResumeScript_ov017_021d4ccc(void* scriptVM);
extern "C" void func_ov001_0215a9b4(void);
extern "C" void func_ov001_0215a954(void);

struct Struct_02153994 { char unknown_0_[0x3c]; int isFinished_3c_; };
extern struct Struct_02153994 data_ov001_02165828;

// USA: UpdateEventScript_ov001_02153994
extern "C" ARM int UpdateEventScript_ov001_02153994(void) {
    ResumeScript_ov017_021d4ccc(&data_ov001_02165828);
    if (data_ov001_02165828.isFinished_3c_ == 0) {
        func_ov001_0215a9b4();
    }
    if (data_ov001_02165828.isFinished_3c_ == 0) return 0;
    func_ov001_0215a954();
    return 1;
}

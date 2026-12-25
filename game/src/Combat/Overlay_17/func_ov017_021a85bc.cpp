#include <globaldefs.h>

struct Struct_ov017_021a3ef0 { unsigned char unknown_0_; unsigned char isFinished_1_; };

extern "C" void DestroyItemTransferReceiveTask_ov017_021a7dd8(Struct_ov017_021a3ef0*);

// USA: func_ov017_021a85bc
extern "C" ARM void func_ov017_021a85bc(Struct_ov017_021a3ef0* arg0) {
	DestroyItemTransferReceiveTask_ov017_021a7dd8(arg0);
	arg0->isFinished_1_ = 1;
}

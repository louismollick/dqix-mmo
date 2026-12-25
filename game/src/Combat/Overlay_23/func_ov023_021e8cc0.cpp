#include <globaldefs.h>

extern "C" int AppendText_02042058(char* buffer, const char* text);

struct Struct_ov023_021e802c { char unknown_0_[0x5d8]; char* pText_5d8_; char unknown_5dc_[0x5fc - 0x5dc]; char* unknown_5fc_; };


// USA: func_ov023_021e8cc0
extern "C" ARM void func_ov023_021e8cc0(struct Struct_ov023_021e802c* arg0) {
	if (arg0->unknown_5fc_ == 0) return;
	AppendText_02042058(arg0->pText_5d8_, arg0->unknown_5fc_);
}

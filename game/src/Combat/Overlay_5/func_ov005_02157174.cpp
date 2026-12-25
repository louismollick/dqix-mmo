#include <globaldefs.h>

struct Struct_ov005_02156ecc_2 { int unknown_0_; int unknown_4_; int unknown_8_; };
struct Struct_ov005_02156ecc { char unknown_0_[0x1c]; int positionX_1c_; int unknown_20_; int unknown_24_; };

// USA: func_ov005_02157174
extern "C" ARM void func_ov005_02157174(Struct_ov005_02156ecc* arg0, Struct_ov005_02156ecc_2* arg1) {
	arg0->positionX_1c_ = arg1->unknown_0_;
	arg0->unknown_20_ = arg1->unknown_4_;
	arg0->unknown_24_ = arg1->unknown_8_;
}

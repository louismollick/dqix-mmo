#include <globaldefs.h>

struct Struct_ov023_021ed7e0 {
	unsigned int unknown_0_0_ : 10;
	unsigned int isFullyRecorded_1_2_ : 1;
	unsigned int firstDropCount_1_3_ : 7;
	unsigned int secondDropCount_2_2_ : 7;
	unsigned int unknown_3_1_ : 7;
};

// USA: func_ov023_021ed7e0
extern "C" ARM void func_ov023_021ed7e0(struct Struct_ov023_021ed7e0* arg0) {
	arg0->unknown_0_0_ = 0;
	arg0->isFullyRecorded_1_2_ = 0;
	arg0->firstDropCount_1_3_ = 0;
	arg0->secondDropCount_2_2_ = 0;
}

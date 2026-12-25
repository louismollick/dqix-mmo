#include <globaldefs.h>

struct Struct_ov027_021dd940_3 {
	unsigned char unknown_0_[0x25];
	unsigned char unknown_25_;
	unsigned char consoleListRevision_26_;
	unsigned char chunkIndex_27_;
	unsigned char chunkCount_28_;
	unsigned char nextSequenceNumber_29_;
};

extern Struct_ov027_021dd940_3 gMultibootHostInfoSender_ov027_021dd940;

// USA: func_ov027_021dae1c
extern "C" ARM void func_ov027_021dae1c(void) {
	gMultibootHostInfoSender_ov027_021dd940.unknown_25_ = 0;
	gMultibootHostInfoSender_ov027_021dd940.consoleListRevision_26_ = 0;
	gMultibootHostInfoSender_ov027_021dd940.chunkIndex_27_ = 0;
	gMultibootHostInfoSender_ov027_021dd940.chunkCount_28_ = 0;
	gMultibootHostInfoSender_ov027_021dd940.nextSequenceNumber_29_ = 0;
}

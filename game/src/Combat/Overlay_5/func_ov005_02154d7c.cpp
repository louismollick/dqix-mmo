#include <globaldefs.h>

struct Struct_ov005_02154d7c {
	char unknown_0_[8];
	int leftOffset_8_;
	int rightOffset_c_;
	int topOffset_10_;
	int bottomOffset_14_;
	char unknown_18_[0x18];
	int width_30_;
	int height_34_;
};

// USA: SetSelectionFrameSize_ov005_02154d7c
extern "C" ARM void SetSelectionFrameSize_ov005_02154d7c(Struct_ov005_02154d7c* frame, int width, int height) {
	frame->width_30_ = frame->rightOffset_c_ + (width - frame->leftOffset_8_);
	frame->height_34_ = frame->bottomOffset_14_ + (height - frame->topOffset_10_);
}

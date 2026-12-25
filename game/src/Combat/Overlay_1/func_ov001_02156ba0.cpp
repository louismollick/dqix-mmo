#include <globaldefs.h>

struct Struct_ov001_02156ba0_2 {
	unsigned int startFrame_0_;
	unsigned int duration_4_;
	unsigned int unknown_8_[4][3];
};

struct Struct_ov001_02156ba0 {
	struct Struct_ov001_02156ba0_2 segments_0_[16];
	unsigned int pointCount_380_;
	unsigned int segmentIndex_384_;
	unsigned int pathFrame_388_;
	unsigned int unknown_38c_[3];
	unsigned int distancePerFrame_398_;
};

// USA: ClearEventMotionPath_ov001_02156ba0
extern "C" ARM void ClearEventMotionPath_ov001_02156ba0(struct Struct_ov001_02156ba0* motionPath) {
	int i, j;
	for (i = 0; i < 16; i++) {
		motionPath->segments_0_[i].startFrame_0_ = 0;
		motionPath->segments_0_[i].duration_4_ = 0;
		for (j = 0; j < 3; j++) {
			motionPath->segments_0_[i].unknown_8_[0][j] = 0;
			motionPath->segments_0_[i].unknown_8_[1][j] = 0;
			motionPath->segments_0_[i].unknown_8_[2][j] = 0;
			motionPath->segments_0_[i].unknown_8_[3][j] = 0;
		}
	}
	motionPath->pointCount_380_ = 0;
	motionPath->segmentIndex_384_ = 0;
	motionPath->pathFrame_388_ = 0;
	motionPath->distancePerFrame_398_ = 0;
}

#pragma once

#include "NitroSDK/Matrix.h"

struct BoundingBox_02018fbc {
    Vector3fix maxCorner_0_;
    Vector3fix minCorner_c_;
};


extern "C" int IsPointInBoundingBox_02031118(const Vector3fix* point, const BoundingBox_02018fbc* box);
extern "C" int IsPointInRotatedBoundingBox_020321e0(const Vector3fix* point, const BoundingBox_02018fbc* box,
                            int angle, const Vector3fix* pivot, int maxDistanceSq);

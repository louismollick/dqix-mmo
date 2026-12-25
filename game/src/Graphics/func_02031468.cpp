#include <globaldefs.h>
#include "Graphics/Vector.h"

extern "C" ARM fix32_t GetDistanceToSegment_02031468(const Vector3fix* segmentStart, const Vector3fix* segmentEnd,
                                     const Vector3fix* point, Vector3fix* nearestPoint)
{
    fix32_t segmentLength = Vector3fix_Distance(segmentStart, segmentEnd);
    fix32_t startDistance = Vector3fix_Distance(segmentStart, point);
    if (segmentLength == 0) {
        *nearestPoint = *point;
        return startDistance;
    }
    if (startDistance == 0) {
        *nearestPoint = *point;
        return 0;
    }
    Vector3fix segmentDirection;
    Vector3fix pointDirection;
    Vector3fix_Subtract(segmentEnd, segmentStart, &segmentDirection);
    Vector3fixMultiplyScalar(&segmentDirection, fix32_Divide(0x1000, segmentLength), &segmentDirection);
    Vector3fix_Subtract(point, segmentStart, &pointDirection);
    Vector3fixMultiplyScalar(&pointDirection, fix32_Divide(0x1000, startDistance), &pointDirection);
    fix32_t cosine = Vector3fix_InnerProduct(&segmentDirection, &pointDirection);
    if (cosine <= 0) {
        *nearestPoint = *segmentStart;
        return startDistance;
    }
    fix32_t projectedLength = FIX32_MULTIPLY(startDistance, cosine);
    if (segmentLength < projectedLength) {
        *nearestPoint = *segmentEnd;
        return Vector3fix_Distance(point, segmentEnd);
    }
    Vector3fixMultiplyScalar(&segmentDirection, projectedLength, nearestPoint);
    Vector3fix_Add(nearestPoint, segmentStart, nearestPoint);
    return Vector3fix_Distance(point, nearestPoint);
}

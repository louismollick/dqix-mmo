#include <globaldefs.h>
#include "Graphics/Vector.h"

// USA: ComputeSegmentPlaneHit_02032090
extern "C" ARM int ComputeSegmentPlaneHit_02032090(const Vector3fix* segmentStart, const Vector3fix* segmentEnd,
                                 const Vector4fix* plane, fix32_t* hitFraction, Vector3fix* hitPoint)
{
    Vector3fix segment;

    Vector3fix_Subtract(segmentEnd, segmentStart, &segment);
    *hitFraction = fix32_Divide(plane->w - Vector3fix_InnerProduct(&plane->xyz, segmentStart),
                              Vector3fix_InnerProduct(&plane->xyz, &segment));
    if (*hitFraction >= 0 && *hitFraction <= 0x1000) {
        Vector3fixMultiplyScalar(&segment, *hitFraction, hitPoint);
        Vector3fix_Add(segmentStart, hitPoint, hitPoint);
        return 1;
    }
    return 0;
}

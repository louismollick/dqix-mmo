#include <globaldefs.h>
#include "Graphics/Vector.h"
#include "NitroSDK/Matrix.h"

struct Struct_020312bc {
    Vector3fix vertices_0_[3];
    Vector3fix normal_24_;
};

extern "C" int ComputeSegmentTriangleHit_02031b84(const Vector3fix*, const Vector3fix*, const Vector3fix*,
                              const Vector3fix*, const Vector3fix*, const Vector3fix*,
                              fix32_t*, fix32_t*, fix32_t*, fix32_t*);
extern "C" Vector3fix func_02031d20(const Vector3fix*, const Vector3fix*,
                                    const Vector3fix*, const Vector3fix*);

extern "C" ARM int PushSphereOutOfWalls_020315b8(const Struct_020312bc* triangles, int triangleCount,
                                  const Vector3fix* sphereCenter, fix32_t sphereRadius,
                                  Vector3fix* outSphereCenter, const Vector3fix* previousPosition)
{
    int wallTriangleIndex = -1;
    fix32_t negativeRadius;
    bool isPushed, isSegmentHit;
    int64_t wideRadiusSq = (int64_t)sphereRadius * sphereRadius + 0x800;
    fix32_t radiusSq = (fix32_t)(wideRadiusSq >> 12);
    *outSphereCenter = *sphereCenter;
    Vector3fix priorCenterBeforePush = *sphereCenter;
    Vector3fix startCenter = *sphereCenter;
    Vector3fix priorNormal;
    for (int i = 0; i < 2; ++i) {
        int segmentHitCount = 0;
        negativeRadius = -sphereRadius;
        int noHit = -1;
        for (int j = 0; j < triangleCount; ++j) {
            isPushed = false;
            isSegmentHit = false;
            const Struct_020312bc* triangle = &triangles[j];
            Vector3fix centerBeforePush = *outSphereCenter;
            if (triangle->normal_24_.y > 0x800)
                continue;
            Vector3fix segmentStart, segmentEnd, firstVertex, secondVertex, thirdVertex, normal, segmentOffset;
            segmentStart = *outSphereCenter;
            Vector3fixMultiplyScalar(&triangle->normal_24_, negativeRadius, &segmentOffset);
            Vector3fix_Add(&segmentStart, &segmentOffset, &segmentEnd);
            firstVertex = triangle->vertices_0_[0];
            secondVertex = triangle->vertices_0_[1];
            thirdVertex = triangle->vertices_0_[2];
            normal = triangle->normal_24_;
            fix32_t firstVertexWeight, secondVertexWeight, thirdVertexWeight, hitFraction;
            int hitResult = ComputeSegmentTriangleHit_02031b84(&segmentStart, &segmentEnd, &firstVertex, &secondVertex, &thirdVertex, &normal,
                                        &firstVertexWeight, &secondVertexWeight, &thirdVertexWeight, &hitFraction);
            if (hitResult == 1 && i == 0) {
                Vector3fix centerOffset;
                Vector3fix_Subtract(&segmentEnd, &segmentStart, &centerOffset);
                Vector3fixMultiplyScalar(&centerOffset, hitFraction, &centerOffset);
                Vector3fix_Add(&segmentStart, &centerOffset, outSphereCenter);
                Vector3fixMultiplyScalar(&normal, sphereRadius, &centerOffset);
                Vector3fix_Add(outSphereCenter, &centerOffset, outSphereCenter);
                isPushed = true;
                wallTriangleIndex = j;
                isSegmentHit = true;
                ++segmentHitCount;
            } else if (hitResult == noHit && i >= 1) {
                Vector3fix nearestPoint;
                nearestPoint = func_02031d20(outSphereCenter, &firstVertex, &secondVertex, &thirdVertex);
                Vector3fix nearestToCenter;
                Vector3fix_Subtract(outSphereCenter, &nearestPoint, &nearestToCenter);
                fix32_t distanceYSq = FIX32_MULTIPLY(nearestToCenter.y, nearestToCenter.y);
                fix32_t distanceXSq = FIX32_MULTIPLY(nearestToCenter.x, nearestToCenter.x);
                fix32_t distanceZSq = FIX32_MULTIPLY(nearestToCenter.z, nearestToCenter.z);
                fix32_t distanceXYSq = distanceXSq + distanceYSq;
                fix32_t distanceSq = distanceXSq + distanceYSq + distanceZSq;
                if (distanceSq < radiusSq) {
                    fix32_t pushScale = fix32_Divide(sphereRadius, fix32_Sqrt(distanceSq));
                    Vector3fixMultiplyScalar(&nearestToCenter, pushScale, &nearestToCenter);
                    Vector3fix_Add(&nearestPoint, &nearestToCenter, outSphereCenter);
                    isPushed = true;
                    if (wallTriangleIndex == noHit)
                        wallTriangleIndex = j;
                }
            }
            if (!isPushed)
                continue;
            normal = triangle->normal_24_;
            if (previousPosition) {
                Vector3fix previousCenter = *previousPosition;
                previousCenter.y = sphereCenter->y;
                if (Vector3fix_Distance(outSphereCenter, &priorCenterBeforePush) > 4) {
                    fix32_t cornerCosine = Vector3fix_InnerProduct(&normal, &priorNormal);
                    if (cornerCosine < 0xfd7 && cornerCosine > 0x800) {
                        Vector3fix priorToPrevious, currentToPrevious;
                        Vector3fix_Subtract(&previousCenter, &priorCenterBeforePush, &priorToPrevious);
                        Vector3fix_Subtract(&previousCenter, outSphereCenter, &currentToPrevious);
                        fix32_t offsetsDot = Vector3fix_InnerProduct(&priorToPrevious, &currentToPrevious);
                        fix32_t offsetsDistance = Vector3fix_Distance(&priorToPrevious, &currentToPrevious);
                        if (offsetsDot < offsetsDistance * 0x4cc) {
                            Vector3fix startToPrevious;
                            Vector3fix_Subtract(&previousCenter, &startCenter, &startToPrevious);
                            fix32_t priorDot = Vector3fix_InnerProduct(&priorToPrevious, &startToPrevious);
                            fix32_t currentDot = Vector3fix_InnerProduct(&currentToPrevious, &startToPrevious);
                            if (priorDot < 0 || currentDot < 0) {
                                outSphereCenter->z = previousPosition->z;
                                outSphereCenter->x = previousPosition->x;
                                return wallTriangleIndex;
                            }
                        }
                    }
                }
            }
            if (isSegmentHit || segmentHitCount == 0)
                priorNormal = normal;
            priorCenterBeforePush = centerBeforePush;
        }
    }
    return wallTriangleIndex;
}

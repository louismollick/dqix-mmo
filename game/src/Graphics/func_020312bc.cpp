#include <globaldefs.h>
#include "Graphics/Vector.h"

struct Struct_020312bc { Vector3fix vertices_0_[3]; Vector3fix normal_24_; };
extern "C" {
    int ComputeSegmentTriangleHit_02031b84(const Vector3fix*, const Vector3fix*, const Vector3fix*,
                    const Vector3fix*, const Vector3fix*, const Vector3fix*,
                    fix32_t*, fix32_t*, fix32_t*, fix32_t*);
    int ComputeSegmentPlaneHit_02032090(const Vector3fix*, const Vector3fix*, const Vector4fix*, fix32_t*, Vector3fix*);
}
extern "C" ARM int FindHighestGroundTriangleHit_020312bc(const Struct_020312bc* triangles, int triangleCount,
                                 const Vector3fix* segmentStart, const Vector3fix* segmentEnd, Vector3fix* hitPoint)
{
    int bestIndex = -1;
    fix32_t bestHeight;
    for (int i = 0; i < triangleCount; ++i) {
        const Struct_020312bc* triangle = &triangles[i];
        if (triangle->normal_24_.y > 0x800) {
            fix32_t firstVertexWeight, secondVertexWeight, thirdVertexWeight, hitFraction;
            if (ComputeSegmentTriangleHit_02031b84(segmentStart, segmentEnd, &triangle->vertices_0_[0], &triangle->vertices_0_[1],
                             &triangle->vertices_0_[2], &triangle->normal_24_, &firstVertexWeight, &secondVertexWeight, &thirdVertexWeight, &hitFraction) == 1) {
                int64_t secondVertexWeightedY = (int64_t)triangle->vertices_0_[1].y * secondVertexWeight + 0x800;
                int64_t firstVertexWeightedY = (int64_t)triangle->vertices_0_[0].y * firstVertexWeight + 0x800;
                int64_t thirdVertexWeightedY = (int64_t)triangle->vertices_0_[2].y * thirdVertexWeight + 0x800;
                fix32_t secondVertexHeightShare = (fix32_t)(secondVertexWeightedY >> 12);
                fix32_t firstVertexHeightShare = (fix32_t)(firstVertexWeightedY >> 12);
                fix32_t thirdVertexHeightShare = (fix32_t)(thirdVertexWeightedY >> 12);
                fix32_t partialHeight = firstVertexHeightShare + secondVertexHeightShare;
                fix32_t height = firstVertexHeightShare + secondVertexHeightShare + thirdVertexHeightShare;
                if (bestIndex < 0 || bestHeight < height) {
                    bestHeight = height;
                    bestIndex = i;
                }
            }
        }
    }
    if (bestIndex >= 0) {
        const Struct_020312bc* bestTriangle = &triangles[bestIndex];
        Vector4fix normalPlane;
        Vector3fix secondEdge;
        Vector3fix firstEdge;
        Vector4fix plane;
        fix32_t planeHitFraction;
        normalPlane.xyz = bestTriangle->normal_24_;
        normalPlane.w = Vector3fix_InnerProduct(&normalPlane.xyz, &bestTriangle->vertices_0_[0]);
        Vector3fix_Subtract(&bestTriangle->vertices_0_[1], &bestTriangle->vertices_0_[0], &firstEdge);
        Vector3fix_Subtract(&bestTriangle->vertices_0_[2], &bestTriangle->vertices_0_[0], &secondEdge);
        Vector3fix_CrossProduct(&firstEdge, &secondEdge, &plane.xyz);
        plane.w = Vector3fix_InnerProduct(&plane.xyz, &bestTriangle->vertices_0_[0]);
        if (ComputeSegmentPlaneHit_02032090(segmentStart, segmentEnd, &plane, &planeHitFraction, hitPoint) == 0)
            bestIndex = -1;
    }
    return bestIndex;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}

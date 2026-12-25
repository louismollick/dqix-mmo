#include <globaldefs.h>
#include "Graphics/Vector.h"

extern "C" ARM int ComputeSegmentTriangleHit_02031b84(const Vector3fix* segmentStart, const Vector3fix* segmentEnd,
                                 const Vector3fix* firstVertex, const Vector3fix* secondVertex,
                                 const Vector3fix* thirdVertex, const Vector3fix* normal,
                                 fix32_t* firstVertexWeight, fix32_t* secondVertexWeight, fix32_t* thirdVertexWeight,
                                 fix32_t* hitFraction)
{
    Vector3fix firstEdge, secondEdge, endToStart, triangleNormal, vertexToStart, edgeWeightAxis;
    Vector3fix_Subtract(secondVertex, firstVertex, &firstEdge);
    Vector3fix_Subtract(thirdVertex, firstVertex, &secondEdge);
    Vector3fix_Subtract(segmentStart, segmentEnd, &endToStart);
    Vector3fix_CrossProduct(&firstEdge, &secondEdge, &triangleNormal);
    fix32_t denominator = Vector3fix_InnerProduct(&endToStart, &triangleNormal);
    if (denominator <= 0)
        return 0;
    Vector3fix_Subtract(segmentStart, firstVertex, &vertexToStart);
    *hitFraction = Vector3fix_InnerProduct(&vertexToStart, &triangleNormal);
    if (*hitFraction < 0)
        return 0;
    if (*hitFraction > denominator)
        return 0;
    Vector3fix_CrossProduct(&endToStart, &vertexToStart, &edgeWeightAxis);
    *secondVertexWeight = Vector3fix_InnerProduct(&secondEdge, &edgeWeightAxis);
    if (*secondVertexWeight < 0 || *secondVertexWeight > denominator)
        return -1;
    *thirdVertexWeight = -Vector3fix_InnerProduct(&firstEdge, &edgeWeightAxis);
    if (*thirdVertexWeight < 0 || *secondVertexWeight + *thirdVertexWeight > denominator)
        return -1;
    fix32_t inverseDenominator = fix32_Divide(0x1000, denominator);
    *hitFraction = FIX32_MULTIPLY(*hitFraction, inverseDenominator);
    *secondVertexWeight = FIX32_MULTIPLY(*secondVertexWeight, inverseDenominator);
    *thirdVertexWeight = FIX32_MULTIPLY(*thirdVertexWeight, inverseDenominator);
    *firstVertexWeight = 0x1000 - *secondVertexWeight - *thirdVertexWeight;
    return 1;
}

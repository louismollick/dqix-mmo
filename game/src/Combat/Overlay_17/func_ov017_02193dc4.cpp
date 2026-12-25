#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Vector.h"
#include "Resource/GameResources.h"
#include "World/Object3D.h"

struct Struct_020312bc {
    Vector3fix vertices_0_[3];
    Vector3fix normal_24_;
};

struct Struct_02033f6c {
    unsigned short unknown_0_;
    unsigned short unknown_2_;
    unsigned short unknown_4_;
    unsigned short unknown_6_;
};

struct Struct_ov017_02192b48_5 {
    int unknown_0_;
};

struct Struct_ov017_02192b48_6 {
    Struct_ov017_02192b48_5* unknown_0_;
    unsigned char unknown_4_[0x10];
    Struct_02033f6c* pTriangleAttributes_14_;
};

struct Struct_ov017_02192b48_7 {
    int unknown_0_;
    Struct_ov017_02192b48_6* pCollision_4_;
};

struct Struct_ov017_02192b48_8 {
    unsigned char unknown_0_[0x24];
    Struct_ov017_02192b48_7* pResource_24_;
};

struct Struct_ov017_02193dc4_3 {
#if defined(jpn)
    unsigned char unknown_0_[0x844];
#else
    unsigned char unknown1_0_[0x824];
#endif
    Struct_ov017_02192b48_8** pCollisionEntries_824_;
    unsigned char unknown_828_[0x4];
    int blockCount_82c_;
};

struct Struct_ov017_02193dc4_4 {
    short triangles_0_[96][12];
    int unknown_900_;
    int scale_904_;
    Vector3i origin_908_;
    int unknown_914_;
    int rotation_918_;
    int unknown_91c_;
    unsigned char groundAttributeIndices_920_[96];
};

struct Struct_ov017_02193dc4 {
    Vector3i upperCorner_0_;
    Vector3i lowerCorner_c_;
};

class Struct_ov017_02193dc4_2 : public Object3D {
public:
    short fallSpeed_ac_;
};

extern "C" void* GetZone3D_02012fe4(void);
extern "C" void UnpackCollisionTriangle_02031188(Struct_020312bc* triangle, short* packedTriangle);
extern "C" long long ComputeFixedPointCosine_020c32f8(int);
extern "C" long long ComputeFixedPointSine_020c3260(int);
extern "C" float ConvertInt64ToFloat_0200c700(long long);
extern "C" int FindHighestGroundTriangleHit_020312bc(Struct_020312bc* triangles, int triangleCount, Vector3fix* segmentStart, Vector3fix* segmentEnd, Vector3fix* hitPoint);
extern "C" int GetCollisionTriangles_02017d90(Struct_ov017_02193dc4_3* zone, int blockIndex, Struct_ov017_02193dc4_4* packedTriangles, Struct_ov017_02193dc4 searchBox, Struct_ov017_02193dc4_2* object);
extern "C" void ClearWallCollision_02033f2c(struct Struct_02033f2c* object);
extern "C" void func_02033f6c(void* arg0, Struct_02033f6c* arg1);

// USA: UpdateStarflightGroundAttributes_ov017_02193dc4
extern "C" ARM int UpdateStarflightGroundAttributes_ov017_02193dc4(Struct_ov017_02193dc4_2* starflight) {
    Struct_ov017_02193dc4_4 packedTriangles;
    Struct_020312bc triangles[96];
    Struct_ov017_02193dc4_3* zone;
    int totalTriangleCount;
    int i;

    GameState::GetInstance();
    GetGameResources();
    zone = (Struct_ov017_02193dc4_3*)GetZone3D_02012fe4();
    Struct_ov017_02193dc4 searchBox;
    Vector3i position = starflight->position_;
    totalTriangleCount = 0;
    searchBox.upperCorner_0_ = position;
    searchBox.lowerCorner_c_ = position;
    searchBox.upperCorner_0_.x += starflight->GetRadius() / 2;
    searchBox.upperCorner_0_.y += starflight->GetHeight();
    searchBox.upperCorner_0_.z += starflight->GetRadius() / 2;
    searchBox.lowerCorner_c_.x -= starflight->GetRadius() / 2;
    searchBox.lowerCorner_c_.y -= 0x28000;
    searchBox.lowerCorner_c_.z -= starflight->GetRadius() / 2;
    ClearWallCollision_02033f2c((Struct_02033f2c*)starflight);
    for (i = 0; i < zone->blockCount_82c_; i++) {
        int triangleCount = GetCollisionTriangles_02017d90(zone, i, &packedTriangles, searchBox, starflight);
        if (triangleCount > 0) {
            totalTriangleCount += triangleCount;
            for (int j = 0; j < triangleCount; j++) {
                UnpackCollisionTriangle_02031188(&triangles[j], packedTriangles.triangles_0_[j]);
                Vector3fixMultiplyScalar(&triangles[j].vertices_0_[0], packedTriangles.scale_904_ << 12, &triangles[j].vertices_0_[0]);
                Vector3fixMultiplyScalar(&triangles[j].vertices_0_[1], packedTriangles.scale_904_ << 12, &triangles[j].vertices_0_[1]);
                Vector3fixMultiplyScalar(&triangles[j].vertices_0_[2], packedTriangles.scale_904_ << 12, &triangles[j].vertices_0_[2]);
            }
            Vector3i localPosition = position;
            Matrix3x3 rotationMatrix;
            Vector3i segmentStart;
            Vector3i segmentEnd;
            Vector3i hitPoint;
            Vector3fix_Subtract(&localPosition, &packedTriangles.origin_908_, &localPosition);
            int angle = -(packedTriangles.rotation_918_ - 25735);
            int cosine = (int)(4096.0f * (ConvertInt64ToFloat_0200c700(ComputeFixedPointCosine_020c32f8(angle)) / 4294967296.0f));
            int sine = (int)(4096.0f * (ConvertInt64ToFloat_0200c700(ComputeFixedPointSine_020c3260(angle)) / 4294967296.0f));
            Mat3x3_WriteRotationY(&rotationMatrix, sine, cosine);
            Mat3x3_ApplyToVector(&localPosition, &rotationMatrix, &localPosition);
            segmentStart = localPosition;
            segmentStart.y += 0x800;
            segmentEnd = localPosition;
            segmentEnd.y -= 0x28000;
            int groundTriangleIndex = FindHighestGroundTriangleHit_020312bc(triangles, triangleCount, &segmentStart, &segmentEnd, &hitPoint);
            if (groundTriangleIndex != -1) {
                hitPoint.y += 0x199;
                Vector3fix_Add(&hitPoint, &packedTriangles.origin_908_, &hitPoint);
                Struct_ov017_02192b48_8* collisionEntry = zone->pCollisionEntries_824_[i];
                Struct_ov017_02192b48_7* collisionResource;
                Struct_ov017_02192b48_6* collision;
                if (collisionEntry != NULL && (collisionResource = collisionEntry->pResource_24_) != NULL && (collision = collisionResource->pCollision_4_) != NULL) {
                    if (collision->unknown_0_->unknown_0_ == 3) {
                        Struct_02033f6c groundAttributes = collision->pTriangleAttributes_14_[packedTriangles.groundAttributeIndices_920_[groundTriangleIndex]];
                        func_02033f6c(starflight, &groundAttributes);
                    }
                }
            }
        }
    }
    starflight->fallSpeed_ac_ = 0;
    return totalTriangleCount;
}

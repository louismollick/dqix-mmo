#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Vector.h"
#include "Resource/GameResources.h"
#include "World/Object3D.h"

struct Struct_020312bc {
    Vector3fix vertices_0_[3];
    Vector3fix normal_24_;
};

struct Struct_02033edc {
    Vector3fix vertices_0_[3];
    Vector3fix normal_24_;
};

struct Struct_02033edc_2;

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

struct Struct_ov017_02192b48_9 {
    unsigned char unknown_0_[0x2c];
    Struct_ov017_02192b48_8* pFirstChild_2c_;
};

struct Struct_ov017_02192b48_10 {
    unsigned char unknown_0_[0x44];
    Struct_ov017_02192b48_9* pEntries_44_;
};

struct Struct_ov017_02192b48 {
    Struct_ov017_02192b48_10* pBMDJStruct_0_;
    unsigned char unknown_4_[0x44];
};

struct Struct_ov017_02192b48_2 {
    unsigned short currentZoneID_0_;
#if defined(jpn)
    unsigned char unknown_2_[0x440 - 0x2];
#else
    unsigned char unknown1_2_[0x420 - 0x2];
#endif
    Struct_ov017_02192b48* grottoTileMapData_420_;
    unsigned char unknown_424_[0x824 - 0x424];
    Struct_ov017_02192b48_8** pCollisionEntries_824_;
    unsigned char unknown_828_[0x23b8 - 0x828];
    unsigned char isInMainGrottoFloor_23b8_;
};

struct PackedTriangles_02017d90 {
    short triangles_0_[96][12];
    int unknown_900_;
    int scale_904_;
    Vector3i origin_908_;
    int unknown_914_;
    int rotation_918_;
    int unknown_91c_;
    unsigned char groundAttributeIndices_920_[96];
};

struct Struct_ov017_02192b48_3 {
    Vector3i unknown_0_;
    Vector3i unknown_c_;
};

class Struct_ov017_02192b48_4 : public Object3D {
public:
    short fallSpeed_ac_;
    unsigned char unknown_ae_[0xd4 - 0xae];
    Vector3i moveTarget_d4_;
    unsigned char stateFlags_e0_;
};

extern int gGroundProbeXOffsets_ov017_021d62d8[8];
extern int gGroundProbeZOffsets_ov017_021d62f8[8];

extern "C" void* GetZone3D_02012fe4(void);
extern "C" void UnpackCollisionTriangle_02031188(Struct_020312bc* triangle, short* packedTriangle);
extern "C" long long ComputeFixedPointCosine_020c32f8(int);
extern "C" long long ComputeFixedPointSine_020c3260(int);
extern "C" float ConvertInt64ToFloat_0200c700(long long);
extern "C" int FindHighestGroundTriangleHit_020312bc(Struct_020312bc* triangles, int triangleCount, Vector3fix* segmentStart, Vector3fix* segmentEnd, Vector3fix* hitPoint);
extern "C" int PushSphereOutOfWalls_020315b8(Struct_020312bc* triangles, int triangleCount, Vector3fix* sphereCenter, fix32_t sphereRadius, Vector3fix* outSphereCenter, Vector3i* previousPosition);
extern "C" void func_02033f6c(void* arg0, Struct_02033f6c* arg1);
extern "C" void func_02033fa8(void* arg0, Struct_02033f6c* arg1);
extern "C" void SetWallCollision_02033edc(Struct_02033edc_2* object, Struct_02033edc* wallTriangle);

// USA: CollideObjectWithTriangles_ov017_02192b48
extern "C" ARM int CollideObjectWithTriangles_ov017_02192b48(PackedTriangles_02017d90* packedTriangles, Struct_ov017_02192b48_3* searchBox, int triangleCount, Struct_ov017_02192b48_4* object, unsigned char storeWallAttributes, Vector3i* previousPosition, Vector3i* position, int* startHeight, int* highestGroundHeight, int isWallCollisionEnabled, int* isOnGround, unsigned char storeAttributes, int blockIndex, int isSnappingToGround) {
    Struct_020312bc triangles[96];
    GameState* gameState;
    Struct_ov017_02192b48_2* zone;
    int wallHitCount;
    int stepHeight;
    int i;

    gameState = GameState::GetInstance();
    GetGameResources();
    zone = (Struct_ov017_02192b48_2*)GetZone3D_02012fe4();
    wallHitCount = 0;
    for (i = 0; i < triangleCount; i++) {
        UnpackCollisionTriangle_02031188(&triangles[i], packedTriangles->triangles_0_[i]);
        Vector3fixMultiplyScalar(&triangles[i].vertices_0_[0], packedTriangles->scale_904_ << 12, &triangles[i].vertices_0_[0]);
        Vector3fixMultiplyScalar(&triangles[i].vertices_0_[1], packedTriangles->scale_904_ << 12, &triangles[i].vertices_0_[1]);
        Vector3fixMultiplyScalar(&triangles[i].vertices_0_[2], packedTriangles->scale_904_ << 12, &triangles[i].vertices_0_[2]);
    }
    Vector3i localPosition = *position;
    Matrix3x3 rotationMatrix;
    Vector3i segmentStart;
    Vector3i segmentEnd;
    Vector3i hitPoint;
    Vector3fix_Subtract(&localPosition, &packedTriangles->origin_908_, &localPosition);
    int angle = -(packedTriangles->rotation_918_ - 25735);
    int cosine = (int)(4096.0f * (ConvertInt64ToFloat_0200c700(ComputeFixedPointCosine_020c32f8(angle)) / 4294967296.0f));
    int sine = (int)(4096.0f * (ConvertInt64ToFloat_0200c700(ComputeFixedPointSine_020c3260(angle)) / 4294967296.0f));
    Mat3x3_WriteRotationY(&rotationMatrix, sine, cosine);
    Mat3x3_ApplyToVector(&localPosition, &rotationMatrix, &localPosition);
    segmentStart = localPosition;
    segmentStart.y += 0x1800;
    segmentEnd = localPosition;
    segmentEnd.y -= 0xa000;

    if (!(object->GetFlags() & 0x100)) {
        int groundTriangleIndex = FindHighestGroundTriangleHit_020312bc(triangles, triangleCount, &segmentStart, &segmentEnd, &hitPoint);
        if (groundTriangleIndex != -1) {
            hitPoint.y += 0x199;
            Vector3fix_Add(&hitPoint, &packedTriangles->origin_908_, &hitPoint);
            if (*highestGroundHeight < hitPoint.y) {
                stepHeight = 0x800;
                if (zone->currentZoneID_0_ == 0x1131) {
                    unsigned int tickCount = gameState->GetTickCount();
                    if (tickCount > 10) {
                        tickCount = 10;
                    }
                    stepHeight = (int)(4096.0f * (0.1f + 0.25f * (float)tickCount));
                }
                if (*startHeight - hitPoint.y < stepHeight || (isSnappingToGround && *startHeight - hitPoint.y < 0x1800)) {
                    if (hitPoint.y < *startHeight || fix32abs(*startHeight - hitPoint.y) < 0x1000 || isSnappingToGround) {
                        *isOnGround = 1;
                        position->y = *startHeight;
                        object->position_ = *position;
                        *highestGroundHeight = hitPoint.y;
                        if (fix32abs(*startHeight - hitPoint.y) > 0x28) {
                            position->y = hitPoint.y;
                            object->position_ = *position;
                        }
                        if (isSnappingToGround) {
                            object->moveTarget_d4_ = *position;
                            object->stateFlags_e0_ |= 0x20;
                        }
                        object->fallSpeed_ac_ = 0;
                        if (storeAttributes) {
                            Struct_ov017_02192b48_8* collisionEntry;
                            if (zone->isInMainGrottoFloor_23b8_ == 0) {
                                collisionEntry = zone->pCollisionEntries_824_[blockIndex];
                            } else {
                                collisionEntry = zone->grottoTileMapData_420_[blockIndex].pBMDJStruct_0_->pEntries_44_->pFirstChild_2c_;
                            }
                            Struct_ov017_02192b48_7* collisionResource;
                            Struct_ov017_02192b48_6* collision;
                            if (collisionEntry != NULL && (collisionResource = collisionEntry->pResource_24_) != NULL && (collision = collisionResource->pCollision_4_) != NULL) {
                                if (collision->unknown_0_->unknown_0_ == 3) {
                                    Struct_02033f6c groundAttributes = collision->pTriangleAttributes_14_[packedTriangles->groundAttributeIndices_920_[groundTriangleIndex]];
                                    func_02033f6c(object, &groundAttributes);
                                }
                            }
                        }
                    }
                } else {
                    int isFalling = 1;
                    for (int j = 0; j < 8 && isFalling; j++) {
                        int offsetX = gGroundProbeXOffsets_ov017_021d62d8[j];
                        int offsetZ = gGroundProbeZOffsets_ov017_021d62f8[j];
                        Vector3i offsetSegmentStart = segmentStart;
                        offsetSegmentStart.x += offsetX;
                        offsetSegmentStart.z += offsetZ;
                        Vector3i offsetSegmentEnd = segmentEnd;
                        offsetSegmentEnd.x += offsetX;
                        offsetSegmentStart.z += offsetZ;
                        Vector3i offsetHitPoint;
                        if (FindHighestGroundTriangleHit_020312bc(triangles, triangleCount, &offsetSegmentStart, &offsetSegmentEnd, &offsetHitPoint) != -1) {
                            offsetHitPoint.y += 0x199;
                            Vector3fix_Add(&offsetHitPoint, &packedTriangles->origin_908_, &offsetHitPoint);
                            if (*startHeight > offsetHitPoint.y && *startHeight - offsetHitPoint.y < stepHeight) {
                                isFalling = 0;
                            }
                        }
                    }
                    if (isFalling) {
                        *isOnGround = 0;
                    }
                }
            }
        }
    }

    if (isWallCollisionEnabled && !(object->GetFlags() & 0x80)) {
        Vector3i sphereCenter = localPosition;
        sphereCenter.y += 0x800;
        int sphereRadius = 0x800;
        if (object->unknown_0_ & 0x20) {
            int quarterRadius = object->GetRadius() >> 2;
            if (quarterRadius > 0x800) {
                sphereRadius = quarterRadius;
            }
        }
        int wallTriangleIndex = PushSphereOutOfWalls_020315b8(triangles, triangleCount, &sphereCenter, sphereRadius, &hitPoint, previousPosition);
        if (wallTriangleIndex >= 0) {
            Mat3x3_Invert(&rotationMatrix, &rotationMatrix);
            Mat3x3_ApplyToVector(&hitPoint, &rotationMatrix, &hitPoint);
            position->x = hitPoint.x + packedTriangles->origin_908_.x;
            position->z = hitPoint.z + packedTriangles->origin_908_.z;
            object->position_ = *position;
            wallHitCount++;
            Struct_02033edc wallTriangle;
            Vector3fix_Add(&triangles[wallTriangleIndex].vertices_0_[0], &packedTriangles->origin_908_, &wallTriangle.vertices_0_[0]);
            Vector3fix_Add(&triangles[wallTriangleIndex].vertices_0_[1], &packedTriangles->origin_908_, &wallTriangle.vertices_0_[1]);
            Vector3fix_Add(&triangles[wallTriangleIndex].vertices_0_[2], &packedTriangles->origin_908_, &wallTriangle.vertices_0_[2]);
            wallTriangle.normal_24_ = triangles[wallTriangleIndex].normal_24_;
            SetWallCollision_02033edc((Struct_02033edc_2*)object, &wallTriangle);
            if (storeWallAttributes && storeAttributes) {
                Struct_ov017_02192b48_8* collisionEntry;
                if (zone->isInMainGrottoFloor_23b8_ == 0) {
                    collisionEntry = zone->pCollisionEntries_824_[blockIndex];
                } else {
                    collisionEntry = zone->grottoTileMapData_420_[blockIndex].pBMDJStruct_0_->pEntries_44_->pFirstChild_2c_;
                }
                Struct_ov017_02192b48_7* collisionResource;
                Struct_ov017_02192b48_6* collision;
                if (collisionEntry != NULL && (collisionResource = collisionEntry->pResource_24_) != NULL && (collision = collisionResource->pCollision_4_) != NULL) {
                    if (collision->unknown_0_->unknown_0_ == 3) {
                        Struct_02033f6c wallAttributes = collision->pTriangleAttributes_14_[packedTriangles->groundAttributeIndices_920_[wallTriangleIndex]];
                        func_02033fa8(object, &wallAttributes);
                    }
                }
            }
        }
    }
    return wallHitCount;
}

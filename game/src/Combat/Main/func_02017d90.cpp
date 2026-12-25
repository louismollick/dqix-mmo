#include <globaldefs.h>
#include "World/Object3D.h"
#include "NitroSDK/Matrix.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"

struct PackedTriangles_02017d90 {
    short triangles_0_[96][12];
    int unknown_900_;
    int scale_904_;
    Vector3i origin_908_;
    int unknown_914_;
    int rotation_918_;
};
struct SearchBox_02017d90_2 { Vector3i upperCorner_0_; Vector3i lowerCorner_c_; };
extern "C" long long ComputeFixedPointCosine_020c32f8(int);
extern "C" long long ComputeFixedPointSine_020c3260(int);
extern "C" float ConvertInt64ToFloat_0200c700(long long);
extern "C" int func_0204c030(void*, PackedTriangles_02017d90*, SearchBox_02017d90_2);

// USA: GetCollisionTriangles_02017d90
extern "C" ARM int GetCollisionTriangles_02017d90(Zone3D* zone, int blockIndex, PackedTriangles_02017d90* packedTriangles, SearchBox_02017d90_2 searchBox, Object3D* object) {
    if (zone->isInMainGrottoFloor_23b8_) {
        if (!object) return 0;
        FloorMap* floorMap = &zone->grotto_.floorMap_;
        BMDJEntry_02016874_2* tileEntry;
        int originX, originZ, rotation;
        if (blockIndex < 256) {
            GrottoTile_02013490* tile = &((GrottoTile_02013490*)zone->grottoTileMapData_420_)[blockIndex];
            if (tile->pBMDJStruct_0_) tileEntry = tile->pBMDJStruct_0_->pEntries_44_->pFirstChild_2c_;
            else return 0;
            originX = tile->position_3c_.x;
            originZ = tile->position_3c_.z;
            rotation = tile->rotationAngle_38_;
        } else {
            if (GetBMDJStructByIndex_020196fc(zone, 4))
                tileEntry = GetBMDJStructByIndex_020196fc(zone, 4)->pEntries_44_->pFirstChild_2c_;
            else return 0;
            originX = floorMap->upStairWorldX;
            originZ = floorMap->upStairWorldZ;
            rotation = floorMap->fpUpStairRotation;
        }
        if (!tileEntry) return 0;
        if (!tileEntry->pResource_24_) return 0;
        if (tileEntry->flags_2_ & 4) return 0;
        BMDJEntry_02016874_2* linkedTileEntry = tileEntry->pParent_28_;
        while (linkedTileEntry) {
            if (linkedTileEntry->flags_2_ & 4) return 0;
            linkedTileEntry = linkedTileEntry->pParent_28_;
        }
        void* tileCollision = tileEntry->pResource_24_->pCollision_4_;
        if (!tileCollision) return 0;
        SearchBox_02017d90_2 localBox;
        Vector3i origin;
        Matrix3x3 rotationMatrix;
        localBox.upperCorner_0_ = object->position_;
        func_020130a8(&origin, originX, 0, originZ);
        Vector3fix_Subtract(&localBox.upperCorner_0_, &origin, &localBox.upperCorner_0_);
        int angle = -(rotation - 25735);
        int cosine = (int)(4096.0f * (ConvertInt64ToFloat_0200c700(ComputeFixedPointCosine_020c32f8(angle)) / 4294967296.0f));
        int sine = (int)(4096.0f * (ConvertInt64ToFloat_0200c700(ComputeFixedPointSine_020c3260(angle)) / 4294967296.0f));
        Mat3x3_WriteRotationY(&rotationMatrix, sine, cosine);
        Mat3x3_ApplyToVector(&localBox.upperCorner_0_, &rotationMatrix, &localBox.upperCorner_0_);
        localBox.lowerCorner_c_ = localBox.upperCorner_0_;
        localBox.upperCorner_0_.x += object->GetRadius() / 2;
        localBox.upperCorner_0_.y += object->GetHeight();
        localBox.upperCorner_0_.z += object->GetRadius() / 2;
        localBox.lowerCorner_c_.x -= object->GetRadius() / 2;
        localBox.lowerCorner_c_.y -= 0xa000;
        localBox.lowerCorner_c_.z -= object->GetRadius() / 2;
        int tileTriangleCount = func_0204c030(tileCollision, packedTriangles, localBox);
        packedTriangles->origin_908_ = origin;
        packedTriangles->rotation_918_ = rotation;
        return tileTriangleCount;
    }
    BMDJEntry_02016874_2* collisionEntry = (*(BMDJEntry_02016874_2***)(zone->unk_5f0 + 0x234))[blockIndex];
    if (!collisionEntry->pResource_24_) return 0;
    if (collisionEntry->flags_2_ & 4) return 0;
    BMDJEntry_02016874_2* linkedCollisionEntry = collisionEntry->pParent_28_;
    while (linkedCollisionEntry) {
        if (linkedCollisionEntry->flags_2_ & 4) return 0;
        linkedCollisionEntry = linkedCollisionEntry->pParent_28_;
    }
    if (collisionEntry->flags_2_ & 1) return 0;
    void* collision = collisionEntry->pResource_24_->pCollision_4_;
    if (!collision) return 0;
    Vector3i entryPosition = collisionEntry->position_8_;
    Vector3fix_Subtract(&searchBox.upperCorner_0_, &entryPosition, &searchBox.upperCorner_0_);
    Vector3fix_Subtract(&searchBox.lowerCorner_c_, &entryPosition, &searchBox.lowerCorner_c_);
    searchBox.lowerCorner_c_.x -= collisionEntry->lowerMargin_58_.x;
    searchBox.lowerCorner_c_.y -= collisionEntry->lowerMargin_58_.y;
    searchBox.lowerCorner_c_.z -= collisionEntry->lowerMargin_58_.z;
    searchBox.upperCorner_0_.x += collisionEntry->upperMargin_64_.x;
    searchBox.upperCorner_0_.y += collisionEntry->upperMargin_64_.y;
    searchBox.upperCorner_0_.z += collisionEntry->upperMargin_64_.z;
    int triangleCount = func_0204c030(collision, packedTriangles, searchBox);
    Vector3fix_Add(&packedTriangles->origin_908_, &entryPosition, &packedTriangles->origin_908_);
    int entryRotation = collisionEntry->rotation_6_;
    float roundedRotation;
    if ((float)entryRotation / 4096.0f > 0) roundedRotation = 0.5f + 4096.0f * ((float)entryRotation / 4096.0f);
    else roundedRotation = 4096.0f * ((float)entryRotation / 4096.0f) - 0.5f;
    packedTriangles->rotation_918_ = (int)roundedRotation;
    return triangleCount;
}

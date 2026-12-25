#include <globaldefs.h>
#include "NitroSDK/Matrix.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define REGION_VALUE(jpnValue, usaValue) jpnValue
#else
#define REGION_VALUE(jpnValue, usaValue) usaValue
#endif

struct GameState;
struct SafeAllocator;

struct Struct_0201a600_6 {
    Matrix3x3 rotation_0_;
    Vector3i position_24_;
    int rotationAngle_30_;
};

struct Struct_0201a600_8 {
    unsigned char* unknown_0_;
    unsigned char* unknown_4_;
    int unknown_8_;
    int unknown_c_;
    unsigned char stairsUpX_10_;
    unsigned char stairsUpY_11_;
    unsigned char stairsDownX_12_;
    unsigned char stairsDownY_13_;
    Struct_0201a600_6 upStairsTransform_14_;
    Struct_0201a600_6 downStairsTransform_48_;
};

struct Struct_0201a600_9 {
    char unknown_0_[REGION_VALUE(0x1e8, 0x1c8)];
    Struct_0201a600_8 floorMap_1c8_;
};

struct Struct_0201a600_10 {
    char unknown_0_[5];
    unsigned char activeEnviron_5_;
    char unknown_6_[2];
    signed char floorZoneSetIndex_8_;
    char unknown_9_[3];
    int entranceZoneId_c_;
    Vector3i entrancePosition_10_;
    char unknown_1c_[REGION_VALUE(0x30, 0x50)];
    char activeMapData_6c_[1];
};

struct Struct_0201a600 {
    int unknown_0_;
    int corners_4_[6];
    int destinationZoneId_1c_;
    Vector3i unknown_20_[4];
    short arrivalFacing_50_;
    short angle_52_;
    int maxDistanceSq_54_;
    int center_58_[3];
    int unknown_64_[2];
    int unknown_6c_;
};

struct Struct_0201a600_2 {
    unsigned short zoneId_0_;
};

struct Struct_0201a600_3 {
    unsigned short currentZoneID_0_;
    unsigned short previousZoneID_2_;
    char unknown_4_[4];
    Struct_0201a600_2* pMapListEntry_8_;
    char unknown_c_[REGION_VALUE(0x7c, 0x5c)];
    SafeAllocator* pAllocator_68_;
    char zoneFeatures_6c_[0x88];
    char unknown_f4_[0x23e8 - 0xf4];
    unsigned char downStairsOrientation_23e8_;
    unsigned char upStairsOrientation_23e9_;
    char unknown_23ea_[2];
    Struct_0201a600_9 activeGrotto_23ec_;
};

struct Struct_0201a600_4 {
    char unknown_0_[REGION_VALUE(0x34c0, 0x36d0)];
    void* unknown_36d0_;
};

struct Struct_0201a600_5 {
    char unknown_0_[7];
    unsigned char hasPosition_7_;
    char unknown_8_[8];
    Vector3i position_10_;
    unsigned short rotationY_1c_;
    char unknown_1e_[0x44];
    unsigned char unknown_62_;
    unsigned char unknown_63_;
    char unknown_64_[4];
    unsigned char isReturnToGrottoFloor_68_;
};

extern "C" {
GameState* _ZN9GameState11GetInstanceEv();
Struct_0201a600_10* _ZN9GameState15GetGrottoStructEv(GameState* arg0);
int _ZNK19TreasureMapMetadata10GetMapTypeEv(void* arg0);
void* _ZN9GameState20GetUnknownGameObjectEv(GameState* arg0);
void _ZN15Struct_020134e026AllocateZoneExits_0201e518EiP13SafeAllocator(void* arg0, int arg1, SafeAllocator* arg2);
void _ZN15Struct_020134e023AppendZoneExit_0201e574ERKNS_17Struct_0201cb60_3E(void* arg0, const Struct_0201a600* arg1);
int func_0201b5d8(int arg0);
int func_0201b588(int arg0);
unsigned short _ZNK17ActiveGrottoClass19GetActiveGrottoSeedEv(const Struct_0201a600_9* arg0);
int _ZNK17ActiveGrottoClass22GetActiveGrottoEnvironEv(const Struct_0201a600_9* arg0);
int _ZNK17ActiveGrottoClass13GetFloorCountEv(const Struct_0201a600_9* arg0);
int _Z39GenerateGrottoObjectPositionOrientationPviiPiS0_PK24TileFeaturePlacementDatab(
    void* arg0, int arg1, int arg2, int* arg3, int* arg4, const void* arg5, bool arg6);
int _ZNK8FloorMap16GetAdjacencyBitsEii(const Struct_0201a600_8* arg0, int arg1, int arg2);
Struct_0201a600_6* func_0201ae8c(Struct_0201a600_6* arg0, Struct_0201a600_6* arg1);
Struct_0201a600_5* GetZoneEntry_0200fd0c(GameState* gameState);
int GetGroundHeight_02018fbc(Struct_0201a600_3* zone, Vector3i* position);
void __clear(void* arg0, int arg1);
void func_02024d94(void* arg0, unsigned short arg1, Vector3i* arg2);
}

extern const unsigned char data_020e6e44[15];

struct Struct_0201a600_7 {
    unsigned char adjacencyBits_0_;
};

static inline Struct_0201a600_7 inline_0201a600(const Struct_0201a600_8* arg0, int arg1, int arg2) {
    Struct_0201a600_7 var0;
    var0.adjacencyBits_0_ = _ZNK8FloorMap16GetAdjacencyBitsEii(arg0, arg1, arg2);
    return var0;
}

static inline void* inline_0201a600_2(Struct_0201a600_4* arg0) {
    return arg0->unknown_36d0_;
}

static inline int inline_0201a600_3(int arg0) {
    return (int)(((long long)arg0 * arg0 + 0x800) >> 12);
}

// USA: SetUpGrottoZoneExits_0201a600
extern "C" ARM int SetUpGrottoZoneExits_0201a600(Struct_0201a600_3* zone) {
    GameState* gameState = _ZN9GameState11GetInstanceEv();
    Struct_0201a600_4* gameResources = (Struct_0201a600_4*)GetGameResources();
    Struct_0201a600_9* activeGrotto = &zone->activeGrotto_23ec_;
    void* subScreenDisplay = inline_0201a600_2(gameResources);
    Struct_0201a600_10* grotto = _ZN9GameState15GetGrottoStructEv(gameState);
    SafeAllocator* allocator = zone->pAllocator_68_;
    unsigned char mapType = _ZNK19TreasureMapMetadata10GetMapTypeEv(grotto->activeMapData_6c_);
    _ZN9GameState20GetUnknownGameObjectEv(gameState);
    int zoneId = zone->pMapListEntry_8_->zoneId_0_;
    int floor = zone->currentZoneID_0_ % 20;
    Struct_0201a600 zoneExit;
    int centerY;
    int halfSizeX;
    int halfSizeY;
    int halfSizeZ;
    int centerX;
    int centerZ;
    unsigned char tileX;
    unsigned char tileY;
    int stairsX;
    int stairsZ;
    Struct_0201a600_7 adjacency;
    Struct_0201a600_7* var21 = &adjacency;
    unsigned char adjacencyBits;
    int isListedAdjacency;

    _ZN15Struct_020134e026AllocateZoneExits_0201e518EiP13SafeAllocator(zone->zoneFeatures_6c_, 2, allocator);

    zoneExit.unknown_0_ = 0;
    zoneExit.destinationZoneId_1c_ = -1;
    zoneExit.arrivalFacing_50_ = 0;
    zoneExit.angle_52_ = 0;
    zoneExit.maxDistanceSq_54_ = 0;
    zoneExit.unknown_64_[0] = 0;
    zoneExit.unknown_64_[1] = 0;
    zoneExit.center_58_[0] = 0;
    zoneExit.center_58_[1] = 0;
    zoneExit.center_58_[2] = 0;
    zoneExit.unknown_20_[0].x = 0;
    zoneExit.unknown_20_[0].y = 0;
    zoneExit.unknown_20_[0].z = 0;
    zoneExit.unknown_20_[1].x = 0;
    zoneExit.unknown_20_[1].y = 0;
    zoneExit.unknown_20_[1].z = 0;
    zoneExit.unknown_20_[2].x = 0;
    zoneExit.unknown_20_[2].y = 0;
    zoneExit.unknown_20_[2].z = 0;
    zoneExit.unknown_20_[3].x = 0;
    zoneExit.unknown_20_[3].y = 0;
    zoneExit.unknown_20_[3].z = 0;
    zoneExit.unknown_6c_ = -1;

    if (func_0201b5d8(zoneId)) {
        halfSizeX = 0x2000;
        halfSizeY = 0x2000;
        halfSizeZ = 0x2000;
    } else {
        halfSizeX = 0x800;
        halfSizeY = 0x1800;
        halfSizeZ = 0x400;
    }
    {
        int halfSizeZSq = inline_0201a600_3(halfSizeZ);
        int halfSizeXSq = inline_0201a600_3(halfSizeX);

        zoneExit.maxDistanceSq_54_ = halfSizeXSq + halfSizeZSq;
    }

    isListedAdjacency = 0;
    if (func_0201b5d8(zoneId)) {
        centerX = 0;
        centerY = 0x1000;
        centerZ = 0x11000;
    } else {
        Struct_0201a600_6 upStairsTransform;

        tileX = activeGrotto->floorMap_1c8_.stairsUpX_10_;
        tileY = activeGrotto->floorMap_1c8_.stairsUpY_11_;
        srand(_ZNK17ActiveGrottoClass19GetActiveGrottoSeedEv(activeGrotto));
        zone->upStairsOrientation_23e9_ = _Z39GenerateGrottoObjectPositionOrientationPviiPiS0_PK24TileFeaturePlacementDatab(
            zone, tileX, tileY, &stairsX, &stairsZ, 0, true);
        centerY = 0x1800;
        centerX = stairsX;
        centerZ = stairsZ;
        adjacency = inline_0201a600(&activeGrotto->floorMap_1c8_, tileX, tileY);
        adjacencyBits = adjacency.adjacencyBits_0_;
        upStairsTransform.position_24_.x = centerX;
        upStairsTransform.position_24_.z = centerZ;
        upStairsTransform.position_24_.y = 0;
        if (_ZNK17ActiveGrottoClass22GetActiveGrottoEnvironEv(activeGrotto) == 2) {
            for (int i = 0; i < 15; i++) {
                if (adjacencyBits == data_020e6e44[i]) {
                    isListedAdjacency = 1;
                    break;
                }
            }
        }
        if (isListedAdjacency) {
            upStairsTransform.position_24_.y = 0x666;
        }
        if (zone->upStairsOrientation_23e9_ == 0) {
            upStairsTransform.rotationAngle_30_ = 0x3243;
            Mat3x3_WriteRotationY(&upStairsTransform.rotation_0_, 0, -0x1000);
        } else if (zone->upStairsOrientation_23e9_ == 1) {
            upStairsTransform.rotationAngle_30_ = 0x1921;
            Mat3x3_WriteRotationY(&upStairsTransform.rotation_0_, 0x1000, 0);
        } else if (zone->upStairsOrientation_23e9_ == 2) {
            upStairsTransform.rotationAngle_30_ = 0;
            Mat3x3_WriteIdentity(&upStairsTransform.rotation_0_);
        } else if (zone->upStairsOrientation_23e9_ == 3) {
            upStairsTransform.rotationAngle_30_ = 0x4b65;
            Mat3x3_WriteRotationY(&upStairsTransform.rotation_0_, -0x1000, 0);
        }
        func_0201ae8c(&activeGrotto->floorMap_1c8_.upStairsTransform_14_, &upStairsTransform);
    }

    {
        int highX = centerX + halfSizeX;
        int lowX = centerX - halfSizeX;
        int highY = centerY + halfSizeY;
        int lowY = centerY - halfSizeY;
        int highZ = centerZ + halfSizeZ;
        int lowZ = centerZ - halfSizeZ;

        zoneExit.center_58_[1] = centerY;
        zoneExit.corners_4_[0] = highX;
        zoneExit.center_58_[0] = centerX;
        zoneExit.center_58_[2] = centerZ;
        zoneExit.corners_4_[1] = highY;
        zoneExit.corners_4_[2] = highZ;
        zoneExit.corners_4_[3] = lowX;
        zoneExit.corners_4_[4] = lowY;
        zoneExit.corners_4_[5] = lowZ;
    }

    if (func_0201b5d8(zoneId) && mapType != 2) {
        zoneExit.destinationZoneId_1c_ = _ZNK17ActiveGrottoClass13GetFloorCountEv(activeGrotto) + 40000 + grotto->floorZoneSetIndex_8_ * 20;
    } else if (floor == 1 || mapType == 2) {
        zoneExit.destinationZoneId_1c_ = grotto->entranceZoneId_c_;
        Vector3i entrancePosition = grotto->entrancePosition_10_;
        entrancePosition.z += 0x2000;
        zoneExit.unknown_20_[0] = zoneExit.unknown_20_[1] = zoneExit.unknown_20_[2] = zoneExit.unknown_20_[3] = entrancePosition;
    } else {
        zoneExit.destinationZoneId_1c_ = zoneId - 1;
    }

    {
        Struct_0201a600_5* zoneEntry = GetZoneEntry_0200fd0c(gameState);

        if ((zoneId > zone->previousZoneID_2_ || !func_0201b588(zone->previousZoneID_2_))
            && zoneEntry->unknown_62_ == 0 && zoneEntry->unknown_63_ == 0
            && zone->previousZoneID_2_ != 0 && zoneEntry->isReturnToGrottoFloor_68_ == 0) {
            zoneEntry->hasPosition_7_ = 1;
            if (func_0201b5d8(zoneId)) {
                zoneEntry->position_10_.x = 0;
                zoneEntry->position_10_.y = 0;
                zoneEntry->position_10_.z = 0xc000;
                zoneEntry->position_10_.y = GetGroundHeight_02018fbc(zone, &zoneEntry->position_10_);
                zoneEntry->rotationY_1c_ = 0x323d;
            } else {
                Vector3i arrivalPosition;
                short arrivalFacing;

                __clear(&arrivalPosition, sizeof(arrivalPosition));
                arrivalPosition.x = centerX;
                arrivalPosition.z = centerZ;
                func_02024d94(subScreenDisplay, zoneId, &arrivalPosition);
                if (zone->upStairsOrientation_23e9_ == 0) {
                    arrivalPosition.z -= 0x1800;
                    arrivalFacing = 0x3243;
                } else if (zone->upStairsOrientation_23e9_ == 1) {
                    arrivalPosition.x += 0x1800;
                    arrivalFacing = 0x1921;
                } else if (zone->upStairsOrientation_23e9_ == 2) {
                    arrivalPosition.z += 0x1800;
                    arrivalFacing = 0;
                } else if (zone->upStairsOrientation_23e9_ == 3) {
                    arrivalPosition.x -= 0x1800;
                    arrivalFacing = 0x4b65;
                }
                arrivalPosition.y = GetGroundHeight_02018fbc(zone, &arrivalPosition);
                zoneEntry->rotationY_1c_ = arrivalFacing;
                zoneEntry->position_10_ = arrivalPosition;
            }
        }
    }
    _ZN15Struct_020134e023AppendZoneExit_0201e574ERKNS_17Struct_0201cb60_3E(zone->zoneFeatures_6c_, &zoneExit);

    if (!func_0201b5d8(zoneId)) {
        Struct_0201a600_6 downStairsTransform;
        Struct_0201a600_5* zoneEntry;

        tileX = activeGrotto->floorMap_1c8_.stairsDownX_12_;
        tileY = activeGrotto->floorMap_1c8_.stairsDownY_13_;
        srand(_ZNK17ActiveGrottoClass19GetActiveGrottoSeedEv(activeGrotto));
        zone->downStairsOrientation_23e8_ = _Z39GenerateGrottoObjectPositionOrientationPviiPiS0_PK24TileFeaturePlacementDatab(
            zone, tileX, tileY, &stairsX, &stairsZ, 0, true);
        centerX = stairsX;
        centerZ = stairsZ;
        downStairsTransform.position_24_.x = centerX;
        downStairsTransform.position_24_.z = centerZ;
        downStairsTransform.position_24_.y = 0;
        downStairsTransform.rotationAngle_30_ = 0;
        Mat3x3_WriteIdentity(&downStairsTransform.rotation_0_);
        adjacency = inline_0201a600(&activeGrotto->floorMap_1c8_, tileX, tileY);
        adjacencyBits = adjacency.adjacencyBits_0_;
        isListedAdjacency = 0;
        if (_ZNK17ActiveGrottoClass22GetActiveGrottoEnvironEv(activeGrotto) == 2) {
            for (int i = 0; i < 15; i++) {
                if (adjacencyBits == data_020e6e44[i]) {
                    isListedAdjacency = 1;
                    break;
                }
            }
        }
        if (isListedAdjacency) {
            downStairsTransform.position_24_.y = 0x666;
        }
        func_0201ae8c(&activeGrotto->floorMap_1c8_.downStairsTransform_48_, &downStairsTransform);

        zoneExit.corners_4_[0] = centerX + 0xc00;
        zoneExit.corners_4_[1] = 0x800 + 0x1800;
        zoneExit.corners_4_[2] = centerZ + 0xc00;
        zoneExit.corners_4_[3] = centerX - 0xc00;
        zoneExit.corners_4_[4] = 0x800 - 0x1800;
        zoneExit.corners_4_[5] = centerZ - 0xc00;
        zoneExit.center_58_[0] = centerX;
        zoneExit.center_58_[1] = 0x800;
        zoneExit.center_58_[2] = centerZ;

        if (floor == _ZNK17ActiveGrottoClass13GetFloorCountEv(activeGrotto)) {
            switch (grotto->activeEnviron_5_) {
            case 1:
                zoneExit.destinationZoneId_1c_ = 41101;
                break;
            case 2:
                zoneExit.destinationZoneId_1c_ = 41201;
                break;
            case 3:
                zoneExit.destinationZoneId_1c_ = 41301;
                break;
            case 4:
                zoneExit.destinationZoneId_1c_ = 41401;
                break;
            case 5:
                zoneExit.destinationZoneId_1c_ = 41501;
                break;
            default:
                zoneExit.destinationZoneId_1c_ = 41101;
                break;
            }
            zoneExit.destinationZoneId_1c_ += grotto->floorZoneSetIndex_8_;
        } else {
            zoneExit.destinationZoneId_1c_ = zoneId + 1;
        }

        zoneEntry = GetZoneEntry_0200fd0c(gameState);
        if (zoneId < zone->previousZoneID_2_ && zoneEntry->unknown_62_ == 0 && zoneEntry->unknown_63_ == 0
            && zone->previousZoneID_2_ != 0 && zoneEntry->isReturnToGrottoFloor_68_ == 0) {
            Vector3i arrivalPosition;
            short arrivalFacing;

            __clear(&arrivalPosition, sizeof(arrivalPosition));
            arrivalPosition.x = centerX;
            arrivalPosition.z = centerZ;
            func_02024d94(subScreenDisplay, zoneId, &arrivalPosition);
            if (zone->downStairsOrientation_23e8_ == 0) {
                arrivalPosition.z -= 0x1800;
                arrivalFacing = 0x3243;
            } else if (zone->downStairsOrientation_23e8_ == 1) {
                arrivalPosition.x += 0x1800;
                arrivalFacing = 0x1921;
            } else if (zone->downStairsOrientation_23e8_ == 2) {
                arrivalPosition.z += 0x1800;
                arrivalFacing = 0;
            } else if (zone->downStairsOrientation_23e8_ == 3) {
                arrivalPosition.x -= 0x1800;
                arrivalFacing = 0x4b65;
            }
            arrivalPosition.y = GetGroundHeight_02018fbc(zone, &arrivalPosition);
            zoneEntry->rotationY_1c_ = arrivalFacing;
            zoneEntry->position_10_ = arrivalPosition;
            zoneEntry->hasPosition_7_ = 1;
        }
        _ZN15Struct_020134e023AppendZoneExit_0201e574ERKNS_17Struct_0201cb60_3E(zone->zoneFeatures_6c_, &zoneExit);
    }
    return 1;
}

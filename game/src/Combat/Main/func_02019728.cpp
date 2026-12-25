#include <globaldefs.h>
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"

struct Struct_02019728 {
    unsigned char adjacencyBits_0_;
};

extern "C" {
void __clear(void* arg0, int arg1);
int sprintf(char* arg0, const char* arg1, ...);
}

extern const char gSolidWallGrottoTileName_020ef26f[];
extern const char gOppositeSideWallsGrottoTileName_020ef274[];
extern const char gAdjacentSidesAndOppositeCornerWallsGrottoTileName_020ef279[];
extern const char gFourCornerWallsGrottoTileName_020ef27e[];
extern const char gSideAndBothFarCornerWallsGrottoTileName_020ef283[];
extern const char gThreeSideWallsGrottoTileName_020ef288[];
extern const char gOneSideWallGrottoTileName_020ef28d[];
extern const char data_020ef292[];
extern const char gOneCornerWallGrottoTileName_020ef297[];
extern const char gOpenGrottoTileName_020ef29c[];
extern const char gDiagonalCornerWallsGrottoTileName_020ef2a1[];
extern const char gAdjacentCornerWallsGrottoTileName_020ef2a6[];
extern const char gSideAndLeftFarCornerWallsGrottoTileName_020ef2ab[];
extern const char gSideAndRightFarCornerWallsGrottoTileName_020ef2b0[];
extern const char gThreeCornerWallsGrottoTileName_020ef2b5[];

extern "C" void func_02019f6c(void* arg0, unsigned char* arg1, int arg2);

static inline Struct_02019728 inline_02019728(const FloorMap* arg0, int arg1, int arg2) {
    Struct_02019728 var0;
    var0.adjacencyBits_0_ = arg0->GetAdjacencyBits(arg1, arg2);
    return var0;
}

// USA: BuildGrottoTileMap_02019728
extern "C" ARM int BuildGrottoTileMap_02019728(Zone3D* zone, int floor, Struct_020134e0* zoneFeaturesOverride, TileFeaturePlacementData* featurePlacements, FloorMap* floorMapOverride)
{
    char tileName[8];
    Struct_020134e0* zoneFeatures = zoneFeaturesOverride ? zoneFeaturesOverride : ((Struct_020134e0*)zone->substruct_6c_);
    FloorMap* floorMap = floorMapOverride ? floorMapOverride : &zone->grotto_.floorMap_;
    int bmdjIndex;
    int row;

    __clear(tileName, 8);
    bmdjIndex = 0;

    for (row = 0; row < 16; row++) {
        int column;
        for (column = 0; column < 16; column++) {
            Struct_02019728 adjacency;
            Matrix3x3 rotation;
            GrottoTile_02013490* tile;
            TileFeaturePlacementData* featurePlacement;
            int rotationAngle;
            int quarterTurns;

            adjacency = inline_02019728(floorMap, column, row);
            tile = &((GrottoTile_02013490*)zone->grottoTileMapData_420_)[row * 16];
            tile = &tile[column];
            Mat3x3_WriteIdentity(&rotation);

            switch (adjacency.adjacencyBits_0_) {
            case 0xff:
                bmdjIndex = 0xc;
                sprintf(tileName, gSolidWallGrottoTileName_020ef26f);
                break;
            case 0xbb: case 0xee:
                bmdjIndex = 3;
                sprintf(tileName, gOppositeSideWallsGrottoTileName_020ef274);
                break;
            case 0xaf: case 0xbe: case 0xeb: case 0xfa:
                bmdjIndex = 2;
                sprintf(tileName, gAdjacentSidesAndOppositeCornerWallsGrottoTileName_020ef279);
                break;
            case 0xaa:
                bmdjIndex = 1;
                sprintf(tileName, gFourCornerWallsGrottoTileName_020ef27e);
                break;
            case 0xab: case 0xae: case 0xba: case 0xea:
                bmdjIndex = 0;
                sprintf(tileName, gSideAndBothFarCornerWallsGrottoTileName_020ef283);
                break;
            case 0xbf: case 0xef: case 0xfb: case 0xfe:
                bmdjIndex = 0xd;
                sprintf(tileName, gThreeSideWallsGrottoTileName_020ef288);
                break;
            case 0x0e: case 0x38: case 0x83: case 0xe0:
                bmdjIndex = 0xa;
                sprintf(tileName, gOneSideWallGrottoTileName_020ef28d);
                break;
            case 0x3e: case 0x8f: case 0xe3: case 0xf8:
                bmdjIndex = 9;
                sprintf(tileName, data_020ef292);
                break;
            case 0x02: case 0x08: case 0x20: case 0x80:
                bmdjIndex = 8;
                sprintf(tileName, gOneCornerWallGrottoTileName_020ef297);
                break;
            case 0x00:
                bmdjIndex = 7;
                sprintf(tileName, gOpenGrottoTileName_020ef29c);
                break;
            case 0x22: case 0x88:
                bmdjIndex = 6;
                sprintf(tileName, gDiagonalCornerWallsGrottoTileName_020ef2a1);
                break;
            case 0x0a: case 0x28: case 0x82: case 0xa0:
                bmdjIndex = 0x11;
                sprintf(tileName, gAdjacentCornerWallsGrottoTileName_020ef2a6);
                break;
            case 0x3a: case 0x8e: case 0xa3: case 0xe8:
                bmdjIndex = 0x10;
                sprintf(tileName, gSideAndLeftFarCornerWallsGrottoTileName_020ef2ab);
                break;
            case 0x2e: case 0x8b: case 0xb8: case 0xe2:
                bmdjIndex = 0xf;
                sprintf(tileName, gSideAndRightFarCornerWallsGrottoTileName_020ef2b0);
                break;
            case 0x2a: case 0x8a: case 0xa2: case 0xa8:
                bmdjIndex = 0xe;
                sprintf(tileName, gThreeCornerWallsGrottoTileName_020ef2b5);
                break;
            }

            if (featurePlacements == 0) {
                tile->pBMDJStruct_0_ = GetBMDJStructByIndex_020196fc(zone, bmdjIndex);
                featurePlacement = func_0201e434(zoneFeatures, tileName);
                if (featurePlacement != 0) {
                    func_02019f24(&tile->featurePlacement_4_, featurePlacement);
                }
            } else {
                featurePlacement = func_0201e434(zoneFeatures, tileName);
                if (featurePlacement != 0 && featurePlacements != 0) {
                    func_02019f24(&(featurePlacements + row * 16)[column], featurePlacement);
                }
            }

            rotationAngle = 0;
            quarterTurns = 0;
            switch (adjacency.adjacencyBits_0_) {
            case 0x02: case 0x82: case 0x83: case 0x88: case 0x8a: case 0x8e:
            case 0x8f: case 0xab: case 0xaf: case 0xe2: case 0xee: case 0xef:
                rotationAngle = 0x3243 >> 1;
                Mat3x3_WriteRotationY(&rotation, 0x1000, 0);
                quarterTurns = 1;
                break;
            case 0x08: case 0x0a: case 0x0e: case 0x2a: case 0x3a: case 0x3e:
            case 0x8b: case 0xae: case 0xbe: case 0xbf:
                rotationAngle = 0x3243;
                Mat3x3_WriteRotationY(&rotation, 0, -0x1000);
                quarterTurns = 2;
                break;
            case 0x20: case 0x28: case 0x2e: case 0x38: case 0xa8: case 0xba:
            case 0xe8: case 0xf8: case 0xfa: case 0xfe:
                rotationAngle = 0x4b65;
                Mat3x3_WriteRotationY(&rotation, -0x1000, 0);
                quarterTurns = 3;
                break;
            case 0xff:
                break;
            default:
                rotationAngle = 0;
                break;
            }

            if (featurePlacements == 0) {
                tile->rotationAngle_38_ = rotationAngle;
                func_02019f6c(zone, tile->featurePlacement_4_.directionBitmasks, quarterTurns);
                tile->position_3c_.x = (int)(4096.0f * (8.0f * (float)column));
                tile->position_3c_.y = 0;
                tile->position_3c_.z = (int)(4096.0f * (8.0f * (float)row));
                tile->rotation_14_ = rotation;
            } else {
                func_02019f6c(zone, (featurePlacements + row * 16)[column].directionBitmasks, quarterTurns);
            }
        }
    }
    return 1;
}

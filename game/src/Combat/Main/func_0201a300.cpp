#include <globaldefs.h>
#include "GameState/GameState.h"
#include "World/GrottoTileGraph.h"
#include "std_library_functions.h"

struct Struct_0201a300_5;
struct Struct_0201a300_6;
struct Struct_0201a300_7;
struct Struct_0201a300_8;
struct Struct_0201a300_9;
struct Struct_0201a300_10;
struct NodeGraph_0201a300_11;
struct Struct_0201a300_12;
struct Struct_020105a8;
extern "C" void func_020280f8(Struct_0201a300_5*);
extern "C" void ResetNodeGraph_020280b0(Struct_0201a300_5*);
extern "C" void func_020286fc(Struct_0201a300_6*, SafeAllocator*, int);
extern "C" void func_02028754(Struct_0201a300_7*, SafeAllocator*, int);
extern "C" void func_0202834c(Struct_0201a300_8*, SafeAllocator*, int);
extern "C" void func_02028378(Struct_0201a300_9*, Struct_0201a300_2*);
int GenerateGrottoObjectPositionOrientation(void*, int, int, int*, int*, const TileFeaturePlacementData*, bool);
extern "C" void func_02028170(Struct_0201a300_10*, Struct_0201a300_3*);
extern "C" Struct_0201a300_3* FindNodeGraphNode_020283c0(NodeGraph_0201a300_11*, int);
extern "C" void AddNodeGraphLink_020281d8(Struct_0201a300_12*, Struct_0201a300*);
extern "C" void func_02028214(Struct_01ff87a4*, SafeAllocator*);
extern "C" void func_020105a8(Struct_020105a8*, int*);

static inline unsigned int inline_0201a300(unsigned int arg0, unsigned int arg1) {
    SDK_ASSERT(arg0 < 16 && arg1 < 16);
    return arg0 + (arg1 << 4);
}

// USA: BuildGrottoNodeGraph_0201a300
extern "C" ARM int BuildGrottoNodeGraph_0201a300(Zone3D* zone, int floor, Struct_0201a300_4* activeZone, const TileFeaturePlacementData* featurePlacements, FloorMap* floorMapOverride) {
    GameState* gameState = GameState::GetInstance();
    if (!activeZone) return 1;
    srand(activeZone->zoneId_0_ % 20);
    unsigned char tiles[256];
    FloorMap* floorMap = floorMapOverride ? floorMapOverride : &zone->grotto_.floorMap_;
    memcpy(tiles, floorMap->pMapData, 256);
    int nodeCount = 0;
    int linkCount = 0;
    int row;
    int column;
    unsigned int previousRow;
    for (row = 1; row < 15; row++) {
        for (column = 1; column < 15; column++) {
            previousRow = row;
            previousRow -= 1;
            int countedTile = tiles[column + (row << 4)];
            if (countedTile == 1 || countedTile == 3) continue;
            int countedWestTile = tiles[column - 1 + (row << 4)];
            int countedNorthTile = tiles[column + (previousRow << 4)];
            if (countedWestTile != 1 && countedWestTile != 3) linkCount++;
            nodeCount++;
            if (countedNorthTile != 1 && countedNorthTile != 3) linkCount++;
        }
    }
    int remainingBytes = 0x1020 - ((nodeCount << 4) + (linkCount << 3));
    if (remainingBytes < 0) linkCount -= abs(remainingBytes / 8) + 1;
    func_020280f8((Struct_0201a300_5*)&activeZone->nodeGraph_18_);
    ResetNodeGraph_020280b0((Struct_0201a300_5*)&activeZone->nodeGraph_18_);
    func_020286fc((Struct_0201a300_6*)&activeZone->nodeGraph_18_, activeZone->pMonsterAllocator_10_, nodeCount);
    func_02028754((Struct_0201a300_7*)&activeZone->nodeGraph_18_, activeZone->pMonsterAllocator_10_, linkCount);
    func_0202834c((Struct_0201a300_8*)&activeZone->nodeGraph_18_, activeZone->pMonsterAllocator_10_, 1);
    Struct_0201a300_2 var12;
    var12.unknown_0_ = 0;
    var12.unknown_2_ = 0;
    func_02028378((Struct_0201a300_9*)&activeZone->nodeGraph_18_, &var12);
    for (int i = 1; i < 15; i++) {
        int northRow;
        int tileX = 1;
        for (; tileX < 15; tileX++) {
            northRow = i - 1;
            int tile = tiles[tileX + (i << 4)];
            int nodeId = tileX + (i << 4);
            if (tile == 1 || tile == 3) continue;
            Struct_0201a300 link;
            Struct_0201a300_3 node;
            int positionX;
            int positionZ;
            node.id_0_ = 0;
            node.areaMask_1_ = 0;
            node.linkCount_2_ = 0;
            node.pLinks_c_ = 0;
            node.flags_3_ = 0;
            GenerateGrottoObjectPositionOrientation(zone, tileX, i, &positionX, &positionZ, featurePlacements, false);
            node.positionY_6_ = 0;
            node.positionX_4_ = positionX >> 12;
            node.positionZ_8_ = positionZ >> 12;
            if (tile == 4) node.flags_3_ |= 2;
            node.id_0_ = nodeId;
            func_02028170((Struct_0201a300_10*)&activeZone->nodeGraph_18_, &node);
            int westNodeId = tileX - 1 + (i << 4);
            int westTile = tiles[westNodeId];
            int northNodeId = tileX + (northRow << 4);
            int northTile = tiles[northNodeId];
            if (westTile != 1 && westTile != 3) {
                link.pSecondNode_4_ = 0;
                link.pFirstNode_0_ = 0;
                link.pFirstNode_0_ = FindNodeGraphNode_020283c0((NodeGraph_0201a300_11*)&activeZone->nodeGraph_18_, inline_0201a300(tileX, i));
                link.pSecondNode_4_ = FindNodeGraphNode_020283c0((NodeGraph_0201a300_11*)&activeZone->nodeGraph_18_, westNodeId);
                AddNodeGraphLink_020281d8((Struct_0201a300_12*)&activeZone->nodeGraph_18_, &link);
            }
            if (northTile != 1 && northTile != 3) {
                link.pSecondNode_4_ = 0;
                link.pFirstNode_0_ = 0;
                link.pFirstNode_0_ = FindNodeGraphNode_020283c0((NodeGraph_0201a300_11*)&activeZone->nodeGraph_18_, nodeId);
                link.pSecondNode_4_ = FindNodeGraphNode_020283c0((NodeGraph_0201a300_11*)&activeZone->nodeGraph_18_, northNodeId);
                AddNodeGraphLink_020281d8((Struct_0201a300_12*)&activeZone->nodeGraph_18_, &link);
            }
        }
    }
    func_02028214(&activeZone->nodeGraph_18_, activeZone->pMonsterAllocator_10_);
    int elapsedSeconds;
    func_020105a8((Struct_020105a8*)gameState, &elapsedSeconds);
    srand(elapsedSeconds);
    return 1;
}

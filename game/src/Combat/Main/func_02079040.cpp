#include <globaldefs.h>
#include "World/Object3D.h"
#if defined(jpn)
enum { Enum_02079040_24 = 0x14 };
#else
enum { Enum_02079040_24 = 0x18 };
#endif

struct ActiveZone_020fdd44;
extern "C" struct ActiveZone_020fdd44* GetActiveZones_02027ca4(void);

struct Struct_02039df4;

extern "C" struct ActiveZone_020fdd44* FindActiveZone_02028bd0(struct ActiveZone_020fdd44* zones, int zoneId);

extern "C" int func_02028638(void* arg0, void* arg1);

struct NodeGraph_020283fc;
extern "C" int FindNodeGraphNodeIndex_020283fc(struct NodeGraph_020283fc* graph, int nodeId);

struct Struct_02076df4 {
    char unknown_0_[0x44];
    char unknown_44_[0xb8 - 0x44];
    unsigned short nodeIndex_b8_;
};

// USA: FindFieldMonsterNearestNodeId_02079040
extern "C" ARM unsigned short FindFieldMonsterNearestNodeId_02079040(struct Struct_02076df4* monster, unsigned char* isNodeOccupied) {
    struct ActiveZone_020fdd44* zones;
    struct ActiveZone_020fdd44* activeZone;
    unsigned short zoneId;
    int nodeId;
    int nodeIndex;
    *isNodeOccupied = 0;
    zones = GetActiveZones_02027ca4();
    zoneId = ((Object3D*)((struct Struct_02039df4*)monster))->GetField06();
    activeZone = FindActiveZone_02028bd0(zones, zoneId);
    if (activeZone == NULL) {
        return 0;
    }
    nodeId = func_02028638((char*)activeZone + Enum_02079040_24, (char*)monster + 0x44);
    nodeIndex = FindNodeGraphNodeIndex_020283fc((struct NodeGraph_020283fc*)((char*)activeZone + Enum_02079040_24), nodeId);
    if (nodeIndex != -1) {
        monster->nodeIndex_b8_ = nodeIndex;
    }
    return (unsigned short)nodeId;
}

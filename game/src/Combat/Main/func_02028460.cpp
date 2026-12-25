#include <globaldefs.h>

struct Position_02028460_3 { int x_0_; int y_4_; int z_8_; };
extern "C" int Vector3fix_Distance(struct Position_02028460_3* arg0, struct Position_02028460_3* arg1);

struct NodeGraphNode_02028460 {
    unsigned char unknown_0_;
    unsigned char unknown_1_[3];
    short positionX_4_;
    short positionY_6_;
    short positionZ_8_;
    unsigned char unknown_a_[6];
};

struct NodeGraph_02028460_2 {
    unsigned char unknown_0_[2];
    unsigned char nodeCount_2_;
    unsigned char unknown_3_[1];
    struct NodeGraphNode_02028460* pNodes_4_;
};

// USA: FindNearestNodeGraphNodeIndex_02028460
extern "C" ARM int FindNearestNodeGraphNodeIndex_02028460(struct NodeGraph_02028460_2* graph, struct Position_02028460_3* position) {
    if (graph->nodeCount_2_ == 0) return 0;

    struct NodeGraphNode_02028460* nodes = graph->pNodes_4_;
    struct Position_02028460_3 firstNodePosition;
    firstNodePosition.x_0_ = (int)nodes[0].positionX_4_ << 12;
    firstNodePosition.y_4_ = (int)nodes[0].positionY_6_ << 12;
    firstNodePosition.z_8_ = (int)nodes[0].positionZ_8_ << 12;
    int nearestIndex = 0;
    int nearestDistance = Vector3fix_Distance(position, &firstNodePosition);

    for (int i = 1; i < graph->nodeCount_2_; i++) {
        struct Position_02028460_3 nodePosition;
        nodePosition.x_0_ = (int)nodes[i].positionX_4_ << 12;
        nodePosition.y_4_ = (int)nodes[i].positionY_6_ << 12;
        nodePosition.z_8_ = (int)nodes[i].positionZ_8_ << 12;
        int distance = Vector3fix_Distance(position, &nodePosition);
        if (distance < nearestDistance) {
            nearestIndex = i;
            nearestDistance = distance;
        }
    }
    return nearestIndex;
}

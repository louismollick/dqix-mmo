#include <globaldefs.h>

struct NodeGraphNode_020283fc_2 {
    unsigned char id_0_;
    unsigned char unknown_1_[0xF];
};

struct NodeGraph_020283fc {
    unsigned char unknown_0_[2];
    unsigned char nodeCount_2_;
    unsigned char unknown_3_;
    struct NodeGraphNode_020283fc_2* pNodes_4_;
};

// USA: FindNodeGraphNodeIndex_020283fc
extern "C" ARM int FindNodeGraphNodeIndex_020283fc(struct NodeGraph_020283fc* graph, int nodeId) {
    int i;
    for (i = 0; i < graph->nodeCount_2_; i++) {
        if (nodeId == graph->pNodes_4_[i].id_0_) {
            return i;
        }
    }
    return -1;
}

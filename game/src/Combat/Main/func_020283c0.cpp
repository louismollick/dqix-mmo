#include <globaldefs.h>

struct NodeGraphNode_020283c0 {
    unsigned char id_0_;
    unsigned char unknown_1_[0xF];
};

struct NodeGraph_0201a300_11 {
    unsigned char unknown_0_[2];
    unsigned char nodeCount_2_;
    unsigned char unknown_3_;
    struct NodeGraphNode_020283c0* pNodes_4_;
};

// USA: FindNodeGraphNode_020283c0
extern "C" ARM struct NodeGraphNode_020283c0* FindNodeGraphNode_020283c0(struct NodeGraph_0201a300_11* graph, int nodeId) {
    int i;
    for (i = 0; i < graph->nodeCount_2_; i++) {
        struct NodeGraphNode_020283c0* nodes = graph->pNodes_4_;
        if (nodeId == nodes[i].id_0_) {
            return &nodes[i];
        }
    }
    return NULL;
}

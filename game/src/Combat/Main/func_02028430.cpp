#include <globaldefs.h>

struct Struct_02028430_2 {
    unsigned char unknown_0_;
    unsigned char unknown_1_[0xF];
};

struct Struct_02028430 {
    unsigned char unknown_0_[2];
    unsigned char nodeCount_2_;
    unsigned char unknown_3_;
    struct Struct_02028430_2* pNodes_4_;
};

// USA: GetNodeGraphNodeByIndex_02028430
extern "C" ARM struct Struct_02028430_2* GetNodeGraphNodeByIndex_02028430(struct Struct_02028430* graph, int nodeIndex) {
    struct Struct_02028430_2* nodes;
    if (nodeIndex < 0 || graph->nodeCount_2_ <= nodeIndex) {
        return NULL;
    }
    nodes = graph->pNodes_4_;
    if (nodes != NULL) {
        return &nodes[nodeIndex];
    }
    return NULL;
}

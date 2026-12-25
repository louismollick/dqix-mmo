#include <globaldefs.h>

struct Struct_0201a300 {
    int pFirstNode_0_;
    int pSecondNode_4_;
};

struct Struct_0201a300_12 {
    unsigned char unknown_0_;
    unsigned char linkCapacity_1_;
    unsigned char unknown_2_;
    unsigned char linkCount_3_;
    int unknown_4_;
    struct Struct_0201a300* pLinks_8_;
};

// USA: AddNodeGraphLink_020281d8
extern "C" ARM void AddNodeGraphLink_020281d8(struct Struct_0201a300_12* graph, struct Struct_0201a300* link) {
    struct Struct_0201a300* addedLink;
    if (graph->linkCapacity_1_ <= graph->linkCount_3_) {
        return;
    }
    addedLink = &graph->pLinks_8_[graph->linkCount_3_];
    addedLink->pFirstNode_0_ = link->pFirstNode_0_;
    addedLink->pSecondNode_4_ = link->pSecondNode_4_;
    graph->linkCount_3_++;
}

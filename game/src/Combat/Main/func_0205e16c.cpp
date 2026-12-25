#include <globaldefs.h>

struct Struct_0202c7bc_2 {
    int pHead_0_;
    int pTail_4_;
    int nodeCount_8_;
};

// USA: ResetPacketNodeList_0205e16c
extern "C" ARM void ResetPacketNodeList_0205e16c(struct Struct_0202c7bc_2* list) {
    list->pHead_0_ = 0;
    list->pTail_4_ = 0;
    list->nodeCount_8_ = 0;
}

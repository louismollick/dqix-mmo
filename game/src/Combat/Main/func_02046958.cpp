#include <globaldefs.h>

struct Struct_02046958 {
    void* pHead_0_;
    void* pTail_4_;
};

// USA: ResetQueue_02046958
extern "C" ARM void ResetQueue_02046958(struct Struct_02046958* queue) {
    queue->pHead_0_ = NULL;
    queue->pTail_4_ = NULL;
}

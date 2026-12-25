#include <globaldefs.h>

struct HeapNode_ov011_02184324 { char unknown_0_[0x18]; HeapNode_ov011_02184324* pNextSibling_18_; };

// USA: AppendHeapSibling_ov011_02184324
extern "C" ARM void* AppendHeapSibling_ov011_02184324(HeapNode_ov011_02184324* heap, HeapNode_ov011_02184324* sibling) {
    if (heap->pNextSibling_18_ != 0) {
        HeapNode_ov011_02184324* lastSibling = heap->pNextSibling_18_;
        while (lastSibling->pNextSibling_18_ != 0) {
            lastSibling = lastSibling->pNextSibling_18_;
        }
        lastSibling->pNextSibling_18_ = sibling;
        return 0;
    } else {
        heap->pNextSibling_18_ = sibling;
        return heap;
    }
}

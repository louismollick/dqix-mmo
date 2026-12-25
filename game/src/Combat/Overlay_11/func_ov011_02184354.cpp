#include <globaldefs.h>

extern "C" int AppendHeapSibling_ov011_02184324(int, int);

struct HeapNode_ov011_02184354 { char unknown_0_[0x1c]; int pFirstChild_1c_; };

// USA: AddHeapChild_ov011_02184354
extern "C" ARM int AddHeapChild_ov011_02184354(HeapNode_ov011_02184354* heap, int child) {
    int firstChild = heap->pFirstChild_1c_;
    if (firstChild == 0) {
        heap->pFirstChild_1c_ = child;
        return (int)heap;
    }
    return AppendHeapSibling_ov011_02184324(firstChild, child);
}

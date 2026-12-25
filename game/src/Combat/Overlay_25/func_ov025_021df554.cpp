#include <globaldefs.h>

// USA: ResetSortedListNode_ov025_021df554
extern "C" ARM void ResetSortedListNode_ov025_021df554(void* node) {
    *(int*)((char*)node + 0x0) = 0;
    *(int*)((char*)node + 0x4) = 0;
    *(int*)((char*)node + 0x8) = 0;
}

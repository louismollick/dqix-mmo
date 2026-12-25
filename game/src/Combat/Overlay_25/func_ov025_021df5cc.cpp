#include <globaldefs.h>

struct Struct_ov025_021def64 {
    char unknown_0_[8];
    struct Struct_ov025_021def64* pNext_8_;
};

// USA: FindSortedListTail_ov025_021df5cc
extern "C" ARM struct Struct_ov025_021def64* FindSortedListTail_ov025_021df5cc(struct Struct_ov025_021def64* node) {
    struct Struct_ov025_021def64* next;
    while ((next = node->pNext_8_) != NULL) {
        node = next;
    }
    return node;
}

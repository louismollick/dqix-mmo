#include <globaldefs.h>

extern "C" void* FindLayoutGroupFirstElement_ov023_021e2418(void* layout, int groupId);

struct Struct_ov023_021e23d0 {
    char unknown_0_[3];
    unsigned char fontSize_3_0_ : 4;
    unsigned char colorIndex_3_4_ : 4;
    char unknown_4_[0xc - 4];
    int content_c_;
};

// USA: SetLayoutGroupText_ov023_021e23d0
extern "C" ARM void SetLayoutGroupText_ov023_021e23d0(void* layout, int groupId, int text, unsigned char fontSize, unsigned char colorIndex) {
    struct Struct_ov023_021e23d0* element = (struct Struct_ov023_021e23d0*)FindLayoutGroupFirstElement_ov023_021e2418(layout, groupId);
    if (element == NULL) return;
    element->content_c_ = text;
    element->fontSize_3_0_ = fontSize;
    element->colorIndex_3_4_ = colorIndex;
}

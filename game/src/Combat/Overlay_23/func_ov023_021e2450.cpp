#include <globaldefs.h>

struct Struct_ov023_021e2450 { short id_0_; char unknown_2_[18]; };

// USA: FindLayoutElement_ov023_021e2450
extern "C" ARM void* FindLayoutElement_ov023_021e2450(void* layout, int elementId) {
    struct Struct_ov023_021e2450* elements = *(struct Struct_ov023_021e2450**)((char*)layout + 0xc);
    unsigned short elementCount;
    unsigned short i;
    if (elements == NULL) return NULL;
    elementCount = *(unsigned short*)((char*)layout + 0x16);
    if (elementCount == 0) return NULL;
    for (i = 0; i < elementCount; i++) {
        short id = elements[i].id_0_;
        if (id == elementId) return &elements[i];
    }
    return NULL;
}

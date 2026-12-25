#include <globaldefs.h>

struct Struct_ov023_021e257c_3;

struct Struct_ov023_021e2868 {
    char unknown_0_[8];
    int pGroups_8_;
    int pElements_c_;
    char unknown_10_[4];
    unsigned short groupCount_14_;
    unsigned short elementCount_16_;
};

extern "C" ARM void* FindLayoutElement_ov023_021e2450(void* layout, int elementId);
extern "C" ARM void* FindLayoutElementGroup_ov023_021e27f8(struct Struct_ov023_021e257c_3* layout, int elementId);
extern "C" void AddLayoutGroupOrigin_ov023_021e2acc(void* layout, int groupId, short* x, short* y);

// USA: GetLayoutElementPosition_ov023_021e2b5c
extern "C" ARM void GetLayoutElementPosition_ov023_021e2b5c(struct Struct_ov023_021e2868* layout, int elementId, short* x, short* y) {
    if (layout->pGroups_8_ == 0 || layout->groupCount_14_ == 0 || layout->pElements_c_ == 0 || layout->elementCount_16_ == 0) return;
    void* element = FindLayoutElement_ov023_021e2450(layout, elementId);
    if (!element) return;
    *x = *(short*)((char*)element + 4);
    *y = *(short*)((char*)element + 6);
    void* group = FindLayoutElementGroup_ov023_021e27f8((struct Struct_ov023_021e257c_3*)layout, elementId);
    if (!group) return;
    short groupId = *(short*)group;
    AddLayoutGroupOrigin_ov023_021e2acc(layout, groupId, x, y);
}

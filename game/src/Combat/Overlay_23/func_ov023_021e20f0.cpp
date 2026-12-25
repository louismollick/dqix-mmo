#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"


extern unsigned char gLayoutFileSignature_ov023_021fdc90;

struct LayoutFile_ov023_021e20f0_4 {
    char unknown_0_[4];
    int groupsOffset_4_;
    char unknown_8_[0xc - 0x8];
    int elementsOffset_c_;
    char unknown_10_[0x14 - 0x10];
    int elementIdsOffset_14_;
    int groupCount_18_;
};

struct Layout_ov023_021e20f0_5 {
    char unknown_0_[8];
    void* pGroups_8_;   // 0x8
    void* pElements_c_;   // 0xc
    char unknown_10_[0x14 - 0x10];
    unsigned short groupCount_14_; // 0x14
    unsigned short elementCount_16_;    // 0x16
};

struct Struct_ov023_021e20f0_6 {
    char unknown_0_[4];
    int elementIdsOffset_4_;
    short x_8_;
    short y_a_;
    char unknown_c_[0xe - 0xc];
    unsigned short elementCount_e_;
    unsigned short id_10_;
    unsigned short parentId_12_;
    unsigned short firstChildId_14_;
    unsigned short prevSiblingId_16_;
    unsigned short nextSiblingId_18_;
};

struct LayoutGroup_ov023_021e20f0_7 {
    signed short id_0_;
    unsigned short elementCount_2_;
    void* pElementIds_4_;
    signed short x_8_;
    signed short y_a_;
    signed short parentId_c_;
    signed short firstChildId_e_;
    signed short prevSiblingId_10_;
    signed short nextSiblingId_12_;
    unsigned short unknown_14_;
    unsigned char flags_16_;
    unsigned char unknown_17_;
};

struct Struct_ov023_021e20f0 {
    int type_0_;
    short x_4_;
    short y_6_;
    signed short id_8_;
    char unknown_a_[0x10 - 0xa];
    unsigned short width_10_;
    unsigned short height_12_;
};

struct Struct_ov023_021e20f0_2 { unsigned char unknown_0_0_ : 4; unsigned char unknown_0_4_ : 4; };

struct LayoutElement_ov023_021e20f0_3 {
    short id_0_;
    unsigned char type_2_;
    unsigned char textFormat_3_;
    signed short x_4_;
    signed short y_6_;
    signed short width_8_;
    signed short height_a_;
    int content_c_;
    unsigned char numberFormat_10_;
};

// USA: LoadLayout_ov023_021e20f0
extern "C" ARM int LoadLayout_ov023_021e20f0(struct Layout_ov023_021e20f0_5* layout, SafeAllocator* allocator,
        struct LayoutFile_ov023_021e20f0_4* fileData, void* fileSize) {
    short invalidId = -1;
    if (allocator == 0) return 1;
    if (fileData == 0) return 1;
    if (fileSize == 0) return 1;

    if (memcmp((unsigned char*)((char*)fileData + 8), &gLayoutFileSignature_ov023_021fdc90, 3) != 0) {
        return 1;
    }

    fileData->elementsOffset_c_ = (int)((char*)fileData + fileData->elementsOffset_c_);
    fileData->elementIdsOffset_14_ = (int)((char*)fileData + fileData->elementIdsOffset_14_);
    layout->groupCount_14_ = 0;
    layout->elementCount_16_ = 0;
    layout->groupCount_14_ = fileData->groupCount_18_;
    layout->pGroups_8_ = allocator->Allocate(layout->groupCount_14_ * 0x18);
    struct Struct_ov023_021e20f0_6* fileGroups = (struct Struct_ov023_021e20f0_6*)((char*)fileData + fileData->groupsOffset_4_);
    unsigned short groupCount = layout->groupCount_14_;

    unsigned short groupIndex;
    for (groupIndex = 0; groupIndex < groupCount; groupIndex++) {
        struct Struct_ov023_021e20f0_6* fileGroup = (struct Struct_ov023_021e20f0_6*)((char*)fileGroups + groupIndex * 0x1c);
        struct LayoutGroup_ov023_021e20f0_7* group = (struct LayoutGroup_ov023_021e20f0_7*)((char*)layout->pGroups_8_ + groupIndex * 0x18);

        group->id_0_ = invalidId;
        group->elementCount_2_ = 0;
        group->pElementIds_4_ = 0;
        group->y_a_ = 0;
        group->x_8_ = group->y_a_;
        group->parentId_c_ = invalidId;
        group->firstChildId_e_ = invalidId;
        group->prevSiblingId_10_ = invalidId;
        group->nextSiblingId_12_ = invalidId;
        group->unknown_14_ = 0;
        group->flags_16_ = 3;
        group->unknown_17_ = 0xff;

        group->x_8_ = fileGroup->x_8_;
        group->y_a_ = fileGroup->y_a_;
        group->elementCount_2_ = fileGroup->elementCount_e_;
        group->pElementIds_4_ = allocator->Allocate(fileGroup->elementCount_e_ * 2);
        char* fileElementIds = (char*)fileData->elementIdsOffset_14_ + fileGroup->elementIdsOffset_4_;
        if (fileElementIds != 0) {
            memcpy(group->pElementIds_4_, fileElementIds, fileGroup->elementCount_e_ * 2);
        }
        group->id_0_ = fileGroup->id_10_;
        group->parentId_c_ = fileGroup->parentId_12_;
        group->firstChildId_e_ = fileGroup->firstChildId_14_;
        group->prevSiblingId_10_ = fileGroup->prevSiblingId_16_;
        group->nextSiblingId_12_ = fileGroup->nextSiblingId_18_;
        layout->elementCount_16_ = layout->elementCount_16_ + group->elementCount_2_;
    }

    layout->pElements_c_ = allocator->Allocate(layout->elementCount_16_ * 0x14);
    struct Struct_ov023_021e20f0* fileElements = (struct Struct_ov023_021e20f0*)fileData->elementsOffset_c_;

    unsigned short elementIndex;
    for (elementIndex = 0; elementIndex < layout->elementCount_16_; elementIndex++) {
        struct Struct_ov023_021e20f0* fileElement = (struct Struct_ov023_021e20f0*)((char*)fileElements + elementIndex * 0x28);
        struct LayoutElement_ov023_021e20f0_3* element = (struct LayoutElement_ov023_021e20f0_3*)((char*)layout->pElements_c_ + elementIndex * 0x14);

        element->id_0_ = -1;
        element->type_2_ = 0;
        struct Struct_ov023_021e20f0_2* textFormat = (struct Struct_ov023_021e20f0_2*)&element->textFormat_3_;
        textFormat->unknown_0_0_ = 0xa;
        textFormat->unknown_0_4_ = 0xf;
        element->y_6_ = 0;
        element->x_4_ = element->y_6_;
        element->height_a_ = 0;
        element->width_8_ = element->height_a_;
        element->content_c_ = 0;
        element->numberFormat_10_ = 0;

        element->x_4_ = fileElement->x_4_;
        element->y_6_ = fileElement->y_6_;
        element->id_0_ = fileElement->id_8_;

        switch (fileElement->type_0_) {
        case 0:
            element->type_2_ = 2;
            element->width_8_ = *(unsigned short*)((char*)fileElement + 0xc);
            element->height_a_ = *(unsigned short*)((char*)fileElement + 0xe);
            break;
        case 1:
            element->type_2_ = 1;
            element->width_8_ = *(unsigned short*)((char*)fileElement + 0xc);
            element->height_a_ = *(unsigned short*)((char*)fileElement + 0xe);
            break;
        case 3:
            if (*(int*)((char*)fileElement + 0xc) == 0) {
                element->width_8_ = fileElement->width_10_;
                element->height_a_ = fileElement->height_12_;
            }
            break;
        case 2:
        default:
            break;
        }
    }

    return 0;
}

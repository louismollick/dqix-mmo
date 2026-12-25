#include <globaldefs.h>

struct Struct_ov023_021e2acc {
    short id_0_;
    char unknown_2_[6];
    short x_8_;
    short y_a_;
    short parentId_c_;
    char unknown_e_[2];
    short prevSiblingId_10_;
};

extern "C" Struct_ov023_021e2acc* FindLayoutGroup_ov023_021db4e4(void* layout, short groupId);
extern "C" Struct_ov023_021e2acc* AddLayoutGroupOrigin_ov023_021e2acc(void* layout, int groupId, short* x, short* y);

// USA: AddLayoutGroupOrigin_ov023_021e2acc
extern "C" ARM Struct_ov023_021e2acc* AddLayoutGroupOrigin_ov023_021e2acc(void* layout, int groupId, short* x, short* y) {
    Struct_ov023_021e2acc* group = FindLayoutGroup_ov023_021db4e4(layout, groupId);
    *x = *x + group->x_8_;
    *y = *y + group->y_a_;
    while (group != NULL) {
        if (group->prevSiblingId_10_ > 0) {
            group = FindLayoutGroup_ov023_021db4e4(layout, group->prevSiblingId_10_);
            continue;
        }
        if (group->parentId_c_ < 0) {
            return group;
        }
        group = FindLayoutGroup_ov023_021db4e4(layout, group->parentId_c_);
        if (group == NULL) return group;
        return AddLayoutGroupOrigin_ov023_021e2acc(layout, group->id_0_, x, y);
    }
    return group;
}

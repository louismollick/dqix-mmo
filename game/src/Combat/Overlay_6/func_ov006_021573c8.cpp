#include <globaldefs.h>

struct Struct_ov006_021573c8 {
    short unknown_0_;
    char unknown_2_[0x16 - 0x2];
    unsigned char flags_16_;
    char unknown_17_[0x18 - 0x17];
};

extern "C" struct Struct_ov006_021573c8* FindLayoutGroup_ov006_02157368(void* layout, int id);

// USA: ShowIngredientListLayoutGroup_ov006_021573c8
extern "C" ARM void ShowIngredientListLayoutGroup_ov006_021573c8(void* layout) {
    struct Struct_ov006_021573c8* group;
    group = FindLayoutGroup_ov006_02157368(layout, 0x50);
    if (group != NULL) {
        group->flags_16_ &= ~0x1;
    }
    group = FindLayoutGroup_ov006_02157368(layout, 0x4f);
    if (group != NULL) {
        group->flags_16_ &= ~0x1;
    }
    group = FindLayoutGroup_ov006_02157368(layout, 0xe);
    if (group != NULL) {
        group->flags_16_ &= ~0x1;
    }
    group = FindLayoutGroup_ov006_02157368(layout, 0xf);
    if (group != NULL) {
        group->flags_16_ &= ~0x1;
    }
    group = FindLayoutGroup_ov006_02157368(layout, 0x15);
    if (group != NULL) {
        group->flags_16_ |= 0x1;
    }
}

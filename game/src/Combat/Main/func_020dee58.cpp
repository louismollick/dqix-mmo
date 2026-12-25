#include <globaldefs.h>

struct Struct_020ee798 {
    short key_0_;
    short icon_2_;
};

extern struct Struct_020ee798 gItemCategoryIconTable_020ee798[];
extern struct Struct_020ee798 gItemSubcategoryIconTable_020ee7c8[];

struct Struct_020dee58 {
    unsigned char unknown_0_[8];
    unsigned int category_8_0_ : 4;
    unsigned int subcategory_8_4_ : 5;
    unsigned int unknown_9_1_ : 23;
};

// USA: GetItemIconIndex_020dee58
extern "C" ARM short GetItemIconIndex_020dee58(struct Struct_020dee58* item) {
    struct Struct_020ee798* iconTable;
    short key;
    if (item == NULL) {
        return 0x13;
    }
    key = item->subcategory_8_4_;
    iconTable = gItemSubcategoryIconTable_020ee7c8;
    if (item->category_8_0_ != 0) {
        key = item->category_8_0_;
        iconTable = gItemCategoryIconTable_020ee798;
    }
    while (iconTable->key_0_ >= 0) {
        if (iconTable->key_0_ == key) {
            return iconTable->icon_2_;
        }
        iconTable++;
    }
    return 0x13;
}

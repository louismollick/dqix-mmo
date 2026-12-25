#include <globaldefs.h>

struct Struct_02089b90_2 {
    unsigned short itemIds_0_[10];
};

struct Struct_02089b90_3 {
    unsigned char levels_0_[13];
};

struct Struct_02089b90_4 {
    signed char id_0_;
    int pName_4_;
    unsigned char gender_8_;
    short unknown_a_;
    int unknown_c_;
    unsigned char skinColor_10_;
    unsigned char hairColor_11_;
    unsigned char eyeColor_12_;
    int unknown_14_;
    int unknown_18_;
    struct Struct_02089b90_2 equipmentItemIds_1c_;
    struct Struct_02089b90_3 levels_30_;
    unsigned char vocation_3d_;
    unsigned char color_3e_;
    unsigned char specialPresetNumber_3f_;
};

struct Struct_02089b90_5 {
    struct Struct_02089b90_4* pEntries_0_;
    short count_4_;
    short capacity_6_;
};

// USA: AppendPresetEntry_02089edc
extern "C" ARM void AppendPresetEntry_02089edc(struct Struct_02089b90_5* table, struct Struct_02089b90_4* entry) {
    struct Struct_02089b90_4* slot;
    short count;
    if (table->pEntries_0_ == 0) {
        return;
    }
    count = table->count_4_;
    if (table->capacity_6_ <= count) {
        return;
    }
    slot = &table->pEntries_0_[count];
    slot->id_0_ = entry->id_0_;
    slot->pName_4_ = entry->pName_4_;
    slot->gender_8_ = entry->gender_8_;
    slot->unknown_a_ = entry->unknown_a_;
    slot->unknown_c_ = entry->unknown_c_;
    slot->skinColor_10_ = entry->skinColor_10_;
    slot->hairColor_11_ = entry->hairColor_11_;
    slot->eyeColor_12_ = entry->eyeColor_12_;
    slot->unknown_14_ = entry->unknown_14_;
    slot->unknown_18_ = entry->unknown_18_;
    slot->equipmentItemIds_1c_ = entry->equipmentItemIds_1c_;
    slot->levels_30_ = entry->levels_30_;
    slot->vocation_3d_ = entry->vocation_3d_;
    slot->color_3e_ = entry->color_3e_;
    slot->specialPresetNumber_3f_ = entry->specialPresetNumber_3f_;
    table->count_4_ = table->count_4_ + 1;
}

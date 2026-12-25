#include <globaldefs.h>

struct Struct_ov004_021537e0 {
    unsigned char unknown_0_[2];
    short subcategory_2_;
    unsigned char unknown_4_;
    unsigned char collectedCount_5_;
};

extern Struct_ov004_021537e0* gWardrobeCompletion_ov004_021707c0;

// USA: CountCollectedWeapons_ov004_021537e0
extern "C" ARM int CountCollectedWeapons_ov004_021537e0() {
    short collectedCount = 0;
    short subcategory = 0;
    Struct_ov004_021537e0* entry;
    Struct_ov004_021537e0* categoryEntries;
    while (subcategory <= 0xb) {
        unsigned char i = 0;
        categoryEntries = gWardrobeCompletion_ov004_021707c0;
        while (i < 20) {
            entry = &categoryEntries[i];
            if (entry->subcategory_2_ == subcategory) goto found;
            i = (unsigned char)(i + 1);
        }
        entry = 0;
found:
        if (entry) collectedCount = (short)(collectedCount + entry->collectedCount_5_);
        subcategory = (short)(subcategory + 1);
    }
    return collectedCount;
}

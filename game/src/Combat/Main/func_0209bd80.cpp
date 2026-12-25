#include <globaldefs.h>

struct Struct_0209bd80 { char unknown_0_[0x20]; };
struct Struct_02073ec4 { struct Struct_0209bd80 groups_0_[6]; int groupCount_c0_; };

// USA: GetFieldEncounterGroupByIndex_0209bd80
extern "C" ARM struct Struct_0209bd80* GetFieldEncounterGroupByIndex_0209bd80(struct Struct_02073ec4 *groups, int index) {
    if (groups->groupCount_c0_ <= index) return NULL;
    return &groups->groups_0_[index];
}

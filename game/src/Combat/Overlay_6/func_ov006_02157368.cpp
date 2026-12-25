#include <globaldefs.h>

struct Struct_ov006_02157368_2 {
    short id_0_;
    char unknown_2_[0x18 - 2];
};

struct Struct_ov006_02157368 {
    char unknown_0_[8];
    struct Struct_ov006_02157368_2* pGroups_8_;
    char unknown_c_[0x14 - 0xc];
    unsigned short groupCount_14_;
};

// USA: FindLayoutGroup_ov006_02157368
extern "C" ARM struct Struct_ov006_02157368_2* FindLayoutGroup_ov006_02157368(struct Struct_ov006_02157368* layout, int id) {
    struct Struct_ov006_02157368_2* groups = layout->pGroups_8_;
    if (groups == 0) {
        return 0;
    }
    unsigned short groupCount = layout->groupCount_14_;
    if (groupCount == 0) {
        return 0;
    }
    for (unsigned short i = 0; i < groupCount; i++) {
        struct Struct_ov006_02157368_2* group = &groups[i];
        if (group->id_0_ == id) {
            return group;
        }
    }
    return 0;
}

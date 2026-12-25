#include <globaldefs.h>

struct FieldEncounterGroup_02073ec4_3 {
    unsigned short groupId_0_;
    unsigned char unknown_2_[0x1e];
};

struct FieldEncounterGroupList_02073ec4_2 {
    struct FieldEncounterGroup_02073ec4_3 unknown_0_[6];
    int groupCount_c0_;
};

// USA: FindFieldEncounterGroup_0209bd94
extern "C" ARM struct FieldEncounterGroup_02073ec4_3* FindFieldEncounterGroup_0209bd94(struct FieldEncounterGroupList_02073ec4_2* groups, int groupId) {
    int i;
    for (i = 0; i < groups->groupCount_c0_; i++) {
        if (groupId == groups->unknown_0_[i].groupId_0_) {
            return &groups->unknown_0_[i];
        }
    }
    return NULL;
}

#include <globaldefs.h>

struct FieldEncounterGroupList_02073ec4_2;
struct Struct_0209be28 {
    unsigned short unknown_0_;
    unsigned short unknown_2_;
    int settings_4_;
    unsigned char unknown_8_[0x18];
};
extern "C" struct Struct_0209be28* FindFieldEncounterGroup_0209bd94(struct FieldEncounterGroupList_02073ec4_2*, int);

// USA: SetFieldEncounterGroupSettings_0209be28
extern "C" ARM void SetFieldEncounterGroupSettings_0209be28(struct FieldEncounterGroupList_02073ec4_2* groups, int groupId, int* settings) {
    struct Struct_0209be28* group = FindFieldEncounterGroup_0209bd94(groups, groupId);
    if (group != NULL) {
        group->settings_4_ = *settings;
    }
}

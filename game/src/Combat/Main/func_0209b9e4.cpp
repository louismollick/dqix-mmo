#include <globaldefs.h>

struct Struct_0209afd4_5 { unsigned short groupId_0_; char unknown_2_[0x4a]; };

// USA: FindBattleEncounterGroup_0209b9e4
extern "C" ARM struct Struct_0209afd4_5* FindBattleEncounterGroup_0209b9e4(struct Struct_0209afd4_5 *groups, int groupId) {
    int i;
    for (i = 0; i < 6; i++) {
        if (groupId == groups[i].groupId_0_) return &groups[i];
    }
    return NULL;
}

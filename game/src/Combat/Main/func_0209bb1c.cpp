#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8 { int unknown_0_; int unknown_4_; };
extern "C" void AddFieldEncounterGroup_0209bd40(char* groups, int groupId);

struct Struct_0209bb1c {
    char* pGroups_0_;
    unsigned char unknown_4_[0x10];
    int isCollecting_14_;
    int currentGroupId_18_;
};
extern struct Struct_0209bb1c* gFieldEncounterScriptContext_02109bb0;

// USA: RunAddFieldEncounterGroupCommand_0209bb1c
extern "C" ARM int RunAddFieldEncounterGroupCommand_0209bb1c(struct Struct_0201c1c8* params) {
    if (gFieldEncounterScriptContext_02109bb0->isCollecting_14_ == 0) return 1;
    int groupId = ((Script::Parameter*)params)->ToInt();
    AddFieldEncounterGroup_0209bd40(gFieldEncounterScriptContext_02109bb0->pGroups_0_, groupId);
    gFieldEncounterScriptContext_02109bb0->currentGroupId_18_ = groupId;
    return 1;
}

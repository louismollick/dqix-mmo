#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8 { int unknown_0_; int unknown_4_; };

struct FieldEncounterGroupList_02073ec4_2;
extern "C" void SetFieldEncounterGroupSettings_0209be28(struct FieldEncounterGroupList_02073ec4_2* groups, int groupId, int* settings);

struct Struct_0209ba2c {
    struct FieldEncounterGroupList_02073ec4_2* pGroups_0_;
    unsigned char unknown_4_[0x10];
    int isCollecting_14_;
    int currentGroupId_18_;
};
extern struct Struct_0209ba2c* gFieldEncounterScriptContext_02109bb0;

// USA: RunSetFieldEncounterGroupSettingsCommand_0209ba2c
extern "C" ARM int RunSetFieldEncounterGroupSettingsCommand_0209ba2c(struct Struct_0201c1c8* params) {
    if (gFieldEncounterScriptContext_02109bb0->isCollecting_14_ != 0) {
        int settings = ((Script::Parameter*)params)->ToInt();
        SetFieldEncounterGroupSettings_0209be28(gFieldEncounterScriptContext_02109bb0->pGroups_0_, gFieldEncounterScriptContext_02109bb0->currentGroupId_18_, &settings);
    }
    return 1;
}

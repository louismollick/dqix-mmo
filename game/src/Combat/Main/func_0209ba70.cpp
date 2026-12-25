#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8 { int unknown_0_; union { int unknown_0_; float unknown1_0_; } unknown_4_; };

struct Struct_0201d530 { int unknown_0_; union { int unknown_0_; float unknown1_0_; } unknown_4_; };

struct FieldEncounterGroupList_02073ec4_2;
struct Struct_0209ba70 { unsigned short packedMonsterId_0_; short scale_2_; };
extern "C" void AppendFieldEncounterMonster_0209be44(struct FieldEncounterGroupList_02073ec4_2* groups, int groupId, struct Struct_0209ba70* monster);

struct Struct_0209ba2c {
    struct FieldEncounterGroupList_02073ec4_2* pGroups_0_;
    unsigned char unknown_4_[0x10];
    int isCollecting_14_;
    int currentGroupId_18_;
};
extern struct Struct_0209ba2c* gFieldEncounterScriptContext_02109bb0;

struct Struct_0209ba70_2 {
    struct Struct_0201c1c8 unknown_0_;
    struct Struct_0201c1c8 unknown_8_;
};

// USA: func_0209ba70
extern "C" ARM int func_0209ba70(struct Struct_0209ba70_2* arg0) {
    struct Struct_0209ba70 var0;
    if (gFieldEncounterScriptContext_02109bb0->isCollecting_14_ == 0) {
        return 1;
    }
    *(int*)&var0 = ((Script::Parameter*)&arg0->unknown_0_)->ToInt();
    if (arg0->unknown_8_.unknown_0_ == 2) {
        var0.scale_2_ = (short)(int)(((Script::Parameter*)((struct Struct_0201d530*)&arg0->unknown_8_))->ToFloat() * 4096.0f);
    } else if (arg0->unknown_8_.unknown_0_ == 1) {
        var0.scale_2_ = (short)(((Script::Parameter*)&arg0->unknown_8_)->ToInt() << 12);
    }
    if (var0.scale_2_ == 0) {
        var0.scale_2_ = 0x1000;
    }
    AppendFieldEncounterMonster_0209be44(gFieldEncounterScriptContext_02109bb0->pGroups_0_, gFieldEncounterScriptContext_02109bb0->currentGroupId_18_, &var0);
    return 1;
}

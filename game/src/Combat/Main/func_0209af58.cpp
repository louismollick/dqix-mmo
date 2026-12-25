#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0209af58 {
    void* pBattleEncounterGroups_0_;
    int fieldEncounterGroups_4_;
    int isCollecting_8_;
};
extern struct Struct_0209af58* gBattleEncounterScriptContext_02109bac;

struct Struct_0201f040;

struct Struct_0201f040_2;
struct Struct_02013fb4;

struct Struct_0201f040_3;

extern char data_020f1680[];

// USA: RunBattleEncounterScript_0209af58
extern "C" ARM void RunBattleEncounterScript_0209af58(void* battleEncounterGroups, struct Struct_02013fb4* fileData, int fileSize, int monsterAllocator, int fieldEncounterGroups) {
    if (fileData != 0) {
        struct Struct_0209af58 context;
        char runner[0x430];

        gBattleEncounterScriptContext_02109bac = &context;
        gBattleEncounterScriptContext_02109bac->pBattleEncounterGroups_0_ = battleEncounterGroups;
        gBattleEncounterScriptContext_02109bac->fieldEncounterGroups_4_ = fieldEncounterGroups;
        gBattleEncounterScriptContext_02109bac->isCollecting_8_ = 0;

        ((Script*)((struct Struct_0201f040*)runner))->Initialize();
        ((Script*)runner)->SetOpcodeLookup((Script::OpcodeLookupEntry*)data_020f1680);
        ((Script*)((struct Struct_0201f040_2*)runner))->Load(fileData, fileSize);
        ((Script*)((struct Struct_0201f040_3*)runner))->Execute();
    }
}

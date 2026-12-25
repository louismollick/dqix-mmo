#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201f040 {
    int unknown_0_;
    int unknown_4_;
    int unknown_8_;
    int unknown_c_;
    int unknown_10_;
    int unknown_14_;
    int unknown_18_;
    int unknown_1c_;
    int unknown_20_;
    int unknown_24_;
    int unknown_28_;
    char unknown_2c_[0x400];
    unsigned char unknown_42c_;
};

struct Struct_02013fb4;
struct Struct_0201f040_2;

struct Struct_0201f040_3;

struct Struct_0209bc98 {
    void* pGroups_0_;
    int zoneId_4_;
    int storyChapter_8_;
    int storyStep_c_;
    int isSearching_10_;
    int isCollecting_14_;
    int unknown_18_;
};

struct Struct_02109bb0 {
    struct Struct_0209bc98* pContext_0_;
};
extern struct Struct_02109bb0 gFieldEncounterScriptContext_02109bb0;
extern int data_020f16c0;

// USA: RunFieldEncounterScript_0209bc98
extern "C" ARM void RunFieldEncounterScript_0209bc98(void* groups, struct Struct_02013fb4* fileData, int fileSize, int monsterAllocator, int zoneId, int storyChapter, int storyStep) {
    if (fileData != 0) {
        struct Struct_0209bc98 context;
        gFieldEncounterScriptContext_02109bb0.pContext_0_ = &context;
        gFieldEncounterScriptContext_02109bb0.pContext_0_->pGroups_0_ = groups;
        gFieldEncounterScriptContext_02109bb0.pContext_0_->zoneId_4_ = zoneId;
        gFieldEncounterScriptContext_02109bb0.pContext_0_->storyChapter_8_ = storyChapter;
        gFieldEncounterScriptContext_02109bb0.pContext_0_->storyStep_c_ = storyStep;
        gFieldEncounterScriptContext_02109bb0.pContext_0_->isSearching_10_ = 1;
        gFieldEncounterScriptContext_02109bb0.pContext_0_->isCollecting_14_ = 0;

        struct Struct_0201f040 runner;
        ((Script*)&runner)->Initialize();
        ((Script*)&runner)->SetOpcodeLookup((Script::OpcodeLookupEntry*)&data_020f16c0);
        ((Script*)((struct Struct_0201f040_2*)&runner))->Load(fileData, fileSize);
        ((Script*)((struct Struct_0201f040_3*)&runner))->Execute();
    }
}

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

extern int data_020f16f8;

struct Struct_0209c008 {
    void* pMonsterIds_0_;
    unsigned short chapterStep_4_;
    unsigned short zoneId_6_;
    int isSearching_8_;
};
extern struct Struct_0209c008* gZoneMonsterIdsScriptContext_02109bc8;

// USA: RunZoneMonsterIdsScript_0209c008
extern "C" ARM void RunZoneMonsterIdsScript_0209c008(void* monsterIds, struct Struct_02013fb4* fileData, int fileSize, int zoneId, int storyChapter, int storyStep) {
    struct Struct_0209c008 context;
    context.pMonsterIds_0_ = monsterIds;
    context.chapterStep_4_ = storyChapter * 100 + storyStep;
    context.zoneId_6_ = zoneId;
    context.isSearching_8_ = 1;
    gZoneMonsterIdsScriptContext_02109bc8 = &context;

    struct Struct_0201f040 runner;
    ((Script*)&runner)->Initialize();
    ((Script*)&runner)->SetOpcodeLookup((Script::OpcodeLookupEntry*)&data_020f16f8);
    ((Script*)((struct Struct_0201f040_2*)&runner))->Load(fileData, fileSize);
    ((Script*)((struct Struct_0201f040_3*)&runner))->Execute();
}

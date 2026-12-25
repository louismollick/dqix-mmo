#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_02095578 {
    char unknown_0_[0xa0];
    int pQuestRecords_a0_;
};

struct Struct_02109404_5 {
    unsigned char isAllQuestsIncluded_0_;
    unsigned char unknown_1_[2];
    unsigned char storyChapter_3_;
    unsigned char storyStep_4_;
    unsigned char unknown_5_[3];
    unsigned short zoneId_8_;
    unsigned char unknown_a_[2];
    unsigned int pAllocator_c_;
};
extern struct Struct_02109404_5 data_02109404;
extern int data_020f1444;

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

struct Struct_0201f040_2;
struct Struct_02013fb4;

struct Struct_0201f040_3;

// USA: RunZoneQuestScript_0209562c
extern "C" ARM void RunZoneQuestScript_0209562c(struct Struct_02095578* questManager, int allocator, struct Struct_02013fb4* fileData, int fileSize, unsigned short zoneId, int storyChapter, int storyStep) {
    if (allocator != 0 && fileData != 0 && fileSize != 0) {
        data_02109404.zoneId_8_ = zoneId;
        data_02109404.storyChapter_3_ = storyChapter;
        data_02109404.storyStep_4_ = storyStep;
        data_02109404.pAllocator_c_ = allocator;
        questManager->pQuestRecords_a0_ = 0;
        data_02109404.isAllQuestsIncluded_0_ = 0;
        struct Struct_0201f040 runner;
        ((Script*)&runner)->Initialize();
        ((Script*)&runner)->SetOpcodeLookup((Script::OpcodeLookupEntry*)&data_020f1444);
        ((Script*)((struct Struct_0201f040_2*)&runner))->Load(fileData, fileSize);
        ((Script*)((struct Struct_0201f040_3*)&runner))->Execute();
    }
}

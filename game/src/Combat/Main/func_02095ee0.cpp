#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Resource/Script.h"

struct Struct_020534ac;

struct Struct_0201f040;

struct Struct_0201f040_2;
struct Struct_02013fb4;

struct Struct_0201f040_3;

struct Struct_02109404_8 {
    char unknown_0_;
    unsigned char isCountOnly_1_;
    unsigned char unknown_2_;
    char unknown_3_[3];
    unsigned short entryCount_6_;
};
extern struct Struct_02109404_8 data_02109404;
extern char gQuestScriptOpcodes_020f13fc[];

struct Struct_02095ee0 {
    char unknown_0_[0xa8];
    int pQuestSummaries_a8_;
    char unknown_ac_[0x4c4 - 0xac];
    int summaryLoadTaskId_4c4_;
};

// USA: FinishQuestSummaryLoad_02095ee0
extern "C" ARM int FinishQuestSummaryLoad_02095ee0(struct Struct_02095ee0* questManager) {
    char runner[0x430];
    int loader = (int)BackgroundLoader::GetInstance();
    int fileData, fileSize;
    int i;

    if (questManager->summaryLoadTaskId_4c4_ < 0) {
        return -1;
    }

    if (((BackgroundLoader*)(loader))->GetTaskStatus((int)(questManager->summaryLoadTaskId_4c4_)) != 0) {
        ((BackgroundLoader*)((struct Struct_020534ac*)loader))->GetLoadedFileByID((int)(questManager->summaryLoadTaskId_4c4_), (void**)(&fileData), (unsigned int*)(&fileSize));

        data_02109404.entryCount_6_ = 0;
        data_02109404.isCountOnly_1_ = 0;

        if (questManager->pQuestSummaries_a8_ == 0) {
            ((BackgroundLoader*)(loader))->RemoveTask((int)(questManager->summaryLoadTaskId_4c4_));
            questManager->summaryLoadTaskId_4c4_ = -1;
            return 2;
        }

        ((Script*)((struct Struct_0201f040*)runner))->Initialize();
        ((Script*)runner)->SetOpcodeLookup((Script::OpcodeLookupEntry*)gQuestScriptOpcodes_020f13fc);
        ((Script*)((struct Struct_0201f040_2*)runner))->Load((struct Struct_02013fb4*)fileData, fileSize);
        ((Script*)((struct Struct_0201f040_3*)runner))->Execute();
        ((BackgroundLoader*)(loader))->RemoveTask((int)(questManager->summaryLoadTaskId_4c4_));
        questManager->summaryLoadTaskId_4c4_ = -1;

        for (i = 0; i < data_02109404.entryCount_6_; i++) {}
        return 1;
    }

    return (((BackgroundLoader*)(loader))->GetTaskStatus((int)(questManager->summaryLoadTaskId_4c4_)) == -1) ? 2 : 0;
}

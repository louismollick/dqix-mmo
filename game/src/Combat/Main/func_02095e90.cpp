#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"

extern int gQuestRecordsPath_020f1474;

struct Struct_02095e90 {
    char unknown_0_[0xa8];
    void* pQuestSummaries_a8_;
    char unknown_ac_[0x4c4 - 0xa8 - 4];
    int summaryLoadTaskId_4c4_;
};

// USA: QueueQuestSummaryLoad_02095e90
extern "C" ARM int QueueQuestSummaryLoad_02095e90(struct Struct_02095e90* questManager, SafeAllocator* allocator) {
    void* summaries = allocator->Allocate(0x198);
    questManager->pQuestSummaries_a8_ = summaries;
    if (summaries == NULL) {
        return 0;
    }
    memset(summaries, 0, 0x198);
    questManager->summaryLoadTaskId_4c4_ = ((BackgroundLoader*)((int)BackgroundLoader::GetInstance()))->QueueLoadFile((const char*)((int)&gQuestRecordsPath_020f1474), (SafeAllocator*)(0));
    return 1;
}

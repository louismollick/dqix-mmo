// KEEP-NAME
#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"
#include "Combat/ScriptElementList.h"

#if defined(jpn)
#define data_020f121c data_020f12ec
#endif

extern Script::OpcodeLookupEntry data_020f121c[];

// USA: LoadQuestMessages_0208d860
extern "C" ARM void LoadQuestMessages_0208d860(Struct_0208d550* questMessages, SafeAllocator* allocator,
                                                const void* fileData, unsigned int fileSize,
                                                const short* questNumbers, short questNumberCount,
                                                unsigned short textMask) {
    if (allocator != NULL && fileData != NULL && fileSize != 0) {
        data_02108fc0.pQuestMessages_4_ = questMessages;
        data_02108fc0.pQuestMessages_4_->pQuestNumbers_8_ = questNumbers;
        data_02108fc0.pQuestMessages_4_->questNumberCount_c_ = questNumberCount;
        data_02108fc0.pQuestMessages_4_->textMask_e_ = textMask;
        data_02108fc0.pAllocator_0_ = allocator;
        Script runner;
        runner.Initialize();
        runner.SetOpcodeLookup(data_020f121c);
        runner.Load(fileData, fileSize);
        runner.Execute();
    }
}

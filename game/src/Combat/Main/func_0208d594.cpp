#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"
#include "Combat/ScriptElementList.h"

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

struct Struct_0208d51c;
extern "C" void InitQuestMessage_0208d51c(struct Struct_0208d51c* message);

struct Struct_0208d594 {
    short questNumber_0_;
    char* unknown_4_;
    char* unknown_8_;
    char** unknown_c_;
    char* unknown_10_;
    char* unknown_14_;
};

struct Struct_0208d594_2;
extern "C" void AppendQuestMessage_0208d928(struct Struct_0208d594_2* questMessages, struct Struct_0208d594* message);

extern const char gStringFormat_020f1244[];

extern "C" int func_020d2ff0(const char* arg0);

// USA: RunAppendQuestMessageCommand_0208d594
extern "C" ARM int RunAppendQuestMessageCommand_0208d594(Script::Parameter* params) {
    struct Struct_0208d594 message;
    unsigned short textMask = data_02108fc0.pQuestMessages_4_->textMask_e_;
    unsigned int progressTextBit;
    unsigned char stageIndex;
    unsigned char i;
    int isListed;
    const char* text;
    unsigned int length;
    Script::Parameter* descriptionParam;
    char* progressText;

    InitQuestMessage_0208d51c((struct Struct_0208d51c*)&message);
    message.questNumber_0_ = (short)params->ToInt();
    if (data_02108fc0.pQuestMessages_4_->questNumberCount_c_ != 0) {
        const short* listedQuestNumber = data_02108fc0.pQuestMessages_4_->pQuestNumbers_8_;
        short questNumberCount = data_02108fc0.pQuestMessages_4_->questNumberCount_c_;
        isListed = 0;
        for (short i = 0; i < questNumberCount; i++) {
            if (message.questNumber_0_ == *listedQuestNumber) {
                isListed = 1;
            }
            listedQuestNumber++;
        }
        if (!isListed) {
            return 1;
        }
    }

    text = (params + 1)->ToString();
    if (textMask & 1) {
        length = func_020d2ff0(text);
        if (length != 0) {
            message.unknown_4_ = (char*)data_02108fc0.pAllocator_0_->Allocate(length + 1);
            message.unknown_4_[length] = 0;
            sprintf(message.unknown_4_, gStringFormat_020f1244, text);
        }
    }

    descriptionParam = params + 2;
    params += 3;
    text = descriptionParam->ToString();
    if (textMask & 2) {
        length = func_020d2ff0(text);
        if (length != 0) {
            message.unknown_8_ = (char*)data_02108fc0.pAllocator_0_->Allocate(length + 1);
            message.unknown_8_[length] = 0;
            sprintf(message.unknown_8_, gStringFormat_020f1244, text);
        }
    }

    if (textMask & 0x3fc) {
        message.unknown_c_ = (char**)data_02108fc0.pAllocator_0_->Allocate(0x20);
        for (i = 0; i < 8; i++) {
            message.unknown_c_[i] = 0;
        }
    }

    progressTextBit = 4;
    for (stageIndex = 0; stageIndex < 8; stageIndex++) {
        text = params->ToString();
        params++;
        if (textMask & progressTextBit) {
            length = func_020d2ff0(text);
            if (length != 0) {
                message.unknown_c_[stageIndex] = (char*)data_02108fc0.pAllocator_0_->Allocate(length + 1);
                progressText = message.unknown_c_[stageIndex];
                progressText[length] = 0;
                sprintf(progressText, gStringFormat_020f1244, text);
            }
        }
        progressTextBit <<= 1;
    }

    text = params->ToString();
    if (textMask & 0x400) {
        length = func_020d2ff0(text);
        if (length != 0) {
            message.unknown_10_ = (char*)data_02108fc0.pAllocator_0_->Allocate(length + 1);
            message.unknown_10_[length] = 0;
            sprintf(message.unknown_10_, gStringFormat_020f1244, text);
        }
    }

    text = (params + 1)->ToString();
    if (textMask & 0x800) {
        length = func_020d2ff0(text);
        if (length != 0) {
            message.unknown_14_ = (char*)data_02108fc0.pAllocator_0_->Allocate(length + 1);
            message.unknown_14_[length] = 0;
            sprintf(message.unknown_14_, gStringFormat_020f1244, text);
        }
    }

    AppendQuestMessage_0208d928((struct Struct_0208d594_2*)data_02108fc0.pQuestMessages_4_, &message);
    return 1;
}

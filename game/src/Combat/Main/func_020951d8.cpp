#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

struct Struct_0201c1c8 {
    int unknown_0_;
    int unknown_4_;
};

struct Struct_02109404_2 {
    unsigned char unknown_0_;
    unsigned char unknown_1_[0xb];
    SafeAllocator* pAllocator_c_;
};
extern Struct_02109404_2 data_02109404;

struct Struct_0210941c {
    unsigned int questId_0_0_ : 9;
    unsigned int unknown_1_1_ : 23;
    unsigned int unknown_4_;
    unsigned int unknown_8_;
    unsigned int unknown_c_;
};
extern struct Struct_0210941c data_0210941c[];
extern unsigned char data_02109418[];

struct Struct_020951d8 {
    unsigned short questId_0_0_ : 9;
    unsigned short unknown_1_1_ : 1;
    unsigned short isCancellable_1_2_ : 1;
    unsigned short flagCount_1_3_ : 5;
    unsigned short flagIndices_2_[13];
    unsigned short itemCount_1c_;
    unsigned short itemIds_1e_[5];
    void* pNext_28_;
};
struct Struct_020951d8_2 {
    unsigned char unknown_0_[0xa4];
    void* pCancelRecords_a4_;
};
extern "C" void AddQuestCancelRecord_02095910(struct Struct_020951d8_2* questManager, struct Struct_020951d8* record);

// USA: RunAddQuestCancelRecordCommand_020951d8
extern "C" ARM int RunAddQuestCancelRecordCommand_020951d8(struct Struct_0201c1c8* params, int numParams) {
    struct Struct_020951d8* record;
    int questId = ((Script::Parameter*)&params[0])->ToInt();
    int var2 = ((Script::Parameter*)&params[1])->ToInt();
    struct Struct_0201c1c8* cancellableParam = &params[2];
    params += 3;
    int isCancellable = ((Script::Parameter*)cancellableParam)->ToInt();
    int acceptedQuestCount = data_02109418[0];
    struct Struct_0210941c* acceptedQuests = data_0210941c;
    if (data_02109404.unknown_0_ == 0) {
        int i;
        for (i = 0; i < acceptedQuestCount; i++) {
            if (acceptedQuests[i].questId_0_0_ == questId) {
                break;
            }
        }
        if (i == acceptedQuestCount) {
            return 0;
        }
    }
    record = (struct Struct_020951d8*)data_02109404.pAllocator_c_->Allocate(0x2c);
    record->questId_0_0_ = questId;
    record->unknown_1_1_ = var2;
    record->isCancellable_1_2_ = isCancellable;
    int flagCount = 0;
    int itemCount = 0;
    int paramIndex;
    record->pNext_28_ = 0;
    for (paramIndex = 0; paramIndex < numParams - 3; paramIndex++) {
        int value = ((Script::Parameter*)params)->ToInt();
        params++;
        if ((value >> 16) == 1000) {
            if (itemCount <= 5) {
                record->itemIds_1e_[itemCount] = value;
                itemCount++;
            }
        } else {
            if (flagCount <= 13) {
                record->flagIndices_2_[flagCount] = value;
                flagCount++;
            }
        }
    }
    record->flagCount_1_3_ = flagCount;
    record->itemCount_1c_ = itemCount;
    AddQuestCancelRecord_02095910((struct Struct_020951d8_2*)&data_02109418, record);
    return 1;
}

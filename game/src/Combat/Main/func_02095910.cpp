#include <globaldefs.h>

struct Struct_020951d8 { unsigned char unknown_0_[0x28]; void* pNext_28_; };
struct Struct_020951d8_2 { unsigned char unknown_0_[0xa4]; struct Struct_020951d8* pCancelRecords_a4_; };

// USA: AddQuestCancelRecord_02095910
extern "C" ARM void AddQuestCancelRecord_02095910(struct Struct_020951d8_2* questManager, struct Struct_020951d8* record) {
    struct Struct_020951d8* head = questManager->pCancelRecords_a4_;
    questManager->pCancelRecords_a4_ = record;
    if (head != NULL) {
        record->pNext_28_ = head;
    }
}

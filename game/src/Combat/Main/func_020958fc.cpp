#include <globaldefs.h>

struct Struct_02094d88 { unsigned char unknown_0_[0xc]; void* pNext_c_; };
struct Struct_02109418 { unsigned char unknown_0_[0xa0]; struct Struct_02094d88* pQuestRecords_a0_; };

// USA: AddQuestRecord_020958fc
extern "C" ARM void AddQuestRecord_020958fc(struct Struct_02109418* questManager, struct Struct_02094d88* record) {
    struct Struct_02094d88* head = questManager->pQuestRecords_a0_;
    questManager->pQuestRecords_a0_ = record;
    if (head != NULL) {
        record->pNext_c_ = head;
    }
}

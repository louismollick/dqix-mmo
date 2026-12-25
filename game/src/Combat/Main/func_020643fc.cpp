#include <globaldefs.h>

struct Struct_0205f9cc {
    char unknown_0_[6];
    unsigned char triggerType_6_;
    char unknown_7_[9];
    struct Struct_0205f9cc* pNextSameType_10_;   // 0x10
    struct Struct_0205f9cc* pNextType_14_;  // 0x14
};

extern char data_02108844;

// USA: AppendTriggerByType_020643fc
extern "C" ARM void AppendTriggerByType_020643fc(void* flagManager, struct Struct_0205f9cc* trigger) {
    struct Struct_0205f9cc* currentTrigger = *(struct Struct_0205f9cc**)(&data_02108844 + 0x47c);
    struct Struct_0205f9cc* previousTrigger;
    if (currentTrigger == NULL) {
        *(struct Struct_0205f9cc**)(&data_02108844 + 0x47c) = trigger;
        return;
    }
    while (currentTrigger != NULL) {
        if (currentTrigger->triggerType_6_ == trigger->triggerType_6_) {
            while (currentTrigger->pNextSameType_10_ != NULL) currentTrigger = currentTrigger->pNextSameType_10_;
            currentTrigger->pNextSameType_10_ = trigger;
            return;
        }
        previousTrigger = currentTrigger;
        currentTrigger = currentTrigger->pNextType_14_;
    }
    if (currentTrigger == NULL) previousTrigger->pNextType_14_ = trigger;
}

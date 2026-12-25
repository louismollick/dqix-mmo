#include <globaldefs.h>

struct ActionResult_ov000_0215feb4 {
    char unknown_0_[0x20];
    struct ActionResult_ov000_0215feb4* pNext_20_;
};

// USA: GetActorResult_ov000_0215feb4
extern "C" ARM struct ActionResult_ov000_0215feb4* GetActorResult_ov000_0215feb4(char* actor, int index, int listIndex) {
    struct ActionResult_ov000_0215feb4* result;
    int i;
    if (*(unsigned char*)(actor + listIndex + 0x26) <= index) return 0;
    result = *(struct ActionResult_ov000_0215feb4**)(actor + listIndex * 4);
    i = 0;
    while (i < index && result != 0) {
        result = result->pNext_20_;
        i++;
    }
    return result;
}

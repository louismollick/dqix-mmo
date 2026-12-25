#include <globaldefs.h>

struct Struct_ov025_021d8bfc {
    unsigned int pAction_0_;
    unsigned int entryKind_4_;
    unsigned int unknown_8_;
    unsigned int entryIndex_c_;
    unsigned int unknown_10_;
    unsigned char unknown_14_;
};

extern "C" void DisplayActionResult_ov025_021d8c30(void* battleScene, unsigned int action, unsigned int entryKind, unsigned int listOrder,
                                     unsigned int entryIndex, unsigned int resultIndex, unsigned int isReplay);

// USA: func_ov025_021d8bfc
extern "C" ARM void func_ov025_021d8bfc(void* arg0, struct Struct_ov025_021d8bfc* arg1) {
    DisplayActionResult_ov025_021d8c30(arg0, arg1->pAction_0_, arg1->entryKind_4_, arg1->unknown_8_, arg1->entryIndex_c_, arg1->unknown_10_, arg1->unknown_14_);
}

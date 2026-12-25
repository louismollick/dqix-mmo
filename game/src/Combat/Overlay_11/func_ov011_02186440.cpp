#include <globaldefs.h>

struct ScriptValue_ov011_02184c30 { unsigned int type_0_, value_4_; };
extern "C" int func_ov011_02184c30(struct ScriptValue_ov011_02184c30*);
struct Struct_ov011_02188934 { unsigned int setters_0_[8]; };
extern Struct_ov011_02188934 gSetBGPriorityProcs_ov011_02188934;
#define CALL(x) func_ov011_02184c30(x)

// USA: SetBGPriorities_ov011_02186440
extern "C" ARM int SetBGPriorities_ov011_02186440(struct ScriptValue_ov011_02184c30* params, int numParams) {
    Struct_ov011_02188934 prioritySetters;
    int engine = CALL(params++);
    prioritySetters = gSetBGPriorityProcs_ov011_02188934;
    unsigned int* setters = &prioritySetters.setters_0_[engine * 4];
    numParams--;
    while (numParams != 0) {
        int to = CALL(params++);
        unsigned int setter = *setters++;
        ((void (*)(int))setter)(to);
        numParams--;
    }
    return 1;
}

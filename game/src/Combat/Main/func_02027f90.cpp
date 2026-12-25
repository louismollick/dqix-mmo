#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

struct Struct_0201c1c8;
struct Struct_0201a300_6;

extern "C" void func_020286fc(struct Struct_0201a300_6* arg0, SafeAllocator* arg1, int arg2);

struct NodeGraphScriptContext_020fdd30 {
    struct Struct_0201a300_6* pGraph_0_;
    SafeAllocator* pAllocator_4_;
};
extern struct NodeGraphScriptContext_020fdd30 gNodeGraphScriptContext_020fdd30;

// USA: func_02027f90
extern "C" ARM int func_02027f90(struct Struct_0201c1c8* arg0) {
    func_020286fc(gNodeGraphScriptContext_020fdd30.pGraph_0_, gNodeGraphScriptContext_020fdd30.pAllocator_4_, ((Script::Parameter*)arg0)->ToInt());
    return 1;
}

#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

struct Struct_0201c1c8;
struct Struct_0201a300_8;

extern "C" void func_0202834c(struct Struct_0201a300_8* arg0, SafeAllocator* arg1, int arg2);

struct NodeGraphScriptContext_020fdd30_3 {
    struct Struct_0201a300_8* pGraph_0_;
    SafeAllocator* pAllocator_4_;
};
extern struct NodeGraphScriptContext_020fdd30_3 gNodeGraphScriptContext_020fdd30;

// USA: func_02027fe8
extern "C" ARM int func_02027fe8(struct Struct_0201c1c8* arg0) {
    int var0 = ((Script::Parameter*)arg0)->ToInt();
    func_0202834c(gNodeGraphScriptContext_020fdd30.pGraph_0_, gNodeGraphScriptContext_020fdd30.pAllocator_4_, var0);
    return 1;
}

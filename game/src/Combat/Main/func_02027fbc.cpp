#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

struct Struct_0201c1c8;
struct Struct_0201a300_7;

extern "C" void func_02028754(struct Struct_0201a300_7* arg0, SafeAllocator* arg1, int arg2);

struct NodeGraphScriptContext_020fdd30_2 {
    struct Struct_0201a300_7* pGraph_0_;
    SafeAllocator* pAllocator_4_;
};
extern struct NodeGraphScriptContext_020fdd30_2 gNodeGraphScriptContext_020fdd30;

// USA: func_02027fbc
extern "C" ARM int func_02027fbc(struct Struct_0201c1c8* arg0) {
    int var0 = ((Script::Parameter*)arg0)->ToInt();
    func_02028754(gNodeGraphScriptContext_020fdd30.pGraph_0_, gNodeGraphScriptContext_020fdd30.pAllocator_4_, var0);
    return 1;
}

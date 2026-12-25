#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201f040;

struct Struct_0201f040_2;
struct Struct_02013fb4;

struct Struct_0201f040_3;

extern int gNodeGraphScriptContext_020fdd30;
extern int gNodeGraphScriptOpcodes_020ef6f4;

// USA: RunNodeGraphScript_02028048
extern "C" ARM void RunNodeGraphScript_02028048(int graph, int allocator, struct Struct_02013fb4* code, int length) {
    char script[0x430];
    *(int*)&gNodeGraphScriptContext_020fdd30 = graph;
    *(int*)((char*)&gNodeGraphScriptContext_020fdd30 + 4) = allocator;
    ((Script*)((struct Struct_0201f040*)script))->Initialize();
    ((Script*)((struct Struct_0201f040*)script))->SetOpcodeLookup((Script::OpcodeLookupEntry*)&gNodeGraphScriptOpcodes_020ef6f4);
    ((Script*)((struct Struct_0201f040_2*)script))->Load(code, length);
    ((Script*)((struct Struct_0201f040_3*)script))->Execute();
    *(int*)((char*)&gNodeGraphScriptContext_020fdd30 + 4) = 0;
    *(int*)&gNodeGraphScriptContext_020fdd30 = 0;
}

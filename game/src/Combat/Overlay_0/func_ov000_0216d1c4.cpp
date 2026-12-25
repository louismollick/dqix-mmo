#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201f040;

struct Struct_0201f040_2;
struct Struct_02013fb4;

struct Struct_0201f040_3;

extern int gBACTParseState_ov000_02184264;
extern int gBACTScriptOpcodes_ov000_02183b5c;

// USA: ParseBACTData_ov000_0216d1c4
extern "C" ARM void ParseBACTData_ov000_0216d1c4(int allocator, struct Struct_02013fb4* bactData, int bactSize, int* outFirstEntry) {
    char script[0x430];
    *(int*)((char*)&gBACTParseState_ov000_02184264 + 0x8) = allocator;
    *(int*)((char*)&gBACTParseState_ov000_02184264 + 0x4) = 0;
    *(int*)((char*)&gBACTParseState_ov000_02184264 + 0x0) = 0;
    ((Script*)((struct Struct_0201f040*)script))->Initialize();
    ((Script*)((struct Struct_0201f040*)script))->SetOpcodeLookup((Script::OpcodeLookupEntry*)&gBACTScriptOpcodes_ov000_02183b5c);
    ((Script*)((struct Struct_0201f040_2*)script))->Load(bactData, bactSize);
    ((Script*)((struct Struct_0201f040_3*)script))->Execute();
    *outFirstEntry = *(int*)&gBACTParseState_ov000_02184264;
}

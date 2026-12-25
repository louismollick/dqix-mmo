#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201f040;

struct Struct_0201f040_2;
struct Struct_02013fb4;

struct Struct_0201f040_3;

extern int gKeyListScriptContext_ov003_02180cb8;
extern int gKeyListScriptOpcodes_ov003_0217ff40;

// USA: LoadKeyList_ov003_0215e6f8
extern "C" ARM void LoadKeyList_ov003_0215e6f8(int keyList, int allocator, struct Struct_02013fb4* scriptData, int scriptSize) {
    char script[0x430];
    *(int*)((char*)&gKeyListScriptContext_ov003_02180cb8 + 4) = keyList;
    *(int*)&gKeyListScriptContext_ov003_02180cb8 = allocator;
    ((Script*)((struct Struct_0201f040*)script))->Initialize();
    ((Script*)((struct Struct_0201f040*)script))->SetOpcodeLookup((Script::OpcodeLookupEntry*)&gKeyListScriptOpcodes_ov003_0217ff40);
    ((Script*)((struct Struct_0201f040_2*)script))->Load(scriptData, scriptSize);
    ((Script*)((struct Struct_0201f040_3*)script))->Execute();
}

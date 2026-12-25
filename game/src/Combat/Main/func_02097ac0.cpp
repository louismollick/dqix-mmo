#include <globaldefs.h>
#include "Resource/Script.h"
#if defined(jpn)
#define data_020f14dc data_020f1628
#endif

struct Struct_0201f040;

struct Struct_0201f040_2;
struct Struct_02013fb4;

struct Struct_0201f040_3;

struct Struct_021098e0 {
    void* pLayoutId_0_;
    void* pBankSwitch_4_;
};
extern struct Struct_021098e0 gVRAMBankScriptContext_021098e0;
extern int data_020f14dc;

// USA: RunVRAMBankScript_02097ac0
extern "C" ARM void RunVRAMBankScript_02097ac0(void* bankSwitch, void* layoutId, struct Struct_02013fb4* scriptData, int scriptSize) {
    char script[0x430];
    if (scriptData != 0 && scriptSize != 0) {
        gVRAMBankScriptContext_021098e0.pBankSwitch_4_ = bankSwitch;
        gVRAMBankScriptContext_021098e0.pLayoutId_0_ = &layoutId;
        ((Script*)((struct Struct_0201f040*)script))->Initialize();
        ((Script*)((struct Struct_0201f040*)script))->SetOpcodeLookup((Script::OpcodeLookupEntry*)&data_020f14dc);
        ((Script*)((struct Struct_0201f040_2*)script))->Load(scriptData, scriptSize);
        ((Script*)((struct Struct_0201f040_3*)script))->Execute();
    }
}

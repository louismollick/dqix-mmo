#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201f040;

struct Struct_0201f040_2;
struct Struct_02013fb4;

struct Struct_0201f040_3;

struct Struct_02108d04 {
    short monsterIdCount_0_;
    short unknown_2_;
    void* pMonsterAllocator_4_;
    void* pMonsterIds_8_;
    void* pFieldMonsterList_c_;
};
extern struct Struct_02108d04 gFieldMonsterDataScriptContext_02108d04;
extern int data_020f0a3c;

// USA: RunFieldMonsterDataScript_0206ee80
extern "C" ARM void RunFieldMonsterDataScript_0206ee80(void* fieldMonsterList, void* monsterAllocator, struct Struct_02013fb4* fileData, int fileSize, void* monsterIds, short monsterIdCount) {
    char runner[0x430];
    gFieldMonsterDataScriptContext_02108d04.pFieldMonsterList_c_ = fieldMonsterList;
    gFieldMonsterDataScriptContext_02108d04.pMonsterIds_8_ = monsterIds;
    gFieldMonsterDataScriptContext_02108d04.monsterIdCount_0_ = monsterIdCount;
    gFieldMonsterDataScriptContext_02108d04.pMonsterAllocator_4_ = monsterAllocator;
    ((Script*)((struct Struct_0201f040*)runner))->Initialize();
    ((Script*)((struct Struct_0201f040*)runner))->SetOpcodeLookup((Script::OpcodeLookupEntry*)&data_020f0a3c);
    ((Script*)((struct Struct_0201f040_2*)runner))->Load(fileData, fileSize);
    ((Script*)((struct Struct_0201f040_3*)runner))->Execute();
}

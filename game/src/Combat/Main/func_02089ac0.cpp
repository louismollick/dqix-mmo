#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"
#include "Resource/Script.h"

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

struct Struct_0201c3a4 {
    int unknown_0_;
    void* unknown_4_;
};
extern "C" int func_020d2ff0(const char* arg0);

struct Struct_02089ac0 {
    char unknown_0_[0x14];
    char** pFemaleNames_14_;
    short femaleNameCount_18_;
};

struct PresetScriptContext_02108efc_2 {
    struct Struct_02089ac0* pPresetTable_0_;
    int unknown_4_;
    int unknown_8_;
    SafeAllocator* pAllocator_c_;
};
extern struct PresetScriptContext_02108efc_2 gPresetScriptContext_02108efc;

// USA: RunSetPresetFemaleNamesCommand_02089ac0
extern "C" ARM int RunSetPresetFemaleNamesCommand_02089ac0(struct Struct_0201c3a4* params) {
    char** names;
    short nameCount = gPresetScriptContext_02108efc.pPresetTable_0_->femaleNameCount_18_;
    names = (char**)gPresetScriptContext_02108efc.pAllocator_c_->Allocate(nameCount * 4);
    for (short i = 0; i < nameCount; i++) {
        char* name = (char*)(void*)((Script::Parameter*)params)->ToString();
        params = (struct Struct_0201c3a4*)((char*)params + 8);
        int nameLength = func_020d2ff0(name);
        names[i] = (char*)gPresetScriptContext_02108efc.pAllocator_c_->Allocate(nameLength + 1);
        memset(names[i], 0, nameLength + 1);
        memcpy(names[i], name, nameLength);
    }
    gPresetScriptContext_02108efc.pPresetTable_0_->pFemaleNames_14_ = names;
    return 1;
}

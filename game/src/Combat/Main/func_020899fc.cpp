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

struct Struct_020899fc {
    char unknown_0_[0xc];
    char** pMaleNames_c_;
    short maleNameCount_10_;
};

struct PresetScriptContext_02108efc {
    struct Struct_020899fc* pPresetTable_0_;
    char unknown_4_[0xc - 4];
    SafeAllocator* pAllocator_c_;
};
extern struct PresetScriptContext_02108efc gPresetScriptContext_02108efc;

// USA: RunSetPresetMaleNamesCommand_020899fc
extern "C" ARM int RunSetPresetMaleNamesCommand_020899fc(struct Struct_0201c3a4* params) {
    struct Struct_020899fc* table = gPresetScriptContext_02108efc.pPresetTable_0_;
    char** names;
    short nameCount = table->maleNameCount_10_;
    short i;
    names = (char**)gPresetScriptContext_02108efc.pAllocator_c_->Allocate(nameCount * 4);

    for (i = 0; i < nameCount; i++) {
        char* name = (char*)(void*)((Script::Parameter*)params)->ToString();
        params++;

        int nameLength = func_020d2ff0(name);
        char* nameCopy = (char*)gPresetScriptContext_02108efc.pAllocator_c_->Allocate(nameLength + 1);
        names[i] = nameCopy;
        memset(names[i], 0, nameLength + 1);
        memcpy(names[i], name, nameLength);
    }

    gPresetScriptContext_02108efc.pPresetTable_0_->pMaleNames_c_ = names;
    return 1;
}

#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

#if defined(jpn)
#define func_020c9be0 func_020cb6ac
#endif

extern "C" void func_020c9be0(void);
extern "C" void InitScriptVM_ov017_021d4c04(void*, int, void*, int, void*, int);
extern "C" void func_ov011_021888ec(void* arg0);

struct Menu_ov011_02184550 {
    char unknown_0_[0xa8];
    int pScriptData_a8_;
    int scriptSize_ac_;
};

// USA: InitMenuScript_ov011_02184550
extern "C" ARM void InitMenuScript_ov011_02184550(struct Menu_ov011_02184550* menu, SafeAllocator* allocator, int scriptData, int scriptSize) {
    menu->pScriptData_a8_ = scriptData;
    menu->scriptSize_ac_ = scriptSize;
    void* valueStack = allocator->Allocate(0x400);
    void* callStack = allocator->Allocate(0x1800);
    if (valueStack == 0 || callStack == 0) {
        func_020c9be0();
    }
    InitScriptVM_ov017_021d4c04((char*)menu + 0xb8, menu->pScriptData_a8_, valueStack, 0x80, callStack, 0x200);
    func_ov011_021888ec((char*)menu + 0xb8);
}

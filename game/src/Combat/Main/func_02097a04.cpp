#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"

struct Struct_020534ac;

struct Struct_02013fb4;
extern "C" void RunVRAMBankScript_02097ac0(void* bankSwitch, void* layoutId, struct Struct_02013fb4* scriptData, int scriptSize);

extern "C" {
}

extern int gVRAMBankScriptPath_020f14ec;

struct Struct_02097a04 {
    char unknown_0_[0x18];
    int loadTaskId_18_;
    unsigned char loadState_1c_;
    unsigned char layoutId_1d_;
};

// USA: UpdateVRAMBankSwitchLoad_02097a04
extern "C" ARM int UpdateVRAMBankSwitchLoad_02097a04(struct Struct_02097a04* bankSwitch) {
    int loader = (int)BackgroundLoader::GetInstance();
    unsigned char loadState = bankSwitch->loadState_1c_;
    if (loadState == 0) {
        bankSwitch->loadTaskId_18_ = ((BackgroundLoader*)(loader))->QueueLoadFile((const char*)((int)&gVRAMBankScriptPath_020f14ec), (SafeAllocator*)(0));
        bankSwitch->loadState_1c_ = bankSwitch->loadState_1c_ + 1;
        goto ret0;
    }
    if (loadState != 1 || !((BackgroundLoader*)(loader))->GetTaskStatus((int)(bankSwitch->loadTaskId_18_))) {
        goto ret0;
    }
    {
        int fileData, fileSize;
        ((BackgroundLoader*)((struct Struct_020534ac*)loader))->GetLoadedFileByID((int)(bankSwitch->loadTaskId_18_), (void**)(&fileData), (unsigned int*)(&fileSize));
        if (fileData != 0) {
            RunVRAMBankScript_02097ac0(bankSwitch, (void*)bankSwitch->layoutId_1d_, (struct Struct_02013fb4*)fileData, fileSize);
        }
    }
    ((BackgroundLoader*)(loader))->RemoveTask((int)(bankSwitch->loadTaskId_18_));
    bankSwitch->loadTaskId_18_ = -1;
    bankSwitch->loadState_1c_ = 0;
    return 1;
ret0:
    return 0;
}

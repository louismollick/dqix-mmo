#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"

#if defined(jpn)
#define func_020ca458 func_020cbf24
#endif

#if defined(jpn)
#define func_020a1e54 func_020a3bcc
#endif

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern "C" void DestroyInnReceptionGraphics_ov003_0216d77c(void* reception);
extern "C" void func_020a1e54(int arg0);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
struct BGControlSave_02074bd0;
extern "C" void RestoreMainBGControl_02074bd0(struct BGControlSave_02074bd0* save);
extern "C" int GetMainBGAssignedVRAMSize(void);
extern "C" void func_020ca458(int arg0, int arg1, int arg2);
extern "C" void LoadFileTables_020a0c0c(void);
extern AllocatorUnion gMainHeap_02114e20;

// USA: FreeInnReceptionTask_ov003_0217f118
extern "C" ARM void FreeInnReceptionTask_ov003_0217f118(char* task) {
    if (*(void**)(task + 0xc) != 0) {
        DestroyInnReceptionGraphics_ov003_0216d77c(*(void**)(task + 0xc));
        *(void**)(task + 0xc) = 0;
        func_020a1e54(1);
    }
    SafeAllocator* allocator = (SafeAllocator*)(task + 0x14);
    void* block = allocator->GetSignedAllocator();
    if (block != 0) {
        allocator->Destroy();
        func_02012da4(&gMainHeap_02114e20, block);
    }
    RestoreMainBGControl_02074bd0((struct BGControlSave_02074bd0*)(task + 0x2a));
    int mainBGVRAMSize = GetMainBGAssignedVRAMSize();
    func_020ca458(0, 0x6000000, mainBGVRAMSize);
    LoadFileTables_020a0c0c();
    task[1] = 1;
}

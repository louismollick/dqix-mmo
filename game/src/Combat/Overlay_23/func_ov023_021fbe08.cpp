#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

#if defined(jpn)
#define func_020de848 func_020e01c4
#endif

extern "C" void InitMenuObjectBase_ov023_021f6ed8(void*);
extern "C" void func_020de848(void* arg0);

// USA: InitMenuItemTable_ov023_021fbe08
extern "C" ARM int InitMenuItemTable_ov023_021fbe08(void* menuItemTable, void* menu, short id, short heapId, void* flags) {
    InitMenuObjectBase_ov023_021f6ed8(menuItemTable);
    *(unsigned short*)((char*)menuItemTable + 0x4) = 0x11;
    *(unsigned short*)((char*)menuItemTable + 0x6) = id;
    *(unsigned short*)((char*)menuItemTable + 0x8) = heapId;
    func_020de848((char*)menuItemTable + 0x34);
    *(void**)((char*)menuItemTable + 0x4c) = flags;
    ((SafeAllocator*)((char*)menuItemTable + 0x20))->ResetAllocatorPointer();
    return 1;
}

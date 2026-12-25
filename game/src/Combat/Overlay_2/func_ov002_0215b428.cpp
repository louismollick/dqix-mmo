#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

extern "C" void ClearItemSortList_ov023_021e1330(void* sortList);

// USA: ResetFieldMenuItemSortList_ov002_0215b428
extern "C" ARM void ResetFieldMenuItemSortList_ov002_0215b428(unsigned char* menu) {
    ClearItemSortList_ov023_021e1330(menu + 0x4 + 0x800);
    ((SafeAllocator*)(menu + 0x850))->Reset();
    *(int*)(menu + 0x2000 + 0x534) = 0;
    *(int*)(menu + 0x2000 + 0x538) = 0;
}

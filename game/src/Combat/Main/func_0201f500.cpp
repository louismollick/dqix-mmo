#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

struct Struct_0201c1c8;
struct Struct_0201f500;
extern "C" void AllocateMinimapImages_020277c4(Struct_0201f500* subScreenDisplay, int capacity, SafeAllocator* allocator);
extern int data_020fdc4c;

// USA: RunAllocateMinimapImagesCommand_0201f500
extern "C" ARM int RunAllocateMinimapImagesCommand_0201f500(Struct_0201c1c8* params) {
#if defined(jpn)
    enum { Enum_0201f500_16 = 0xc, Enum_0201f500_8 = 0x4 };
#else
    enum { Enum_0201f500_16 = 0x10, Enum_0201f500_8 = 0x8 };
#endif
    int capacity = ((Script::Parameter*)params)->ToInt();
    AllocateMinimapImages_020277c4(
        (Struct_0201f500*)*(char**)((char*)&data_020fdc4c + Enum_0201f500_16),
        capacity,
        (SafeAllocator*)*(char**)((char*)&data_020fdc4c + Enum_0201f500_8));
    return 1;
}

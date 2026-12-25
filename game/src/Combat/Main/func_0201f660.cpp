#include <globaldefs.h>

#if defined(jpn)
enum { Enum_0201f660_8 = 0x4, Enum_0201f660_16 = 0xc, Enum_0201f660_1876 = 0x6a8 };
#else
enum { Enum_0201f660_8 = 0x8, Enum_0201f660_16 = 0x10, Enum_0201f660_1876 = 0x754 };
#endif

#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

struct Struct_0201c1c8 { int unknown_0_; union { int unknown_0_; float unknown1_0_; } unknown_4_; };

extern int data_020fdc4c;

struct Struct_0201f660 {
    unsigned char hasMapPosition_0_;
    unsigned char groupNumber_1_;
    unsigned char zoneCount_2_;
    unsigned char unknown_3_;
    short* pZoneIds_4_;
    int unknown_8_;
    int unknown_c_;
    struct Struct_0201f660* pNext_10_;
};

// USA: RunAddMinimapZoneGroupCommand_0201f660
extern "C" ARM int RunAddMinimapZoneGroupCommand_0201f660(struct Struct_0201c1c8* params, int numParams) {
    struct Struct_0201f660* group = (struct Struct_0201f660*)
        ((SafeAllocator*)*(char**)((char*)&data_020fdc4c + Enum_0201f660_8))->Allocate(0x14);
    if (group == 0) return 0;
    group->hasMapPosition_0_ = 0;
    group->zoneCount_2_ = numParams;
    group->pZoneIds_4_ = (short*)
        ((SafeAllocator*)*(char**)((char*)&data_020fdc4c + Enum_0201f660_8))->Allocate(group->zoneCount_2_ * 2);
    if (group->pZoneIds_4_ == 0) return 0;
    for (int i = 0; i < group->zoneCount_2_; i++) {
        group->pZoneIds_4_[i] = (short)((Script::Parameter*)params)->ToInt();
        params++;
    }
    struct Struct_0201f660* head = *(struct Struct_0201f660**)((char*)(*(void**)((char*)&data_020fdc4c + Enum_0201f660_16)) + Enum_0201f660_1876);
    group->groupNumber_1_ = head ? head->groupNumber_1_ + 1 : 1;
    group->pNext_10_ = *(struct Struct_0201f660**)((char*)(*(void**)((char*)&data_020fdc4c + Enum_0201f660_16)) + Enum_0201f660_1876);
    *(struct Struct_0201f660**)((char*)(*(void**)((char*)&data_020fdc4c + Enum_0201f660_16)) + Enum_0201f660_1876) = group;
    return 1;
}

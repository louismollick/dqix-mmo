#include <globaldefs.h>
#if defined(jpn)
enum { Enum_0201f728_8 = 4, Enum_0201f728_16 = 0xc, Enum_0201f728_1876 = 0x6a8 };
#else
enum { Enum_0201f728_8 = 8, Enum_0201f728_16 = 0x10, Enum_0201f728_1876 = 0x754 };
#endif
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

struct Struct_0201d530 { int unknown_0_; union { int unknown_0_; float unknown1_0_; } unknown_4_; };

struct Struct_0201c1c8 { int unknown_0_; union { int unknown_0_; float unknown1_0_; } unknown_4_; };

extern int data_020fdc4c;

struct Struct_0201f728 {
    struct Struct_0201d530 mapXParam_0_;
    struct Struct_0201d530 mapZParam_8_;
};

struct Struct_0201f728_2 {
    unsigned char hasMapPosition_0_;
    unsigned char groupNumber_1_;
    unsigned char zoneCount_2_;
    unsigned char unknown_3_;
    short* pZoneIds_4_;
    int mapX_8_;
    int mapZ_c_;
    struct Struct_0201f728_2* pNext_10_;
};

// USA: RunAddPlacedMinimapZoneGroupCommand_0201f728
extern "C" ARM int RunAddPlacedMinimapZoneGroupCommand_0201f728(struct Struct_0201f728* params, int numParams) {
    if (numParams < 3) return 0;
    struct Struct_0201f728_2* group = (struct Struct_0201f728_2*)
        ((SafeAllocator*)*(char**)((char*)&data_020fdc4c + Enum_0201f728_8))->Allocate(0x14);
    if (group == 0) return 0;
    group->hasMapPosition_0_ = 1;
    group->zoneCount_2_ = numParams - 2;
    group->pZoneIds_4_ = (short*)
        ((SafeAllocator*)*(char**)((char*)&data_020fdc4c + Enum_0201f728_8))->Allocate(group->zoneCount_2_ * 2);
    if (group->pZoneIds_4_ == 0) return 0;
    group->mapX_8_ = (int)(((Script::Parameter*)&params->mapXParam_0_)->ToFloat() * 4096.0f);
    struct Struct_0201c1c8* zoneIdParam = (struct Struct_0201c1c8*)((char*)params + 0x10);
    group->mapZ_c_ = (int)(((Script::Parameter*)&params->mapZParam_8_)->ToFloat() * 4096.0f);
    for (int i = 0; i < group->zoneCount_2_; i++) {
        group->pZoneIds_4_[i] = (short)((Script::Parameter*)zoneIdParam)->ToInt();
        zoneIdParam++;
    }
    struct Struct_0201f728_2* head = *(struct Struct_0201f728_2**)((char*)(*(void**)((char*)&data_020fdc4c + Enum_0201f728_16)) + Enum_0201f728_1876);
    group->groupNumber_1_ = head ? head->groupNumber_1_ + 1 : 1;
    group->pNext_10_ = *(struct Struct_0201f728_2**)((char*)(*(void**)((char*)&data_020fdc4c + Enum_0201f728_16)) + Enum_0201f728_1876);
    *(struct Struct_0201f728_2**)((char*)(*(void**)((char*)&data_020fdc4c + Enum_0201f728_16)) + Enum_0201f728_1876) = group;
    return 1;
}

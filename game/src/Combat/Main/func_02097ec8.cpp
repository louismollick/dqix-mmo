#include <globaldefs.h>
#if defined(jpn)
enum { Enum_02097ec8_2404 = 0x8cc };
#else
enum { Enum_02097ec8_2404 = 0x964 };
#endif
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_02054280;
struct Struct_02097ec8;
struct Struct_0208fa8c { unsigned short zoneId_0_; unsigned short previousZoneId_2_; };
struct Struct_02097ec8_2 {
    char unknown_0_[0x1b3c];
    unsigned int questersRestLevel_1b3c_;
    char unknown_1b40_[0x1b58 - 0x1b40];
    Struct_02054280* pPartyMemberSlot_1b58_;
    Struct_02097ec8* pPartyMemberData_1b5c_;
    unsigned char canCanvass_1b60_;
};
extern "C" Struct_0208fa8c* GetZone3D_02012fe4();
extern "C" void* func_0202ae18();
extern "C" void func_0201bd3c(Struct_0208fa8c*, int, int);
extern "C" void InitPartyMemberData_02082828(Struct_02097ec8*);
extern "C" void InitPartyMemberSlotAllocators_020542b4(Struct_02054280*, SafeAllocator*, char*);
extern "C" int IsQuestersRestZone_020981e4(int, int);
extern "C" int func_02098240(int, int);
extern "C" int IsQuestersRestLobbyZone_02098210(int, int);
extern "C" void ResetPartyMemberSlot_02054280(Struct_02054280*);

static inline SafeAllocator& inline_02021578(GameResources* arg0, int arg1) {
    return arg0->allocator_array_1a0[arg1];
}

static inline char& inline_0203d028_5(GameResources* arg0, int arg1) {
    return arg0->unknown_2cc_[arg1];
}

// USA: SetUpQuestersRestZone_02097ec8
extern "C" ARM void SetUpQuestersRestZone_02097ec8(Struct_02097ec8_2* questersRest) {
    Struct_0208fa8c* zone = GetZone3D_02012fe4();
    int zoneId = zone->zoneId_0_;
    int previousZoneId = zone->previousZoneId_2_;
    if (!IsQuestersRestZone_020981e4((int)questersRest, zoneId) &&
        !IsQuestersRestZone_020981e4((int)questersRest, previousZoneId)) return;
    if (zoneId != 0xc3b5 && zoneId != 0xc419 && zoneId != 0xc47d && zoneId != 0xc4e1)
        questersRest->canCanvass_1b60_ = 1;
    func_0202ae18();
    if (zoneId == 0xc3b5 && questersRest->questersRestLevel_1b3c_ >= 2) {
        func_0201bd3c(zone, 9, 0);
        func_0201bd3c(zone, 10, 0);
    } else if (zoneId == 0xc41b && questersRest->questersRestLevel_1b3c_ >= 4) {
        func_0201bd3c(zone, 20, 0);
        func_0201bd3c(zone, 21, 0);
    }
    if (IsQuestersRestZone_020981e4((int)questersRest, zoneId) &&
        !func_02098240((int)questersRest, zoneId) &&
        !IsQuestersRestLobbyZone_02098210((int)questersRest, zoneId) && zoneId != 0xc3bb) {
        GameResources* gameResources = GetGameResources();
        SafeAllocator* allocator = &inline_02021578(GetGameResources(), 2);
        allocator->Reset();
        questersRest->pPartyMemberSlot_1b58_ = (Struct_02054280*)allocator->Allocate(0x5ec);
        questersRest->pPartyMemberData_1b5c_ = (Struct_02097ec8*)allocator->Allocate(Enum_02097ec8_2404);
        ResetPartyMemberSlot_02054280(questersRest->pPartyMemberSlot_1b58_);
        InitPartyMemberData_02082828(questersRest->pPartyMemberData_1b5c_);
        InitPartyMemberSlotAllocators_020542b4(questersRest->pPartyMemberSlot_1b58_, &gameResources->allocator_array_1a0[3], &inline_0203d028_5(gameResources, 0x930));
    }
}

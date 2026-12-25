#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Grotto/Main/GrottoStruct.h"
#include "Memory/SafeAllocator.h"
#include "Graphics/TextureArena.h"

struct TextureVRAMArea_02015ef4_5;

struct Struct_ov017_021a2fa0 {
    unsigned char unknown_0_[0xb6];
    unsigned char unknown_b6_;
};

struct Struct_ov017_021a2fa0_2 {
    unsigned short currentZoneID_0_;
    char unknown_2_[6];
    int pMapRecord_8_;
#if defined(jpn)
    char unknown_c_[0x26a4 - 0xc];
#else
    char unknown_c_[0x2664 - 0xc];
#endif
    Struct_ov017_021a2fa0 grottoEntrance_2664_;
};

struct Struct_ov017_021a2fa0_3 {
    char unknown_0_[0xf7d];
    unsigned char unknown_f7d_;
};

extern "C" Struct_ov017_021a2fa0_2* GetZone3D_02012fe4(void);
extern "C" void UnloadFieldObjects_ov017_021a316c(unsigned char* gameResources);
extern "C" void LoadZoneNPCs_ov017_021a2c14(unsigned char* gameResources, int mapListEntry, void* arg2);
extern "C" void LoadShip_020a6728(unsigned char* gameResources, unsigned short zoneId);
extern "C" void LoadStarflight_020aca88(unsigned char* gameResources, unsigned short zoneId);
extern "C" int func_0208f588(Struct_ov017_021a2fa0* arg0, void* arg1, char* arg2);
extern "C" int ShowGrottoEntrance_0208f748(Struct_ov017_021a2fa0* grottoEntrance, int arg1);
extern "C" void LoadZoneMonsterModelTemplates_ov017_021a28a8(unsigned char* gameResources);
extern "C" void QueueNPCCompanionLoad_ov017_021913d0(unsigned char* gameResources, int npcCompanionKind);
extern "C" void func_ov017_021ce494(void);

// USA: ReloadFieldObjects_ov017_021a2fa0
extern "C" ARM void ReloadFieldObjects_ov017_021a2fa0(unsigned char* gameResources) {
#if defined(jpn)
 enum {Enum_ov017_021a2fa0_4676=0x1034, Enum_ov017_021a2fa0_1500=0x58c, Enum_ov017_021a2fa0_4696=0x1048, Enum_ov017_021a2fa0_4412=0xf2c, Enum_ov017_021a2fa0_4432=0xf40, Enum_ov017_021a2fa0_4544=0xfb0, Enum_ov017_021a2fa0_4564=0xfc4};
#else
 enum {Enum_ov017_021a2fa0_4676=0x1244, Enum_ov017_021a2fa0_1500=0x5dc, Enum_ov017_021a2fa0_4696=0x1258, Enum_ov017_021a2fa0_4412=0x113c, Enum_ov017_021a2fa0_4432=0x1150, Enum_ov017_021a2fa0_4544=0x11c0, Enum_ov017_021a2fa0_4564=0x11d4};
#endif
    GameState* gameState = GameState::GetInstance();
    Struct_ov017_021a2fa0_2* zone = GetZone3D_02012fe4();
    UnloadFieldObjects_ov017_021a316c(gameResources);
    LoadZoneNPCs_ov017_021a2c14(gameResources, zone->pMapRecord_8_, zone->unknown_c_);
    LoadShip_020a6728(gameResources, zone->currentZoneID_0_);
    LoadStarflight_020aca88(gameResources, zone->currentZoneID_0_);

    unsigned int freeSize = ((SafeAllocator*)(gameResources + 0xc4))->GetMaxPossibleAllocation();
    void* block = ((SafeAllocator*)(gameResources + 0xc4))->Allocate(freeSize);
    ((SafeAllocator*)(gameResources + Enum_ov017_021a2fa0_4676))->CreateTypeA(block, freeSize);
    ((TextureArena*)((struct TextureVRAMArea_02015ef4_5*)(gameResources + Enum_ov017_021a2fa0_1500)))->CreateDescendant((TextureArena*)((struct TextureVRAMArea_02015ef4_5*)(gameResources + Enum_ov017_021a2fa0_4696)));

    Struct_ov017_021a2fa0* grottoEntrance = &zone->grottoEntrance_2664_;
    func_0208f588(grottoEntrance, gameResources + Enum_ov017_021a2fa0_4676, (char*)(gameResources + Enum_ov017_021a2fa0_4696));

    GrottoStruct* grotto = gameState->GetGrottoStruct();
    if (grotto->unknown_0[0] != 0
        && (grotto->activeMapData.GetDiscoveryState() == DiscoveryState_Discovered
            || grotto->activeMapData.GetDiscoveryState() == DiscoveryState_Cleared)
        && *(int*)&grotto->entranceZoneId == zone->currentZoneID_0_) {
        grottoEntrance->unknown_b6_ = 1;
        ShowGrottoEntrance_0208f748(grottoEntrance, 0);
    } else {
        grottoEntrance->unknown_b6_ = 0;
    }

    freeSize = ((SafeAllocator*)(gameResources + Enum_ov017_021a2fa0_4676))->GetMaxPossibleAllocation();
    block = ((SafeAllocator*)(gameResources + Enum_ov017_021a2fa0_4676))->Allocate(freeSize);
    ((SafeAllocator*)(gameResources + Enum_ov017_021a2fa0_4412))->CreateTypeA(block, freeSize);
    ((TextureArena*)((struct TextureVRAMArea_02015ef4_5*)(gameResources + Enum_ov017_021a2fa0_4696)))->CreateDescendant((TextureArena*)((struct TextureVRAMArea_02015ef4_5*)(gameResources + Enum_ov017_021a2fa0_4432)));
    LoadZoneMonsterModelTemplates_ov017_021a28a8(gameResources);

    freeSize = ((SafeAllocator*)(gameResources + Enum_ov017_021a2fa0_4412))->GetMaxPossibleAllocation();
    block = ((SafeAllocator*)(gameResources + Enum_ov017_021a2fa0_4412))->Allocate(freeSize);
    ((SafeAllocator*)(gameResources + Enum_ov017_021a2fa0_4544))->CreateTypeA(block, freeSize);
    ((TextureArena*)((struct TextureVRAMArea_02015ef4_5*)(gameResources + Enum_ov017_021a2fa0_4432)))->CreateDescendant((TextureArena*)((struct TextureVRAMArea_02015ef4_5*)(gameResources + Enum_ov017_021a2fa0_4564)));

    Struct_ov017_021a2fa0_3* party = (Struct_ov017_021a2fa0_3*)GetParty_02010828(gameState);
    if (party->unknown_f7d_ != 0) {
        QueueNPCCompanionLoad_ov017_021913d0(gameResources, party->unknown_f7d_);
    } else {
        func_ov017_021ce494();
    }
}

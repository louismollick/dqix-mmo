#include <globaldefs.h>
#include "std_library_functions.h"
#include "Graphics/LightingInfo.h"
#include "World/ZoneFeatures.h"
#include "Graphics/AtmosphericEffect.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02094d00 func_02096950
#endif

#if defined(jpn)
enum { Enum_020134e0_0 = 0x20, Enum_020134e0_0_2 = 0x40 };
#else
enum { Enum_020134e0_0 = 0, Enum_020134e0_0_2 = 0 };
#endif

struct Struct_020134e0_2;
extern "C" void func_02094d00(Struct_020134e0_2*);
extern "C" void ReleaseZoneSprites_02012fa4(char* sprites);
extern "C" void func_020982b4(void* arg0);
extern "C" unsigned char GetGameMode_0200fb9c(char* gameState);
extern "C" int GetTitleState_0201201c(void* gameState);
struct GameState_02000c9c_12;
extern "C" unsigned char GetRequestedMovie_020115a8(GameState_02000c9c_12*);

// USA: ResetZone_020134e0
extern "C" ARM void ResetZone_020134e0(char* zone) {
    void* gameState = GameState::GetInstance();

    *(short*)(zone + 0x0) = 0;
    *(short*)(zone + 0x2) = 0;
    *(short*)(zone + 0x4) = 0;
    *(int*)(zone + 0x424 + Enum_020134e0_0) = 0;
    *(int*)(zone + 0x8) = 0;
    *(int*)(zone + 0x4c + Enum_020134e0_0) = 0;
    *(int*)(zone + 0x68 + Enum_020134e0_0) = 0;
    *(int*)(zone + 0x50 + Enum_020134e0_0) = 0;
    *(char*)(zone + 0x476 + Enum_020134e0_0) = 0;
    *(char*)(zone + 0x477 + Enum_020134e0_0) = 0;
    *(int*)(zone + 0x82c + Enum_020134e0_0) = 0;
    *(char*)(zone + 0x830 + Enum_020134e0_0) = 0;
    *(int*)(zone + 0x428 + Enum_020134e0_0) = 1;
    *(int*)(zone + 0x838 + Enum_020134e0_0) = 0;
    *(int*)(zone + 0x83c + Enum_020134e0_0) = 0;
    *(char*)(zone + 0x42c + Enum_020134e0_0) = 0;
    *(int*)(zone + 0x41c + Enum_020134e0_0) = 0;
    *(int*)(zone + 0x418 + Enum_020134e0_0) = 0;
    *(int*)(zone + 0x478 + Enum_020134e0_0) = 0;
    *(int*)(zone + 0x47c + Enum_020134e0_0) = 0;
    *(char*)(zone + 0x834 + Enum_020134e0_0) = 0;
    *(char*)(zone + 0x23b8 + Enum_020134e0_0) = 0;
    *(char*)(zone + 0x23b9 + Enum_020134e0_0) = 0;
    *(int*)(zone + 0x420 + Enum_020134e0_0) = 0;
    *(char*)(zone + 0x23bc + Enum_020134e0_0) = 0;
    *(int*)(zone + 0x276c + Enum_020134e0_0_2) = -1;
    *(int*)(zone + 0x2770 + Enum_020134e0_0_2) = 0;
    *(char*)(zone + 0x831 + Enum_020134e0_0) = 0;
    *(char*)(zone + 0x832 + Enum_020134e0_0) = 0;
    *(char*)(zone + 0x833 + Enum_020134e0_0) = 0;
    *(char*)(zone + 0x281f + Enum_020134e0_0_2) = 0;
    *(char*)(zone + 0x2820 + Enum_020134e0_0_2) = 0;
    *(short*)(zone + 0x27d6 + Enum_020134e0_0_2) = 0;
    *(char*)(zone + 0x23bb + Enum_020134e0_0) = -1;

    func_0201e248((Struct_020134e0*)(zone + 0x6c + Enum_020134e0_0));
    ((AtmosphericEffectSet*)(zone + 0xf4 + Enum_020134e0_0))->Reset();
    ((LightingInfo*)(zone + 0x10c + Enum_020134e0_0))->Initialize();
    ((SafeAllocator*)(zone + 0x54 + Enum_020134e0_0))->ResetAllocatorPointer();
    ((SafeAllocator*)(zone + 0x2730 + Enum_020134e0_0_2))->ResetAllocatorPointer();
    ((Model3D*)(zone + 0x498 + Enum_020134e0_0))->Clear();
    ((Model3D*)(zone + 0x544 + Enum_020134e0_0))->Clear();
    func_02094d00((Struct_020134e0_2*)(zone + 0x2724 + Enum_020134e0_0_2));

    *(int*)(zone + 0x27c4 + Enum_020134e0_0_2) = 0;
    *(int*)(zone + 0x27b8 + Enum_020134e0_0_2) = 0;
    *(int*)(zone + 0x27bc + Enum_020134e0_0_2) = 0xa000;
    *(int*)(zone + 0x27c0 + Enum_020134e0_0_2) = 0;
    *(int*)(zone + 0x820 + Enum_020134e0_0) = 0;
    ReleaseZoneSprites_02012fa4(zone + 0x600 + Enum_020134e0_0);
    memset(zone + 0x27dc + Enum_020134e0_0_2, 0, 0x40);

    *(char*)(zone + 0x281c + Enum_020134e0_0_2) = 0;
    *(char*)(zone + 0x2744 + Enum_020134e0_0_2) = 0;
    *(char*)(zone + 0x2745 + Enum_020134e0_0_2) = 1;
    *(char*)(zone + 0x2746 + Enum_020134e0_0_2) = 0;
    *(short*)(zone + 0x2748 + Enum_020134e0_0_2) = 0;
    *(int*)(zone + 0x274c + Enum_020134e0_0_2) = 1;
    *(int*)(zone + 0x2750 + Enum_020134e0_0_2) = 1;

    if (GetGameMode_0200fb9c((char*)gameState) != 5) {
        *(short*)(zone + 0x27d8 + Enum_020134e0_0_2) = 0;
        *(short*)(zone + 0x27da + Enum_020134e0_0_2) = 0;
    }
    *(char*)(zone + 0x281d + Enum_020134e0_0_2) = 0;
    *(char*)(zone + 0x281e + Enum_020134e0_0_2) = 0;
    if (GetRequestedMovie_020115a8((GameState_02000c9c_12*)gameState) != 0) {
        return;
    }

    if (GetTitleState_0201201c(gameState) == 5 || GetGameMode_0200fb9c((char*)gameState) == 4 ||
        GetGameMode_0200fb9c((char*)gameState) == 2) {
        func_020982b4(zone + 0x840 + Enum_020134e0_0);
        *(short*)(zone + 0x27b4 + Enum_020134e0_0_2) = 2;
        *(short*)(zone + 0x27b6 + Enum_020134e0_0_2) = 0;
        *(short*)(zone + 0x2784 + Enum_020134e0_0_2) = 0;
        *(short*)(zone + 0x2786 + Enum_020134e0_0_2) = 0x76c;
        *(char*)(zone + 0x2788 + Enum_020134e0_0_2) = 0;
        *(int*)(zone + 0x2780 + Enum_020134e0_0_2) = 0;
        *(int*)(zone + 0x2794 + Enum_020134e0_0_2) = 0x50;
        *(char*)(zone + 0x27d0 + Enum_020134e0_0_2) = 0;
        *(int*)(zone + 0x2774 + Enum_020134e0_0_2) = 0x19000;
        *(int*)(zone + 0x2778 + Enum_020134e0_0_2) = 0x199;
        *(int*)(zone + 0x277c + Enum_020134e0_0_2) = 0x38ccc;
    }
}

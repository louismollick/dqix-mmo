#include <globaldefs.h>
#include "World/Zone3D.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"

#if defined(jpn)
#define func_02011584 func_020112f4
#endif

extern "C" void* GetZone3D_02012fe4(void);
extern "C" int GetScriptValueAsInt_ov017_021d60f4(void* value);
extern "C" void* GetScriptValueAsString_ov017_021d612c(void* value);
extern "C" void* GetZoneAndSavedCamera_02010768(void* gameState);
extern "C" void* func_02011584(void* arg0);
struct MapList_0201cb60_2;
struct MapListEntry_0201cb60;
extern "C" MapListEntry_0201cb60* FindMapListEntryByShortName_0209998c(MapList_0201cb60_2* mapList, const char* mapShortName);
extern "C" void InitZone_02013718(char* zone, int allocator, int textureArena);

struct Struct_ov001_02163b14 {
#if defined(jpn)
    char unknown_0_[0x6c];
#else
    char unknown1_0_[0x4c];
#endif
    SafeAllocator* unknown_4c_;
    int unknown_50_;
};

// USA: func_ov001_02163b14
extern "C" ARM int func_ov001_02163b14(void* arg0) {
    GameState* var0 = GameState::GetInstance();
    struct Struct_ov001_02163b14* var1 = (struct Struct_ov001_02163b14*)GetZone3D_02012fe4();
    void* var2 = GetZoneAndSavedCamera_02010768(var0);
    int var3 = *(int*)arg0;
    int var4 = -1;
    if (var3 == 0) {
        var4 = GetScriptValueAsInt_ov017_021d60f4(arg0);
    } else if (var3 == 2) {
        var4 = (int)GetScriptValueAsString_ov017_021d612c(arg0);
        if (var4 == 0) return 0;
        void* var5 = func_02011584(var0);
        struct MapListEntry_0201cb60* var6 = FindMapListEntryByShortName_0209998c((struct MapList_0201cb60_2*)var5, (const char*)var4);
        if (var6 == 0) return 0;
        var4 = *(unsigned short*)var6;
    }
    if (var4 < 0) return 0;

    SafeAllocator* var7 = var1->unknown_4c_;
    int var8 = var1->unknown_50_;

#if defined(jpn)
    void* var9 = var7->Allocate(0x2864);
#else
    void* var9 = var7->Allocate(0x2824);
#endif
    if (var9 == 0) return 0;

    SafeAllocator* var10 = (SafeAllocator*)var7->Allocate(0x14);
    unsigned int var11 = var7->GetMaxPossibleAllocation();
    void* var12 = var7->Allocate(var11);
    var10->CreateTypeA(var12, var11);

    InitZone_02013718((char*)var9, (int)var10, var8);
    ((Zone3D*)var9)->SwitchZone(var4, 0);

    *(void**)var2 = var9;
    return 1;
}

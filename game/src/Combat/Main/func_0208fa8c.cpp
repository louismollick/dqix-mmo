#include <globaldefs.h>

#include "GameState/GameState.h"
#include "Grotto/Main/DetailedTreasureMapData.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_0208fa8c { unsigned short zoneId_0_; };
struct Struct_0208fa8c_2 {
#if defined(jpn)
    char unknown_0_[0x280];
#else
    char unknown1_0_[0x260];
#endif
    unsigned char isNamePopupSkipped_260_;
};
extern "C" void* GetZoneEntry_0200fd0c(GameState*);
extern "C" int func_0201b588(int);
extern "C" void func_02027ad8(int, int);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" {
int* func_0202ae18();
Struct_0208fa8c* GetZone3D_02012fe4();
void ReleaseFileTablesForSpace_020a0cc4(int);
void func_020a3720();
void func_020a395c();
void LoadFileTables_020a0c0c();
int IsLocalWirelessGuest_0202c540(int*);
}
void ExportDetailedTreasureMapData(const TreasureMapMetadata*, DetailedTreasureMapData*, bool, const unsigned char*);

// USA: UpdateActiveGrottoForZoneChange_0208fa8c
extern "C" ARM void UpdateActiveGrottoForZoneChange_0208fa8c(DetailedTreasureMapData* activeGrotto) {
    Struct_0208fa8c* zoneEntry;
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    int* wireless = func_0202ae18();
    zoneEntry = (Struct_0208fa8c*)GetZoneEntry_0200fd0c(gameState);
    GrottoStruct* grotto = gameState->GetGrottoStruct();
    int destinationZoneId;
    void* subScreenDisplay = gameResources->unknown_ptr_36d0;
    Struct_0208fa8c* zone = GetZone3D_02012fe4();
    destinationZoneId = zoneEntry->zoneId_0_;
    int currentZoneId = zone->zoneId_0_;
    if (func_0201b588(destinationZoneId) && !func_0201b588(currentZoneId) &&
        (currentZoneId < 30000 || currentZoneId > 39999)) {
        activeGrotto->Clear();
        ReleaseFileTablesForSpace_020a0cc4(0x2000);
        func_020a3720();
        ExportDetailedTreasureMapData(&grotto->activeMapData, activeGrotto, true, 0);
        func_020a395c();
        LoadFileTables_020a0c0c();
        if (!grotto->unknown_0[0]) ((Struct_0208fa8c_2*)activeGrotto)->isNamePopupSkipped_260_ = 1;
        grotto->unknown_0[1] = 0;
        if (IsLocalWirelessGuest_0202c540(wireless)) grotto->activeMapLevel = activeGrotto->GetLevel();
        if (subScreenDisplay && currentZoneId) func_02027ad8((int)subScreenDisplay, activeGrotto->discoveryState_ == 3);
    } else if (!func_0201b588(destinationZoneId) && func_0201b588(currentZoneId) &&
               (destinationZoneId < 30000 || destinationZoneId > 39999)) {
        if (IsLocalWirelessOn_0202b7d8(wireless) && IsLocalWirelessGuest_0202c540(wireless) && !grotto->unknown_0[1])
            grotto->unknown_0[1] = 0;
        else grotto->unknown_0[1] = 1;
        if (subScreenDisplay) func_02027ad8((int)subScreenDisplay, 0);
    }
}

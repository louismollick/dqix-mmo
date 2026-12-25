#include <globaldefs.h>

#if defined(jpn)
enum { Enum_02013e18_956 = 0x3dc };
#else
enum { Enum_02013e18_956 = 0x3bc };
#endif

#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "World/ZoneChest.h"
#include "Graphics/LightingManager.h"
#include "Resource/GameResources.h"
#include "GameState/GameState.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_0201b5b0 func_0201b328
#endif

extern "C" {
    int FinishZoneMapListLoad_02013fb4(void*);
    int _ZN6Zone3D27FinishZoneAMDJLoad_020146fcEv(void*);
    int FinishZoneAtmosphericEffectsLoad_0201498c(void*);
    int SetUpGrottoZoneExits_0201a600(void*);
    void func_02017a94(Zone3D*);
    int func_0201b5b0(int);
    int func_0201b5d8(int);
    void Set3DClearColorAndDepth_020c5588(int, int, int, int, int);
    void SetChestModelsDiffuseColor_02018f30(unsigned char*);
    void func_020181fc(void*);
    int GetFollowCamera_020100f8(char const*);
}

// USA: UpdateZoneLoad_02013e18
extern "C" ARM int UpdateZoneLoad_02013e18(Zone3D* zone)
{
    if (zone->unknown_424_ == 0)
        return 1;

    if (!FinishZoneMapListLoad_02013fb4(zone))
        return 0;

    if (!FinishZoneAMBLLoad_02014108(zone))
        return 0;

    if (!FinishZoneATSAMBLLoad_02014c04(zone))
        return 0;

    if (!FinishZoneAMDJLoad_020146fc(zone))
        return 0;

    if (!FinishZoneAtmosphericEffectsLoad_0201498c(zone))
        return 0;

    int zoneId = zone->pUnknownStruct_8_->unknown_0_;

    if (func_0201b5b0(zoneId))
    {
        BuildGrottoTileMap_02019728(zone, zoneId % 20, 0, 0, 0);
        SetUpGrottoZoneExits_0201a600(zone);
    }
    else if (func_0201b5d8(zoneId))
    {
        SetUpGrottoZoneExits_0201a600(zone);
    }

    LightingManager* lightingManager = LightingManager::GetInstance();
    lightingManager->ProcessZoneChange(zone);

    int lightingIndexOverride = lightingManager->lightingIndexOverride_;
    int lightingIndex = lightingManager->timeOfDayIndex_;
    if (lightingIndexOverride)
        lightingIndex = lightingIndexOverride;

    int clearColor;
    if (zone->lighting_.maybeMode_ == 1)
        clearColor = zone->lighting_.basic_.backgroundColor[lightingIndex];
    else
        clearColor = zone->lighting_.advanced_.backgroundColor[lightingIndex];

    Set3DClearColorAndDepth_020c5588(clearColor, 0x10, 0x7fff, 0, 0);

    GameResources* gameResources = GetGameResources();
    int var6 = (unsigned int)((unsigned char*)zone->pUnknownStruct_8_)[0xe] << 24 >> 31;
    if (!var6)
        SetFlags04(gameResources, 0x800);
    else
        ClearFlags04(gameResources, 0x800);

    SetChestModelsDiffuseColor_02018f30((unsigned char*)zone);
    func_020181fc(zone);
    (void)GetFollowCamera_020100f8((char const*)GameState::GetInstance());

    zone->unk_830[1] = (char)lightingManager->timeOfDayIndex_;
    zone->unk_830[2] = 0;
    zone->unknown_424_ = 0;

    unsigned char* zoneTail = (unsigned char*)zone + 0x2000;
    zoneTail[Enum_02013e18_956] = 1;
    MarkDoorEntries_02018ab8(zone);
    func_02017a94(zone);
    return 1;
}

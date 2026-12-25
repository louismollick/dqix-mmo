#if defined(jpn)
enum { Enum_ov017_0219bddc_2112 = 0x860 };
#else
enum { Enum_ov017_0219bddc_2112 = 0x840 };
#endif

#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif


extern "C" void* func_0202ae18(void);
extern "C" void* func_0205ec34(void);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
struct Struct_020ad4c4;
extern "C" int func_020ad4c4(struct Struct_020ad4c4* arg0);
extern "C" int func_02098080(void* arg0);
struct Struct_02039df4;
extern "C" int func_0206e558(void* arg0);
extern "C" int SyncDayTimerWithHost_ov017_0219c774(int zoneMap, int isTimeOfDayChangeAllowed, int arg2);

// USA: IsGuestZoneReloadNeeded_ov017_0219bddc
extern "C" ARM int IsGuestZoneReloadNeeded_ov017_0219bddc(unsigned char* isQuestersRestLevelApplied) {
    GetGameResources();
    GameState* gameState = GameState::GetInstance();
    void* wireless = func_0202ae18();
    void* flagManager = func_0205ec34();
    void* zone = GetZone3D_02012fe4();
    GameObject* hostProtagonist = gameState->GetGameObjectByIndex(0);
    GameObject* protagonist = gameState->GetProtagonist();

    if (IsNotLocalWirelessGuest_0202c508(wireless) != 0) {
        return 0;
    }
    if (hostProtagonist == NULL) {
        return 0;
    }
    if (protagonist == NULL) {
        return 0;
    }

    int isReloadNeeded = 0;
    if (func_020ad4c4((struct Struct_020ad4c4*)zone) != 0) {
        isReloadNeeded = 1;
        goto end;
    }
    if (func_02098080((char*)zone + Enum_ov017_0219bddc_2112) != 0) {
        isReloadNeeded = 1;
        isQuestersRestLevelApplied[0] = (unsigned char)isReloadNeeded;
        goto end;
    }

    unsigned short hostZoneId = ((Object3D*)((struct Struct_02039df4*)hostProtagonist))->GetField06();
    unsigned short protagonistZoneId = ((Object3D*)((struct Struct_02039df4*)protagonist))->GetField06();
    if (hostZoneId != protagonistZoneId) {
        return isReloadNeeded;
    }

    if (func_0206e558(flagManager) != 0) {
        isReloadNeeded = 1;
    }
    if (SyncDayTimerWithHost_ov017_0219c774(*(int*)((char*)zone + 8), 0, 0) != 0) {
        isReloadNeeded = 1;
    }

end:
    return isReloadNeeded;
}

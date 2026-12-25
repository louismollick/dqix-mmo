#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/Main/CopyRecord0200fbb4.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_0208fa8c { unsigned short zoneId_0_; unsigned short previousZoneId_2_; };
struct Struct_02097cac {
    unsigned short zoneId_0_;
    char unknown_2_[0x63];
    unsigned char isQuestersRestLevelApplied_65_;
};
struct Struct_02097cac_2 {
    char unknown_0_[0x1b3c];
    unsigned int unknown_1b3c_;
};

extern "C" void* func_0202ae18();
extern "C" Struct_0208fa8c* GetZone3D_02012fe4();
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" void* GetZoneEntry_0200fd0c(GameState* gameState);
extern "C" int IsQuestersRestZone_020981e4(int questersRest, int zoneId);
extern "C" int func_02098240(int arg0, int arg1);
extern "C" int IsQuestersRestLobbyZone_02098210(int questersRest, int zoneId);
extern "C" void func_020989cc(Struct_02097cac_2* arg0);
extern "C" void func_ov017_021d3e3c(unsigned char arg0);

#define FLAG130(obj) (*(int*)(*(void**)((char*)(obj) + 0x130)))

// USA: ApplyQuestersRestLevelToZoneEntry_02097cac
extern "C" ARM void ApplyQuestersRestLevelToZoneEntry_02097cac(Struct_02097cac_2* questersRest) {
    void* wireless = func_0202ae18();
    GameState* gameState = GameState::GetInstance();
    Struct_02097cac* zoneEntry = (Struct_02097cac*)GetZoneEntry_0200fd0c(gameState);
    Struct_0208fa8c* zone = GetZone3D_02012fe4();
    int destinationZoneId = zoneEntry->zoneId_0_;
    GameObject* protagonist;
    int currentZoneId = zone->zoneId_0_;

    if (!IsQuestersRestZone_020981e4((int)questersRest, destinationZoneId) &&
        !IsQuestersRestZone_020981e4((int)questersRest, currentZoneId)) return;

    protagonist = gameState->GetProtagonist();

    if (IsQuestersRestLobbyZone_02098210((int)questersRest, destinationZoneId) &&
        (!IsQuestersRestLobbyZone_02098210((int)questersRest, currentZoneId) || zoneEntry->isQuestersRestLevelApplied_65_ != 0)) {
        if (IsNotLocalWirelessGuest_0202c508(wireless) != 0 && (FLAG130(protagonist) & 1) == 0) {
            func_020989cc(questersRest);
        }
        int questersRestLevel = questersRest->unknown_1b3c_;
        func_ov017_021d3e3c(questersRestLevel);
        switch (questersRestLevel) {
            case 1:
            case 2: zoneEntry->zoneId_0_ = 0xc3b5; break;
            case 3:
            case 4: zoneEntry->zoneId_0_ = 0xc419; break;
            case 5: zoneEntry->zoneId_0_ = 0xc47d; break;
            case 6: zoneEntry->zoneId_0_ = 0xc4e1; break;
        }
        SetZoneEntry_0200fcfc(gameState, zoneEntry);
    } else {
        if (IsLocalWirelessGuest_0202c540(wireless) == 0 || zoneEntry->isQuestersRestLevelApplied_65_ == 0) return;
        int hostQuestersRestLevel = questersRest->unknown_1b3c_;
        if (!IsQuestersRestZone_020981e4((int)questersRest, destinationZoneId)) return;
        if (func_02098240((int)questersRest, destinationZoneId)) return;
        if (destinationZoneId == 0xc3bb) return;
        if (destinationZoneId == 0xc3bc) return;
        if (destinationZoneId == 0xc3bd) return;
        if (destinationZoneId == 0xc3be) return;
        int roomNumber = zoneEntry->zoneId_0_ % 100;
        int baseZoneId = roomNumber + 0xc350;
        switch (hostQuestersRestLevel) {
            case 1:
            case 2: zoneEntry->zoneId_0_ = (unsigned short)(baseZoneId + 0x64); break;
            case 3:
            case 4: zoneEntry->zoneId_0_ = (unsigned short)(baseZoneId + 0xc8); break;
            case 5: zoneEntry->zoneId_0_ = (unsigned short)(baseZoneId + 0x12c); break;
            case 6: zoneEntry->zoneId_0_ = (unsigned short)(baseZoneId + 0x190); break;
        }
    }
}

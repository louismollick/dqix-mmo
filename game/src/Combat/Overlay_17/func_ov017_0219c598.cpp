#if defined(jpn)
enum { Enum_ov017_0219c598_108 = 0x8c };
#else
enum { Enum_ov017_0219c598_108 = 0x6c };
#endif

#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

extern "C" void* GetZone3D_02012fe4(void);
int fix32ReduceAngle0To2Pi(int angle);
extern "C" void func_020399b0(GameObject* arg0, unsigned short arg1, int* arg2, int arg3);

extern "C" void* GetZoneEntry_0200fd0c(GameState* gameState);
extern "C" unsigned char IsOnLadder_02039d7c(char* object);
struct Vector3i;

struct Struct_0201e80c;
struct Struct_0201e820;
struct Struct_0201e80c_2 { int unknown_0_; int unknown_4_; int unknown_8_; };
extern "C" Struct_0201e80c_2 GetZoneDefaultPosition_0201e80c(Struct_0201e80c* zoneFeatures);
extern "C" int GetZoneDefaultFacing_0201e820(Struct_0201e820* zoneFeatures);

// USA: PlacePartyOnZoneEntry_ov017_0219c598
extern "C" ARM void PlacePartyOnZoneEntry_ov017_0219c598(int* requestedPosition, short* requestedFacing, int isForced) {
    GameState* gameState = GameState::GetInstance();
    unsigned char* zoneEntry = (unsigned char*)GetZoneEntry_0200fd0c(gameState);
    void* zone = GetZone3D_02012fe4();
    ((int)GetGameResources());
    unsigned char* party = (unsigned char*)GetParty_02010828(gameState);
    GameObject* currentLeader = gameState->GetUnknownGameObject();

    if (zoneEntry[0xa] != 0 && isForced == 0) {
        return;
    }
    if (zoneEntry[0x67] != 0 && IsOnLadder_02039d7c((char*)currentLeader) != 0) {
        return;
    }

    int placementPosition[3];
    int placementFacing;
    int i;
    if (requestedPosition != 0) {
        *(Vector3i*)placementPosition = *(Vector3i const*)requestedPosition;
        if (requestedFacing != 0) {
            placementFacing = *requestedFacing;
        }
    } else if (zoneEntry[0x7] != 0) {
        *(Vector3i*)placementPosition = *(Vector3i const*)((int*)(zoneEntry + 0x10));
        placementFacing = *(short*)(zoneEntry + 0x1c);
    } else {
        *(Vector3i*)placementPosition = *(Vector3i const*)((int*)&GetZoneDefaultPosition_0201e80c((Struct_0201e80c*)((char*)zone + Enum_ov017_0219c598_108)));
        placementFacing = GetZoneDefaultFacing_0201e820((Struct_0201e820*)((char*)zone + Enum_ov017_0219c598_108));
    }

    int reducedFacing = fix32ReduceAngle0To2Pi(placementFacing);

    for (i = 0; i < party[0xf7c]; i++) {
        GameObject* partyMember = gameState->GetPartyMemberByIndex((party + i)[0xf78]);
        if (partyMember != 0) {
            func_020399b0(partyMember, *(unsigned short*)zone, placementPosition, reducedFacing);
        }
    }

    if (party[0xf7d] != 0) {
        GameObject* npcCompanion = gameState->GetPartyMemberByIndex(0xce);
        if (npcCompanion != 0) {
            func_020399b0(npcCompanion, *(unsigned short*)zone, placementPosition, reducedFacing);
        }
    }
}

#include <globaldefs.h>
#include "World/ZoneLifecycle.h"
#include "GameState/GameState.h"
#include "Graphics/LightingManager.h"
#include "Resource/GameResources.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"

struct QueueNode_02015438;
struct Struct_02015438_2;
extern "C" int GetQueueHeadType_02046b24(struct QueueNode_02015438** queue);
extern "C" void UpdateBMDJEntries_02015518(void* zone, char* bmdj);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" void UpdateZoneLoad_02013e18(Zone3D* zone);
extern "C" void UpdatePotsAndBarrels_02017208(struct Struct_02015438_2* zone);
extern "C" void func_020158cc(Zone3D* arg0);
extern "C" void UpdateZoneMechanisms_020a84e0();
extern "C" void MarkZoneVisited_0201ba68(void*);
extern "C" void RunPendingZoneRequests_0201bdac(unsigned char*);

// USA: UpdateZone_02015438
extern "C" ARM void UpdateZone_02015438(Zone3D* zone) {
#if defined(jpn)
    enum { Enum_02015438_1788 = 0x4ec };
#else
    enum { Enum_02015438_1788 = 0x6fc };
#endif
    GameState* gameState = GameState::GetInstance();
    if (*(int*)&zone->unk_428[0] == 0)
        return;

    if (zone->unknown_424_ != 0) {
        UpdateZoneLoad_02013e18(zone);
        return;
    }

    char* bmdj = (char*)zone->firstBMDJStruct_41c_;
    while (bmdj != 0) {
        UpdateBMDJEntries_02015518(zone, bmdj);
        bmdj = *(char**)(bmdj + 0x54);
    }

    unsigned char controlDelay = zone->unk_830[0];
    if (controlDelay != 0) {
        controlDelay--;
        zone->unk_830[0] = controlDelay;
        if ((zone->unk_830[0] & 0xff) == 0) {
            void* protagonist = gameState->GetProtagonist();
            if (protagonist != 0) {
                if (GetQueueHeadType_02046b24(
                        *(struct QueueNode_02015438***)((char*)GetGameResources() + 0x3000 + Enum_02015438_1788)) != 4) {
                    EnablePlayerControl_020397c0(protagonist);
                }
            }
            zone->unk_830[0] = 0;
        }
    }

    UpdatePotsAndBarrels_02017208((struct Struct_02015438_2*)zone);
    func_020158cc(zone);
    LightingManager::GetInstance()->RecomputeAdvancedLighting();
    UpdateZoneMechanisms_020a84e0();
    MarkZoneVisited_0201ba68(zone);
    RunPendingZoneRequests_0201bdac((unsigned char*)zone);
    ClearMapBossDefeatOutsideGrotto_0201bfd4(zone);
}

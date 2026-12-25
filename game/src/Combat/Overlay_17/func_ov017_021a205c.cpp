#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"

struct ActiveZone_02028bac { unsigned char unknown_0_[0x318]; };
extern "C" struct ActiveZone_02028bac* GetActiveZoneByIndex_02028bac(struct ActiveZone_02028bac* zones, int index);
struct ActiveZone_020fdd44;
extern "C" struct ActiveZone_020fdd44* GetActiveZones_02027ca4(void);
extern "C" void UpdateFieldMonsterSpawn_020733d8(void* activeZone, int unused);

struct Struct_ov017_021a205c { unsigned short unknown_0_0_ : 3; unsigned short isMonsterLoadFinished_0_3_ : 1; unsigned short unknown_0_4_ : 12; };

// USA: UpdateActiveZoneMonsterSpawns_ov017_021a205c
extern "C" ARM void UpdateActiveZoneMonsterSpawns_ov017_021a205c(GameResources*) {
	GameState* gameState = GameState::GetInstance();
	struct ActiveZone_02028bac* zones = (struct ActiveZone_02028bac*)GetActiveZones_02027ca4();
	(int)BackgroundLoader::GetInstance();
	for (int i = 0; i < 4; i++) {
		gameState->GetPartyMemberByIndex(i);
		struct ActiveZone_02028bac* activeZone = GetActiveZoneByIndex_02028bac(zones, i);
		struct Struct_ov017_021a205c* zoneFlags = (struct Struct_ov017_021a205c*)((unsigned char*)activeZone + 2);
		if (zoneFlags->isMonsterLoadFinished_0_3_) {
			UpdateFieldMonsterSpawn_020733d8(activeZone, 0);
		}
	}
}

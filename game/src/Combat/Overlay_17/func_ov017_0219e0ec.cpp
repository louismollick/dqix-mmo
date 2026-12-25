#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_ov017_0219e0ec { unsigned short unknown_0_0_ : 2; unsigned short isInUse_0_2_ : 1; unsigned short unknown_0_3_ : 13; };
struct ActiveZone_02028bac { unsigned char unknown_0_[0x318]; };
extern "C" struct ActiveZone_02028bac* GetActiveZoneByIndex_02028bac(struct ActiveZone_02028bac* zones, int index);
struct ActiveZone_020fdd44;
extern "C" struct ActiveZone_020fdd44* GetActiveZones_02027ca4(void);
extern "C" void InitFieldMonster_02076a8c(void* monster);

// USA: ResetUnusedZoneMonsters_ov017_0219e0ec
extern "C" ARM void ResetUnusedZoneMonsters_ov017_0219e0ec(void*) {
	int firstMonsterIndex;
	GameState* gameState;
	struct ActiveZone_02028bac* zones;
	gameState = GameState::GetInstance();
	zones = (struct ActiveZone_02028bac*)GetActiveZones_02027ca4();
	for (int i = 0; i < 4; i++) {
		struct ActiveZone_02028bac* zone = GetActiveZoneByIndex_02028bac(zones, i);
		if (!zone) continue;
		struct Struct_ov017_0219e0ec* zoneFlags = (struct Struct_ov017_0219e0ec*)((unsigned char*)zone + 2);
		if (zoneFlags->isInUse_0_2_) continue;
		firstMonsterIndex = i * 0xc + 0x70;
		for (int j = 0; j < 0xc; j++) {
			GameObject* monster = gameState->GetMaybeFieldMonsterByIndex(j + firstMonsterIndex);
			if (monster) {
				InitFieldMonster_02076a8c(monster);
				((Object3D*)((unsigned char*)monster))->MakeHidden();
			}
		}
	}
}

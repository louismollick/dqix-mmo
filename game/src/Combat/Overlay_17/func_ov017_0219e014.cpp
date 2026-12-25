#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct ActiveZone_020fdd44;
extern "C" struct ActiveZone_020fdd44* GetActiveZones_02027ca4(void);
extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
struct LocalWireless_0202c1a4;
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(struct LocalWireless_0202c1a4* wireless);
extern "C" void InitFieldMonster_02076a8c(void* monster);

struct Struct_ov017_0219d250_8 { unsigned char unknown_0_[2]; unsigned short slotIndex_2_0_ : 2; unsigned short unknown_2_2_ : 14; };

// USA: UnloadZoneMonsters_ov017_0219e014
extern "C" ARM void UnloadZoneMonsters_ov017_0219e014(unsigned char* gameResources, Struct_ov017_0219d250_8* zone) {
	GameState* gameState = GameState::GetInstance();
	GetActiveZones_02027ca4();
	void* wireless = func_0202ae18();

	if (zone) {
		for (int i = 0; i < 0xc; i++) {
			unsigned int slotIndex = zone->slotIndex_2_0_;
			int monsterIndex = i + (slotIndex * 0xc + 0x70);
			GameObject* monster = gameState->GetMaybeFieldMonsterByIndex(monsterIndex);

			if (monster) {
				if (IsLocalWirelessOn_0202b7d8((int*)wireless) && GetOwnProtagonistObjectIndex_0202c1a4((struct LocalWireless_0202c1a4*)wireless) != 0) {
					InitFieldMonster_02076a8c(monster);
					((Object3D*)((unsigned char*)monster))->MakeHidden();
				} else {
					((Object3D*)((unsigned char*)monster))->Destroy();
				}
			}
		}
	}

	for (int i = 7; i <= 0x12; i++) {
		GameObject* modelTemplate = gameState->GetGameObjectByIndex(i);
		if (modelTemplate) {
			modelTemplate->obj3D_.Initialize();
			((Object3D*)((unsigned char*)modelTemplate))->MakeHidden();
		}
	}
}

#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Util/Random.h"

extern "C" GameObject* GetEnemyByID_ov000_021536f8(int battle, int index);
extern "C" int func_02088dd8(unsigned char* arg0);
extern "C" void func_02088e48(unsigned char* arg0, unsigned char arg1);
extern "C" void SetEnemyHasNewRageTarget_020488ac(unsigned char* enemy, int hasNewRageTarget);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" int GetBattleRecords_020ac4c0(void* records);
struct Struct_020a056c;
extern "C" void func_020a056c(struct Struct_020a056c* arg0, unsigned int arg1);
extern "C" int SetBattleRecords_020ac494(void* records);

struct Struct_ov024_021eb08c { char unknown_0_[0x10]; struct Random* pBattle_10_; };
struct Struct_ov024_021eb08c_2 {
	char unknown_0_[0x24];
	unsigned int firstRageTrigger_24_0_ : 7;
	unsigned int firstRageChance_24_7_ : 7;
	unsigned int secondRageTrigger_25_6_ : 7;
	unsigned int secondRageChance_26_5_ : 7;
	unsigned int : 4;
	unsigned char minRageTurns_28_;
	unsigned char maxRageTurns_29_;
};

static inline int inline_ov024_021eb08c(int arg0) {
	return arg0 >= 0 && arg0 <= 3;
}

// USA: TryEnrageEnemy_ov024_021eb08c
extern "C" ARM int TryEnrageEnemy_ov024_021eb08c(struct Struct_ov024_021eb08c* actionRunner, int actorIndex, int enemyIndex, unsigned int rageTrigger) {
	struct Random* random;
	GameObject* enemy = GetEnemyByID_ov000_021536f8((int)actionRunner->pBattle_10_, enemyIndex);
	if (!enemy) return 0;
	struct Struct_ov024_021eb08c_2* monsterBattleData = *(struct Struct_ov024_021eb08c_2**)((char*)enemy + 0x148);
	if (!monsterBattleData) return 0;
	if (!inline_ov024_021eb08c(actorIndex)) return 0;
	random = actionRunner->pBattle_10_;
	unsigned int chanceRoll = NextRandomMax(random, 100);
	if (!func_02088dd8((unsigned char*)enemy->currentStats_)) return 0;
	int rageTurns = NextRandomBetween(random, monsterBattleData->minRageTurns_28_, monsterBattleData->maxRageTurns_29_);
	int isEnraged = 0;
	if (rageTrigger == monsterBattleData->firstRageTrigger_24_0_) {
		if (chanceRoll < monsterBattleData->firstRageChance_24_7_) {
			func_02088e48((unsigned char*)enemy->currentStats_, (unsigned char)rageTurns);
			SetEnemyHasNewRageTarget_020488ac((unsigned char*)enemy, 1);
			isEnraged = 1;
			*(short*)((char*)enemy->currentStats_ + 0x2e) = actorIndex;
		}
	} else if (rageTrigger == monsterBattleData->secondRageTrigger_25_6_) {
		if (chanceRoll < monsterBattleData->secondRageChance_26_5_) {
			func_02088e48((unsigned char*)enemy->currentStats_, (unsigned char)rageTurns);
			SetEnemyHasNewRageTarget_020488ac((unsigned char*)enemy, 1);
			isEnraged = 1;
			*(short*)((char*)enemy->currentStats_ + 0x2e) = actorIndex;
		}
	}
	if (isEnraged && actorIndex == GetProtagonistObjectIndex_020100a8(GameState::GetInstance())) {
		char battleRecords[0xb0];
		GetBattleRecords_020ac4c0(battleRecords);
		func_020a056c((struct Struct_020a056c*)battleRecords, 1);
		SetBattleRecords_020ac494(battleRecords);
	}
	return isEnraged;
}

#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Resource/Brightness.h"
#include "Resource/Script.h"
#include "Resource/GameResources.h"

extern signed char data_ov003_02180cd0;
extern const char gEnemyAppearanceScriptPath_ov003_02180bd8[];
extern Script::OpcodeLookupEntry data_ov003_02180bc8[];

struct Struct_ov003_0217be40 {
	char unknown_0_[0x12d];
	signed char legacyBossID_12d_;
	char unknown_12e_[0x13c - 0x12e];
	int enemyAppearanceScriptLoadTaskId_13c_;
	unsigned char state_140_;
	signed char step_141_;
};

// USA: LoadEnemyAppearanceScript_ov003_0217be40
extern "C" ARM void LoadEnemyAppearanceScript_ov003_0217be40(struct Struct_ov003_0217be40* legacyBossMapGift) {
	BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
	GameResources* gameResources = GetGameResources();

	if (legacyBossMapGift->step_141_ == 0) {
		GameState::GetInstance();
		if (legacyBossMapGift->legacyBossID_12d_ >= 0) {
			data_ov003_02180cd0 = legacyBossMapGift->legacyBossID_12d_;
			legacyBossMapGift->enemyAppearanceScriptLoadTaskId_13c_ = backgroundLoader->QueueLoadFile(gEnemyAppearanceScriptPath_ov003_02180bd8, NULL);
			SetBrightness(gameResources, -16, 10);
			legacyBossMapGift->step_141_++;
		}
	} else if (legacyBossMapGift->step_141_ == 1) {
		if (backgroundLoader->GetTaskStatus(legacyBossMapGift->enemyAppearanceScriptLoadTaskId_13c_) != 0) {
			void* scriptData;
			unsigned int scriptSize;
			Script script;
			if (backgroundLoader->GetDetailedTaskStatus(legacyBossMapGift->enemyAppearanceScriptLoadTaskId_13c_) != 2) {
				backgroundLoader->RemoveTask(legacyBossMapGift->enemyAppearanceScriptLoadTaskId_13c_);
				legacyBossMapGift->state_140_ = 4;
				legacyBossMapGift->step_141_ = 0;
			}
			backgroundLoader->GetLoadedFileByID(legacyBossMapGift->enemyAppearanceScriptLoadTaskId_13c_, &scriptData, &scriptSize);
			script.Initialize();
			script.SetOpcodeLookup(data_ov003_02180bc8);
			script.Load(scriptData, scriptSize);
			script.Execute();
			legacyBossMapGift->state_140_ = 1;
			legacyBossMapGift->step_141_ = 0;
		}
	}
}

#include <globaldefs.h>
#include "Resource/ActionDataTables.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Resource/Brightness.h"
#include "NitroSDK/Graphics.h"
#include "World/ZoneLootableRecord.h"
#include "Graphics/SPRSprite.h"

#if defined(jpn)
#define func_02099950 func_0209b684
#endif

#if defined(jpn)
#define func_02013750 func_02013518
#endif

#if defined(jpn)
#define func_ov000_02160fd4 func_ov000_02162740
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_02011584 func_020112f4
#endif


#if defined(jpn)
enum { Enum_ov000_0216873c_5 = 4 };
#else
enum { Enum_ov000_0216873c_5 = 5 };
#endif

extern "C" GameResources* GetResources_0200fb8c(int* gameState);
extern "C" void ClearBattleSceneFlags_ov000_02160fbc(void* battleScene, int flags);
extern "C" void SetBattleSceneFlags_ov000_02160fa8(void* battleScene, int flags);
extern "C" int func_ov000_02160fd4(void* arg0, int arg1);
extern "C" void func_02013750(void* arg0, int arg1);
extern "C" void func_ov000_02172720(void* arg0);

extern "C" void ClearBattleActionTables_02079f9c(char* actionTables);
struct Struct_020d6f0c;
struct Struct_020d6d18_2;
extern "C" void DestroyCombatantSlotsAllocator_020d6f0c(struct Struct_020d6f0c* combatantSlots);
extern "C" void func_020d6d18(struct Struct_020d6d18_2* arg0);
extern "C" void* GetEffectManager_02057924(void);
extern "C" void RemoveEffectResource_02057f00(void* effectManager, int effectId);
extern "C" void func_ov017_021a05a8(GameResources* arg0);
extern "C" void LoadFieldIcons_ov017_0219b624(GameResources* gameResources);
extern "C" void LoadCommonFieldResources_ov017_0219ba0c(GameResources* gameResources, int isIconsOnly);
extern "C" void* func_0205ec34(void);
extern "C" unsigned short* GetZone3D_02012fe4(void);
struct Struct_02095924_2;
struct Struct_02099950;
extern "C" struct Struct_02095924_2* func_02011584(void* arg0);
extern "C" struct Struct_02099950* func_02099950(struct Struct_02095924_2* arg0, int arg1);
extern "C" void LoadZoneTriggers_0206461c(void* flagManager, struct Struct_02099950* currentMap);
extern "C" void SetBattleSceneState_ov000_02160d80(void* battleScene, int state);

extern int gBattleEffectResourceIds_ov000_0218321c[];

struct Struct_ov000_0216873c {
    int savedMainScreenLayers_0_;
    char unknown_4_[4];
    SafeAllocator allocators_8_[Enum_ov000_0216873c_5];
#if defined(jpn)
    char unknown_58_[0xe20 - 0x58];
#else
    char unknown_6c_[0xea4 - 0x6c];
#endif
    struct Struct_020d6d18_2* pCombatantSlots_ea4_;
    int unknown_ea8_;
    int step_eac_;
#if defined(jpn)
    char unknown_e2c_[0xe44 - 0xe2c];
#else
    char unknown_eb0_[0xec8 - 0xeb0];
#endif
#if defined(jpn)
    char zone_ec8_[0x371c - 0xe44];
#else
    char zone_ec8_[0x3760 - 0xec8];
#endif
#if defined(jpn)
    char battleUI_3760_[0x57f0 - 0x371c];
#else
    char battleUI_3760_[0x5600 - 0x3760];
#endif
    Struct_02012fa4 cursorSprite_5600_;
    Struct_02012fa4 otherCursorSprite_5688_;
#if defined(jpn)
    char unknown_5900_[0x793c - 0x5900];
#else
    char unknown_5710_[0x774c - 0x5710];
#endif
    SafeAllocator effectAllocator_774c_;
};

// USA: UnloadBattleResources_ov000_0216873c
extern "C" ARM void UnloadBattleResources_ov000_0216873c(struct Struct_ov000_0216873c* battleScene) {
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetResources_0200fb8c((int*)gameState);
    if (battleScene->step_eac_ == 0) {
        SetBrightness(gameResources, -16, 15);
        battleScene->step_eac_++;
        return;
    }
    if (IsBrightnessTransitionActive(gameResources)) {
        return;
    }
    ClearBattleSceneFlags_ov000_02160fbc(battleScene, 0x200);
    func_02013750(battleScene->zone_ec8_, 1);
    func_ov000_02172720(battleScene->battleUI_3760_);
    SetBattleSceneFlags_ov000_02160fa8(battleScene, 0x800);
    ClearBattleActionTables_02079f9c((char*)GetActionTables_020797dc());
    ((SPRSprite*)(&battleScene->cursorSprite_5600_))->Release();
    ((SPRSprite*)(&battleScene->otherCursorSprite_5688_))->Release();
    if (battleScene->pCombatantSlots_ea4_ != 0) {
        DestroyCombatantSlotsAllocator_020d6f0c((struct Struct_020d6f0c*)battleScene->pCombatantSlots_ea4_);
        func_020d6d18(battleScene->pCombatantSlots_ea4_);
        battleScene->pCombatantSlots_ea4_ = 0;
    }
    void* effectManager = GetEffectManager_02057924();
    for (int* effectIdEntry = gBattleEffectResourceIds_ov000_0218321c; *effectIdEntry >= 0; effectIdEntry++) {
        RemoveEffectResource_02057f00(effectManager, *effectIdEntry);
    }
    battleScene->effectAllocator_774c_.Destroy();
    for (int i = 0; i < Enum_ov000_0216873c_5; i++) {
        battleScene->allocators_8_[i].Destroy();
    }
    if (func_ov000_02160fd4(battleScene, 1)) {
        func_ov017_021a05a8(gameResources);
    }
    LoadFieldIcons_ov017_0219b624(gameResources);
#if !defined(jpn)
    LoadCommonFieldResources_ov017_0219ba0c(gameResources, 0);
#endif
    void* flagManager = func_0205ec34();
    unsigned short* zone = GetZone3D_02012fe4();
    LoadZoneTriggers_0206461c(flagManager, func_02099950(func_02011584(gameState), *zone));
    if (battleScene->savedMainScreenLayers_0_ != 0) {
        DISPCNT = (DISPCNT & ~0x1f00) | (battleScene->savedMainScreenLayers_0_ << 8);
    }
    SetBattleSceneState_ov000_02160d80(battleScene, 6);
}

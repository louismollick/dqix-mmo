#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/Brightness.h"
#include "NitroSDK/Graphics3D/Graphics3D.h"

struct Struct_020d76b8;

struct Struct_ov000_02161020 {
#if defined(jpn)
    char unknown_0_[0xe20];
#else
    char unknown1_0_[0xea4];
#endif
    Struct_020d76b8* pCombatantSlots_ea4_;
};

struct Struct_ov000_02161020_2 {
#if defined(jpn)
    char unknown_0_[0x58];
#else
    char unknown1_0_[0x38];
#endif
    unsigned short shadowColor_38_;
    char unknown_3a_[2];
    int shadowAlpha_3c_;
};

struct Struct_ov000_02161020_3 {
    char unknown_0_[0x18e];
    short shadowScale_18e_;
};

extern "C" void* GetEffectManager_02057924(void);
extern "C" Struct_ov000_02161020_2* GetZone3D_02012fe4(void);
extern "C" GameObject* GetEnemyByIndex_0200fea4(GameState* gameState, int index);
extern "C" int DrawGameObject_02032fdc(GameObject* gameObject, int isClippingApplied, int drawnPosition);
extern "C" void DrawAttachedEffects_02057ab8(void* effectManager, int objectIndex);
extern "C" void DrawShadow_0208f87c(const void* position, int color, int scale, int alpha, int polygonId);
extern "C" void MarkCombatantVisible_020d76b8(Struct_020d76b8* combatantSlots, int combatantIndex);
extern "C" void MarkCombatantHidden_020d76d8(unsigned char* combatantSlots, int combatantIndex);

// USA: DrawBattleEnemies_ov000_02161020
extern "C" ARM void DrawBattleEnemies_ov000_02161020(Struct_ov000_02161020* battleScene) {
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    void* effectManager = GetEffectManager_02057924();
    Struct_ov000_02161020_2* zone = GetZone3D_02012fe4();
    Struct_020d76b8* combatantSlots = battleScene->pCombatantSlots_ea4_;
    unsigned short shadowColor = zone->shadowColor_38_;
    for (int i = 0; i < 8; i++) {
        GameObject* enemy = GetEnemyByIndex_0200fea4(gameState, i + 0xc0);
        if (enemy == NULL) {
            continue;
        }
        if (!enemy->obj3D_.IsVisible()) {
            continue;
        }
        int isDrawn = 0;
        if (TestFlags04(gameResources, 0x200) == 0) {
            isDrawn = DrawGameObject_02032fdc(enemy, 1, isDrawn);
        }
        if (isDrawn != 0) {
            DrawAttachedEffects_02057ab8(effectManager, i + 0xc0);
            int zoneShadowAlpha = zone->shadowAlpha_3c_;
            int enemyAlpha = enemy->obj3D_.GetCombinedAlpha();
            int shadowAlpha = (int)((float)zoneShadowAlpha / 31.0f * (float)enemyAlpha);
            int polygonId = 1;
            Model3D* model = enemy->obj3D_.pModel_;
            if (model != NULL && model->rawInternalModel_ != NULL) {
                polygonId = Nitro3D_GetModelMaterialPolygonID((Nitro3DModel*)(model->rawInternalModel_), 0);
            }
            const Vector3fix& shadowPosition = enemy->obj3D_.MaybeGetShadowSource();
            DrawShadow_0208f87c(&shadowPosition, shadowColor, ((Struct_ov000_02161020_3*)enemy)->shadowScale_18e_, shadowAlpha, polygonId);
            if (combatantSlots != NULL) {
                MarkCombatantVisible_020d76b8(combatantSlots, i + 0xc0);
            }
        } else {
            if (combatantSlots != NULL) {
                MarkCombatantHidden_020d76d8((unsigned char*)combatantSlots, i + 0xc0);
            }
        }
    }
}

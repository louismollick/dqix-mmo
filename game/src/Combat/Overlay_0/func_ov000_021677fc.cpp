#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

extern "C" int IsCombatantOnBattlefield_02049ee8(unsigned char* combatant);
extern "C" int GetEnemyLineupWidthScale_ov000_021681f8(int monsterId, int enemyCount);
extern "C" int GetEnemyLineupGap_ov000_02167b5c(int lineupWidth, int enemyCount);
extern "C" void SetVector3fixComponents_ov000_02167b54(int* vec, int x, int y, int z);
extern "C" void SetCombatantLineupPosition_02049b20(unsigned char* combatant, int* position);
extern "C" void SetCombatantLineupFacing_02049bac(unsigned char* combatant, int* rotation);
extern "C" void SetCameraEnemyLineupWidth_ov000_0216f718(void* camera, int lineupWidth);
extern "C" void SetCameraEnemyLineupHeight_ov000_0216f720(void* camera, int lineupHeight);

struct Struct_ov000_021677fc_2 {
    unsigned char unknown_0_;
    unsigned char unknown_1_0_ : 4;
    unsigned char enemyGroupCount_1_4_ : 2;
    unsigned char unknown_1_6_ : 2;
    char unknown_2_[2];
    unsigned short unknown_4_;
    unsigned char unknown_6_[8];
    unsigned char enemyCount_e_0_ : 4;
    unsigned char unknown_e_4_ : 4;
    char unknown_f_[0x18 - 0xf];
};

struct Struct_ov000_021677fc_3 {
    struct Struct_ov000_021677fc_2 unknown_0_[3];
};

struct Struct_ov000_021677fc_4 {
    char unknown_0_[0x81b0];
    struct Struct_ov000_021677fc_3 unknown_81b0_;
    char unknown_81f8_[0x8de0 - 0x81b0 - sizeof(struct Struct_ov000_021677fc_3)];
    int enemyLineup_8de0_[8];
};

struct Struct_ov000_021677fc {
#if defined(jpn)
    char unknown_0_[0x218];
    struct Struct_ov000_021677fc_4* pBattle_29c_;
    char unknown_21c_[0x394 - 0x21c];
    char unknown_394_[0x57cc - 0x394];
#else
    char unknown1_0_[0x18];
    char unknown_18_[0x284];
    struct Struct_ov000_021677fc_4* pBattle_29c_;
    char unknown_2a0_[0x55dc - 0x2a0];
#endif
    int enemyLineupWidth_55dc_;
    int enemyLineupHeight_55e0_;
};

static inline int inline_ov000_021677fc(int arg0, int arg1) { return (int)(((long long)arg0 * arg1 + 0x800) >> 12); }

// USA: ArrangeEnemyLineup_ov000_021677fc
extern "C" ARM void ArrangeEnemyLineup_ov000_021677fc(Struct_ov000_021677fc* battleScene) {
    struct Struct_ov000_021677fc_2* group;
    struct Struct_ov000_021677fc_3* groups;
    int i;
    char* camera;
    GameState* gameState = GameState::GetInstance();
    GetGameResources();
    struct Struct_ov000_021677fc_4* battle = battleScene->pBattle_29c_;
    battleScene->enemyLineupWidth_55dc_ = 0;
    battleScene->enemyLineupHeight_55e0_ = 0;
#if defined(jpn)
    camera = battleScene->unknown_394_ + 0x800;
#else
    camera = battleScene->unknown_18_ + 0xc00;
#endif
    groups = &battle->unknown_81b0_;
    for (i = 0; i < groups->unknown_0_[0].enemyGroupCount_1_4_; i++) {
        group = &groups->unknown_0_[i];
        for (int j = 0; j < group->enemyCount_e_0_; j++) {
            int combatantIndex = group->unknown_6_[j] + 0xc0;
            GameObject* enemy = gameState->GetCombatantByIndex(combatantIndex);
            if (enemy != 0 && IsCombatantOnBattlefield_02049ee8((unsigned char*)enemy) != 0) {
                int isInLineup;
                struct Struct_ov000_021677fc_4* lineupBattle = battleScene->pBattle_29c_;
                int slot = 0;
                for (; slot < 8; slot++) {
                    if (combatantIndex == (lineupBattle->enemyLineup_8de0_[slot] & 0xff)) {
                        isInLineup = 1;
                        goto done;
                    }
                }
                isInLineup = 0;
done:
                if (!isInLineup) {
                    int freeSlot = -1;
                    for (int candidateSlot = 0; candidateSlot < 8; candidateSlot++) {
                        GameObject* slotEnemy = gameState->GetCombatantByIndex(battleScene->pBattle_29c_->enemyLineup_8de0_[candidateSlot] & 0xff);
                        if (slotEnemy == 0 || IsCombatantOnBattlefield_02049ee8((unsigned char*)slotEnemy) == 0) {
                            freeSlot = candidateSlot;
                            break;
                        }
                    }
                    if (freeSlot != -1) {
                        battleScene->pBattle_29c_->enemyLineup_8de0_[freeSlot] = combatantIndex;
                    }
                }
            }
        }
    }
    int enemyCount = 0;
    for (int slot = 0; slot < 8; slot++) {
        if (gameState->GetCombatantByIndex(battleScene->pBattle_29c_->enemyLineup_8de0_[slot] & 0xff) != 0) {
            enemyCount++;
        }
    }
    for (int slot = 0; slot < 8; slot++) {
        GameObject* enemy = gameState->GetCombatantByIndex(battleScene->pBattle_29c_->enemyLineup_8de0_[slot] & 0xff);
        if (enemy != 0) {
            int radius = enemy->obj3D_.GetRadius();
            int height = enemy->obj3D_.GetHeight();
            int widthScale = GetEnemyLineupWidthScale_ov000_021681f8(enemy->obj3D_.unknown_2_, enemyCount);
            battleScene->enemyLineupWidth_55dc_ += inline_ov000_021677fc(radius, widthScale);
            if (battleScene->enemyLineupHeight_55e0_ < height) {
                battleScene->enemyLineupHeight_55e0_ = height;
            }
        }
    }
    battleScene->enemyLineupHeight_55e0_ += 0x800;
    int gap = GetEnemyLineupGap_ov000_02167b5c(battleScene->enemyLineupWidth_55dc_, enemyCount & 0xff);
    battleScene->enemyLineupWidth_55dc_ += gap * (enemyCount - 1);
    int x = -(battleScene->enemyLineupWidth_55dc_ / 2);
    for (int slot = 0; slot < 8; slot++) {
        GameObject* enemy = gameState->GetCombatantByIndex(battleScene->pBattle_29c_->enemyLineup_8de0_[slot] & 0xff);
        if (enemy != 0) {
            int radius = enemy->obj3D_.GetRadius();
            int widthScale = GetEnemyLineupWidthScale_ov000_021681f8(enemy->obj3D_.unknown_2_, enemyCount);
            int width = inline_ov000_021677fc(radius, widthScale);
            int halfWidth = width / 2;
            int position[3];
            int rotation[3];
            x += halfWidth;
            SetVector3fixComponents_ov000_02167b54(position, x, 0xcc, -0x2800);
            SetCombatantLineupPosition_02049b20((unsigned char*)enemy, position);
            SetVector3fixComponents_ov000_02167b54(rotation, 0, 0, 0);
            SetCombatantLineupFacing_02049bac((unsigned char*)enemy, rotation);
            x += halfWidth;
            x += gap;
        }
    }
    SetCameraEnemyLineupWidth_ov000_0216f718(camera, battleScene->enemyLineupWidth_55dc_);
    SetCameraEnemyLineupHeight_ov000_0216f720(camera, battleScene->enemyLineupHeight_55e0_);
}

#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

struct Struct_ov000_021830b4 {
    int x_0_;
    int y_4_;
    int unknown_8_;
};

struct Struct_ov000_021675a0 {
#if defined(jpn)
    char unknown_0_[0x800];
#else
    char unknown1_0_[0x284];
    char* pBattle_284_;
    char unknown_288_[0xc00 - 0x288];
#endif
    char battleCamera_c00_[0x230];
};

struct Struct_ov000_021675a0_2 {
#if defined(jpn)
    char unknown_0_[0x218];
    char* pBattle_218_;
    char unknown_21c_[0x394 - 0x21c];
#else
    char unknown1_0_[0x18];
#endif
    struct Struct_ov000_021675a0 battleSceneView_18_;
};

extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(char* battle, short* indices, int maxCount, int filterFlags);
extern "C" int GetUnwinnableBattleKind_ov000_0215fc60(char* battle);
extern "C" void SetCombatantLineupPosition_02049b20(unsigned char* combatant, int* position);
extern "C" void SetCombatantLineupFacing_02049bac(unsigned char* combatant, int* rotation);
extern "C" void func_ov000_0216f708(void* arg0, int arg1);
extern "C" void func_ov000_0216f710(void* arg0, int arg1);

extern int gPartyLineupFacingTable_ov000_02183158[][4];
extern struct Struct_ov000_021830b4 data_ov000_021830e4;
extern struct Struct_ov000_021830b4 data_ov000_021830b4;

// USA: ArrangePartyLineup_ov000_021675a0
extern "C" ARM void ArrangePartyLineup_ov000_021675a0(struct Struct_ov000_021675a0_2* battleScene) {
    char* battle;
    char* camera;
    int memberCount;
    int x;
    int i;
    int lineupWidth;
    GameState* gameState = GameState::GetInstance();
    GetGameResources();
    short memberIndices[4];
#if defined(jpn)
    battle = battleScene->pBattle_218_;
#else
    battle = battleScene->battleSceneView_18_.pBattle_284_;
#endif
    camera = battleScene->battleSceneView_18_.battleCamera_c00_;
    memberCount = CollectPartyCombatantIndices_ov000_0215e9fc(battle, memberIndices, 4, 0);
    if (GetUnwinnableBattleKind_ov000_0215fc60(battle)) memberCount = 1;

    lineupWidth = (memberCount - 1) * 0x1800;
    x = lineupWidth / 2;
    for (i = 0; i < memberCount; i++) {
        GameObject* member = gameState->GetCombatantByIndex(memberIndices[i]);
        if (member != NULL) {
            struct Struct_ov000_021830b4 position = data_ov000_021830e4;
            struct Struct_ov000_021830b4 rotation = data_ov000_021830b4;
            position.x_0_ = x;
            rotation.y_4_ = gPartyLineupFacingTable_ov000_02183158[memberCount - 1][i];
            SetCombatantLineupPosition_02049b20((unsigned char*)member, (int*)&position);
            SetCombatantLineupFacing_02049bac((unsigned char*)member, (int*)&rotation);
        }
        x -= 0x1800;
    }
    func_ov000_0216f708(camera, lineupWidth + 0x1000);
    func_ov000_0216f710(camera, 0x1800);
}

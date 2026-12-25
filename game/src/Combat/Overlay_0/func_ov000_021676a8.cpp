#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/FormationPosition.h"

struct Struct_ov000_021676a8 {
    char unknown_0_[0x8e20];
    int turnCount_8e20_;
};

struct Struct_ov000_021676a8_2 {
#if defined(jpn)
    char unknown_0_[0x218];
#else
    char unknown1_0_[0x29c];
#endif
    Struct_ov000_021676a8* pBattle_29c_;
};

extern "C" int GetResources_0200fb8c(int* gameState);
extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(void* battle, short* indices, int maxCount, int filterFlags);
extern "C" int GetUnwinnableBattleKind_ov000_0215fc60(char* battle);
extern "C" int GetCombatantCell_020493a4(unsigned char* combatant);
extern "C" void SetCombatantCell_02049390(unsigned char* combatant, unsigned char cell);
extern "C" void SetCombatantCellPosition_02049bd4(unsigned char* combatant, int* cellPosition);
extern "C" void func_02049c60(unsigned char* arg0, int* arg1);

struct Struct_ov000_021830c0 { unsigned int components_0_[3]; };
extern unsigned char gPartyFormationCellTable_ov000_02183108[][4];
extern struct Struct_ov000_021830c0 gInitialCombatantCellPosition_ov000_021830fc;
extern struct Struct_ov000_021830c0 gPartyCombatantFacingRotation_ov000_021830c0;

static inline CellPosition_02048cf0 inline_02048e2c_2(const int& arg0) {
    return GetCellPosition_ov000_0216f74c(const_cast<int*>(&arg0));
}

// USA: PlacePartyInFormation_ov000_021676a8
extern "C" ARM void PlacePartyInFormation_ov000_021676a8(Struct_ov000_021676a8_2* battleScene) {
    GameState* gameState = GameState::GetInstance();
    GetResources_0200fb8c((int*)gameState);
    Struct_ov000_021676a8* battle = battleScene->pBattle_29c_;
    short combatantIndices[4];
    int memberCount = CollectPartyCombatantIndices_ov000_0215e9fc(battle, combatantIndices, 4, 0);
    if (GetUnwinnableBattleKind_ov000_0215fc60((char*)battle) != 0) {
        memberCount = 1;
    }
    int i;
    for (i = 0; i < memberCount; i++) {
        GameObject* combatant = gameState->GetCombatantByIndex(combatantIndices[i]);
        if (combatant != 0) {
            int cell = gPartyFormationCellTable_ov000_02183108[memberCount - 1][i];
            if (GetCombatantCell_020493a4((unsigned char*)combatant) != 0xff && battleScene->pBattle_29c_->turnCount_8e20_ != 0) {
                cell = GetCombatantCell_020493a4((unsigned char*)combatant);
            }
            CellPosition_02048cf0 cellPosition = inline_02048e2c_2(cell);
            struct Struct_ov000_021830c0 position = gInitialCombatantCellPosition_ov000_021830fc;
            struct Struct_ov000_021830c0 facingRotation = gPartyCombatantFacingRotation_ov000_021830c0;
            position.components_0_[0] = cellPosition.x_0_;
            position.components_0_[2] = cellPosition.z_4_;
            SetCombatantCell_02049390((unsigned char*)combatant, (unsigned char)(cell & 0xff));
            SetCombatantCellPosition_02049bd4((unsigned char*)combatant, (int*)&position);
            func_02049c60((unsigned char*)combatant, (int*)&facingRotation);
        }
    }
}

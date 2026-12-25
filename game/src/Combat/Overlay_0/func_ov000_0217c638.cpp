#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct MenuCursor_0205ba68;
struct MenuCursor_0205bacc;
struct MenuCursor_0205bcdc;
struct TextWindowManager_0205cf1c;

extern "C" void* GetParty_02010828(GameState*);
extern "C" void CopyPartyCommandMenuOrder_ov000_02174da4(int, void*);
extern "C" void* func_0202ae18();
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" int func_ov000_0218155c(void*);
extern "C" void* FindPartyMemberPanel_ov000_02161318(void*, int);
extern "C" void* func_02053c6c(unsigned char*);
extern "C" void DisableTouchMenuCursor_0205cf10(void*);
extern "C" void DisableKeyMenuCursor_0205cf1c(TextWindowManager_0205cf1c*);
extern "C" void EnableTouchMenuCursor_0205cef8(void*);
extern "C" void EnableKeyMenuCursor_0205cf04(void*);
extern "C" void SetMenuCursorGrid_0205ba68(MenuCursor_0205ba68*, int, int, int);
extern "C" void SetMenuCursorItemCount_0205bacc(MenuCursor_0205bacc*, int);
extern "C" void SetTouchMenuCursorIndex_0205bcdc(MenuCursor_0205bcdc*, int);
extern "C" void SetMenuCursorIndex_0205bb04(void*, int);

#if defined(jpn)
extern int data_ov000_02184294[3];
#else
extern int data_ov000_02184294[2];
#endif

struct Struct_ov000_02182a74 {
    char unknown_0_[0xf7c];
    unsigned char memberCount_f7c_;
};

struct Struct_ov000_0217c638 {
#if defined(jpn)
    char unknown_0_[0x8b4];
#else
    char unknown1_0_[0x94c];
#endif
    int tactic_94c_;
};

struct Struct_ov000_0217c638_2 {
    int unknown_0_;
    int unknown_4_;
    char unknown_8_[0x48];
};

struct Struct_ov000_0217c638_3 {
    char unknown_0_[0x1a];
    signed char actionCount_1a_;
    char unknown_1b_;
    signed char selectedEnemyIndex_1c_;
    char unknown_1d_[0x66 - 0x1d];
    short itemCount_66_;
    char unknown_68_[0x79 - 0x68];
    unsigned char lineUpMemberCount_79_;
    char unknown_7a_[0x188 - 0x7a];
    char windowManager_188_[4];
    Struct_ov000_0217c638_2 touchCursor_18c_;
    Struct_ov000_0217c638_2 keyCursor_1dc_;
#if defined(jpn)
    char unknown_22c_[0x1f98 - 0x22c];
#else
    char unknown1_22c_[0x1d60 - 0x22c];
#endif
    signed char windowStack_1d60_[8];
    signed char windowStackTop_1d68_;
    signed char cursorPositions_1d69_[7];
    char unknown_1d70_[4];
    signed char memberIndices_1d74_[8];
};

// USA: ConfigureBattleMenuCursors_ov000_0217c638
extern "C" ARM void ConfigureBattleMenuCursors_ov000_0217c638(Struct_ov000_0217c638_3* battleUI, int panelCount, int enemyTargetCount) {
    int columnCount = 1;
    int itemCount = enemyTargetCount;
    int rowCount;
    int pageCount = columnCount;
    signed char index;
#if defined(jpn)
    data_ov000_02184294[2] = panelCount;
    data_ov000_02184294[1] = enemyTargetCount;
#else
    data_ov000_02184294[1] = panelCount;
    data_ov000_02184294[0] = enemyTargetCount;
#endif
    GameState* gameState = GameState::GetInstance();
    Struct_ov000_02182a74* party = (Struct_ov000_02182a74*)GetParty_02010828(gameState);
    switch (battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_]) {
    case 1: {
        int options[4];
        itemCount = 0;
        CopyPartyCommandMenuOrder_ov000_02174da4((int)battleUI, options);
        for (int i = 0; i < 4; i++) {
            if (options[i] >= 0) itemCount++;
        }
        rowCount = itemCount;
        index = battleUI->cursorPositions_1d69_[0];
        break;
    }
    case 2: {
        void* wireless = func_0202ae18();
        rowCount = 3;
        if (IsLocalWirelessOn_0202b7d8((int*)wireless)) {
            if (GetProtagonistObjectIndex_020100a8(gameState) == 0) rowCount = 4;
        }
        itemCount = rowCount;
        index = battleUI->cursorPositions_1d69_[1];
        break;
    }
    case 3:
        itemCount = party->memberCount_f7c_;
        index = battleUI->cursorPositions_1d69_[2];
        rowCount = itemCount;
        break;
    case 5:
        itemCount = party->memberCount_f7c_;
        index = battleUI->cursorPositions_1d69_[2];
        rowCount = itemCount;
        break;
    case 6: {
        rowCount = 4;
        int categoryCount = func_ov000_0218155c(battleUI);
        itemCount = categoryCount;
        index = battleUI->cursorPositions_1d69_[5];
        if (categoryCount < 4) rowCount = categoryCount;
        pageCount = (categoryCount + 3) / 4;
        break;
    }
    case 7: {
        itemCount = battleUI->itemCount_66_;
        index = battleUI->cursorPositions_1d69_[6];
        rowCount = 4;
        if (itemCount < 4) rowCount = itemCount;
        pageCount = (itemCount + 3) / 4;
        break;
    }
    case 4: {
        columnCount = 2;
        rowCount = 3;
        int memberIndex = battleUI->memberIndices_1d74_[battleUI->cursorPositions_1d69_[2]];
        itemCount = 6;
        signed char tactic = 0;
        int isPartyMemberIndex = memberIndex >= 0 && memberIndex <= 3;
        if (isPartyMemberIndex && FindPartyMemberPanel_ov000_02161318(battleUI, memberIndex)) {
            GameObject* member = gameState->GetPartyMemberByIndex(memberIndex);
            if (member) {
                tactic = (signed char)((Struct_ov000_0217c638*)func_02053c6c((unsigned char*)member))->tactic_94c_;
            }
        }
        battleUI->cursorPositions_1d69_[3] = tactic;
        index = battleUI->cursorPositions_1d69_[3];
        break;
    }
    case 8:
        itemCount = battleUI->lineUpMemberCount_79_;
        index = battleUI->cursorPositions_1d69_[2];
        rowCount = itemCount;
        break;
    case 23:
        rowCount = battleUI->actionCount_1a_;
        index = battleUI->cursorPositions_1d69_[4];
        itemCount = rowCount;
        break;
    case 25:
        rowCount = 1;
        columnCount = itemCount;
        pageCount = rowCount;
        index = battleUI->selectedEnemyIndex_1c_;
        break;
    default:
        DisableTouchMenuCursor_0205cf10(battleUI->windowManager_188_);
        DisableKeyMenuCursor_0205cf1c((TextWindowManager_0205cf1c*)battleUI->windowManager_188_);
        return;
    }
    EnableTouchMenuCursor_0205cef8(battleUI->windowManager_188_);
    EnableKeyMenuCursor_0205cf04(battleUI->windowManager_188_);
    SetMenuCursorGrid_0205ba68((MenuCursor_0205ba68*)&battleUI->touchCursor_18c_, columnCount, rowCount, 0);
    SetMenuCursorGrid_0205ba68((MenuCursor_0205ba68*)&battleUI->keyCursor_1dc_, columnCount, rowCount, 0);
    SetMenuCursorItemCount_0205bacc((MenuCursor_0205bacc*)&battleUI->touchCursor_18c_, itemCount);
    SetMenuCursorItemCount_0205bacc((MenuCursor_0205bacc*)&battleUI->keyCursor_1dc_, itemCount);
    battleUI->touchCursor_18c_.unknown_4_ = pageCount;
    battleUI->keyCursor_1dc_.unknown_4_ = pageCount;
    SetTouchMenuCursorIndex_0205bcdc((MenuCursor_0205bcdc*)&battleUI->touchCursor_18c_, index);
    SetMenuCursorIndex_0205bb04(&battleUI->keyCursor_1dc_, index);
}

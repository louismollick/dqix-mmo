#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

extern "C" void* func_0205ec34();
struct GameState;
extern "C" void* GetParty_02010828(GameState*);
extern "C" int RemoveAcceptedQuest_0209645c(void* questManager, int questId);
struct FlagManager_0205faf4_3;
extern "C" int GetQuestState_0206e120(FlagManager_0205faf4_3*, int);
extern "C" void MarkQuestCancelled_0206e218(unsigned char*, int);
extern "C" void func_0206eb64(unsigned char*, int, int);
struct Party_02053f7c;
extern "C" int CountOwnedItem_02086aec(Party_02053f7c*, int);
extern "C" int RemoveItemFromBagsOrHeldItems_02086d88(unsigned char*, int);

struct Struct_02095d30 {
    unsigned short questId_0_0_ : 9;
    unsigned short unknown_1_1_ : 1;
    unsigned short isCancellable_1_2_ : 1;
    unsigned short flagCount_1_3_ : 5;
    unsigned short flagIndices_2_[13];
    unsigned short itemCount_1c_;
    short itemIds_1e_[5];
    struct Struct_02095d30* pNext_28_;
};

struct Struct_02095d30_2 {
    unsigned char unknown_0_[0xa4];
    struct Struct_02095d30* pCancelRecords_a4_;
};

// USA: CancelQuest_02095d30
extern "C" ARM int CancelQuest_02095d30(struct Struct_02095d30_2* questManager, int questId, int isFlagsCleared) {
    if (questManager->pCancelRecords_a4_ == 0) {
        return 0;
    }
    void* gameState = GameState::GetInstance();
    void* flagManager = func_0205ec34();
    void* party = GetParty_02010828((GameState*)gameState);
    struct Struct_02095d30* record;
    for (record = questManager->pCancelRecords_a4_; record != 0; record = record->pNext_28_) {
        if (record->questId_0_0_ != questId) {
            continue;
        }
        int isAccepted = (GetQuestState_0206e120((FlagManager_0205faf4_3*)flagManager, questId) == 2);
        if (isAccepted != 0) {
            if (!record->isCancellable_1_2_) {
                return 0;
            }
            MarkQuestCancelled_0206e218((unsigned char*)flagManager, questId);
            RemoveAcceptedQuest_0209645c(questManager, questId);
            if (isFlagsCleared != 0) {
                int i = 0;
                int isSet = 0;
                while (i < record->flagCount_1_3_) {
                    func_0206eb64((unsigned char*)flagManager, record->flagIndices_2_[i], isSet);
                    i++;
                }
            }
            int itemIndex;
            int ownedCount;
            int copyIndex = 0;
            for (itemIndex = 0; itemIndex < record->itemCount_1c_; itemIndex++) {
                short itemId = record->itemIds_1e_[itemIndex];
                if (itemId <= 0) {
                    continue;
                }
                ownedCount = CountOwnedItem_02086aec((Party_02053f7c*)party, itemId);
                for (copyIndex = 0; copyIndex < ownedCount; copyIndex++) {
                    RemoveItemFromBagsOrHeldItems_02086d88((unsigned char*)party, record->itemIds_1e_[itemIndex]);
                }
            }
            break;
        }
    }
    if (record == 0) { return 0; }
    return 1;
}

#include <globaldefs.h>
#if defined(jpn)
#define IS_JPN 1
#else
#define IS_JPN 0
#endif

#include "GameState/GameState.h"
#include "std_library_functions.h"
struct AlchemyRecipeState_020ac104 {
    short recipeId_0_;
    unsigned short isMade_2_0_ : 1;
    unsigned short isKnown_2_1_ : 1;
    unsigned short unknown_2_2_ : 14;
};
struct AlchemyRecipeEntry_020ac104_2 {
    unsigned short idAndFlags_0_;
};
struct GameState_020ac104_3 {
    unsigned char unknown_0_[IS_JPN ? 0x7884 : 0x7ac4];
    AlchemyRecipeEntry_020ac104_2 recipeEntries_7ac4_[0x1d7];
};
struct Struct_020a0434 {
    unsigned char unknown_0_[0x10];
    unsigned int unknown_10_0_ : 23;
    unsigned int unknown_12_7_ : 9;
    unsigned char unknown_14_[0xb0 - 0x14];
};
extern "C" int GetBattleRecords_020ac4c0(void*);
extern "C" void func_020a0434(Struct_020a0434*, unsigned int);
extern "C" int SetBattleRecords_020ac494(void*);
// USA: SetAlchemyRecipeStates_020ac104
extern "C" ARM int SetAlchemyRecipeStates_020ac104(int scratchBuffer, AlchemyRecipeState_020ac104* states, int count) {
    GameState_020ac104_3* gameState = (GameState_020ac104_3*)GameState::GetInstance();
    int newlyMadeCount = 0;
    AlchemyRecipeEntry_020ac104_2* recipeEntries = gameState->recipeEntries_7ac4_;
    for (int i = 0; i < count; i++) {
        AlchemyRecipeState_020ac104* state = &states[i];
        if (state->recipeId_0_ < 0) continue;
        AlchemyRecipeEntry_020ac104_2* entry = recipeEntries;
        unsigned int slotIndex = 0;
        unsigned int j;
        int recipeId = state->recipeId_0_;
        for (j = 0; j < 0x1d7; j++) {
            slotIndex = j;
            int entryRecipeId = (entry->idAndFlags_0_ & 0xfffc) >> 2;
            if (entryRecipeId <= 0) {
                if (state->isMade_2_0_ == 1) newlyMadeCount++;
                break;
            }
            if (entryRecipeId == recipeId) {
                if (!((entry->idAndFlags_0_ & 2) >> 1) && state->isMade_2_0_ == 1) newlyMadeCount++;
                break;
            }
            entry++;
        }
        AlchemyRecipeEntry_020ac104_2 updatedEntry;
        updatedEntry.idAndFlags_0_ = (recipeId << 2) | (state->isMade_2_0_ << 1) | state->isKnown_2_1_;
        memcpy(&gameState->recipeEntries_7ac4_[slotIndex], &updatedEntry, 2);
    }
    Struct_020a0434 records;
    GetBattleRecords_020ac4c0(&records);
    func_020a0434(&records, newlyMadeCount);
    SetBattleRecords_020ac494(&records);
    return 1;
}

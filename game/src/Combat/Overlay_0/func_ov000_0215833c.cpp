#include <globaldefs.h>
#include "GameState/GameState.h"

struct Random;

struct Struct_ov000_0215833c {
    char unknown_0_[0x3c];
    unsigned char unknown_3c_0_ : 6;
    unsigned char unknown_3c_6_ : 1;
    unsigned char unknown_3c_7_ : 1;
    char unknown_3d_[0x7f - 0x3d];
    unsigned char wearOffCounts_7f_[3];
};

struct Struct_ov000_0215767c_10 {
    unsigned short unknown_0_;
    char unknown_2_[7];
    unsigned char targetCount_9_;
    char unknown_a_;
    unsigned char unknown_b_0_ : 1;
    unsigned char unknown_b_1_ : 7;
};

#define SLEEP(combatant) ((struct Struct_ov000_0215833c*)(combatant)->currentStats_)

extern float data_ov000_02182ad4[];
extern float data_ov000_02182bd4[];

int NextRandomMax(struct Random* random, int max);
extern "C" int func_ov000_02156038(GameObject* arg0);
extern "C" void ClearParalysis_020882dc(void* stats);
extern "C" int IsAsleep_020882f8(unsigned char* currentStats);
extern "C" void ClearSleep_02088390(void* stats);
extern "C" int IsConfused_ov000_021543f4(GameObject* combatant);
extern "C" void ClearConfusion_020883fc(void* stats);

// USA: TryRecoverFromIncapacitatingEffect_ov000_0215833c
extern "C" ARM int TryRecoverFromIncapacitatingEffect_ov000_0215833c(struct Random* random, int actorIndex, Struct_ov000_0215767c_10* plannedAction) {
    unsigned char* wearOffCounts;
    GameObject* actor = GameState::GetInstance()->GetCombatantByIndex(actorIndex);
    if (actor == 0) {
        return 0;
    }
    if (SLEEP(actor)->unknown_3c_6_) {
        plannedAction->unknown_b_0_ = 1;
    }
    float roll = (float)NextRandomMax(random, 100) / 100.0f;
    wearOffCounts = SLEEP(actor)->wearOffCounts_7f_;

    if (func_ov000_02156038(actor)) {
        if (wearOffCounts[0] != 0) {
            int paralysisWearOffCount = wearOffCounts[0] - 1;
            float paralysisRecoveryChance = data_ov000_02182ad4[paralysisWearOffCount & 0xff];
            wearOffCounts[0] = paralysisWearOffCount;
            if (paralysisRecoveryChance > roll) {
                wearOffCounts[0] = 0;
                ClearParalysis_020882dc(actor->currentStats_);
                plannedAction->unknown_0_ = 0x384;
                plannedAction->targetCount_9_ = 0;
                return 1;
            }
        }
    } else if (IsAsleep_020882f8((unsigned char*)actor->currentStats_)) {
        if (wearOffCounts[1] != 0) {
            int sleepWearOffCount = wearOffCounts[1] - 1;
            float sleepRecoveryChance = data_ov000_02182bd4[sleepWearOffCount & 0xff];
            wearOffCounts[1] = sleepWearOffCount;
            if (sleepRecoveryChance > roll) {
                wearOffCounts[1] = 0;
                ClearSleep_02088390(actor->currentStats_);
                plannedAction->unknown_0_ = 0x385;
                plannedAction->targetCount_9_ = 0;
                return 1;
            }
        }
    } else if (IsConfused_ov000_021543f4(actor) && wearOffCounts[2] != 0) {
        int confusionWearOffCount = wearOffCounts[2] - 1;
        float confusionRecoveryChance = data_ov000_02182ad4[confusionWearOffCount & 0xff];
        wearOffCounts[2] = confusionWearOffCount;
        if (confusionRecoveryChance > roll) {
            wearOffCounts[2] = 0;
            ClearConfusion_020883fc(actor->currentStats_);
            plannedAction->unknown_0_ = 0x3aa;
            plannedAction->targetCount_9_ = 0;
            return 1;
        }
    }
    return 0;
}

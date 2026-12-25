#include <globaldefs.h>
#include "GameState/GameState.h"

struct Random;

struct Struct_ov000_02157e1c {
    char unknown_0_[0x18];
    unsigned int statusFlags_18_;
    char unknown_1c_[0x3b - 0x1c];
    unsigned char unknown_3b_0_ : 3;
    unsigned char isCoupDeGraceReady_3b_3_ : 1;
    unsigned char coupDeGraceTurnsLeft_3b_4_ : 4;
    char unknown_3c_[0x68 - 0x3c];
    unsigned char focusPocusTurns_68_;
    unsigned char restorativeRainstormTurns_69_;
    char unknown_6a_[0x7a - 0x6a];
    unsigned char soulAsylumTurns_7a_;
    char unknown_7b_;
    unsigned char knightWatchTurns_7c_;
    char unknown_7d_[0x8b - 0x7d];
    unsigned char focusPocusWearOffCount_8b_;
    unsigned char restorativeRainstormWearOffCount_8c_;
    char unknown_8d_[0x9d - 0x8d];
    unsigned char soulAsylumWearOffCount_9d_;
    char unknown_9e_;
    unsigned char knightWatchWearOffCount_9f_;
};

struct Struct_ov000_02182cb4 {
    short combatantIndices_0_[16];
};

#define TIMERS(combatant) ((struct Struct_ov000_02157e1c*)(combatant)->currentStats_)

extern Struct_ov000_02182cb4 data_ov000_02182cb4;
extern Struct_ov000_02182cb4 data_ov000_02182cd4;
extern float data_ov000_02182ad4[];
extern float data_ov000_02182bd4[];

extern "C" int CollectCombatantIndices_ov000_02153e40(struct Random* battle, short* indices, int maxCount, int filterFlags);
extern "C" void AddCombatantMessagesAction_ov000_0215cac8(struct Random* battle, short* combatantIndices, int combatantCount, short actionId,
                                    unsigned short* messageIds, unsigned char* messageCounts);
extern "C" void __clear(void* arg0, unsigned int arg1);
int NextRandomMax(struct Random* random, int max);
extern "C" void func_02088dc8(unsigned char* arg0);
extern "C" int func_ov000_0215830c(GameObject* arg0);
extern "C" void ClearFocusPocus_02088b84(unsigned char* stats);
extern "C" int func_ov000_02158324(GameObject* arg0);
extern "C" void ClearRestorativeRainstorm_02088bd4(unsigned char* stats);
extern "C" int func_ov000_02156af0(GameObject* arg0);
extern "C" void func_02089194(unsigned char* arg0);
extern "C" int func_ov000_02156b08(GameObject* arg0);
extern "C" void ClearSoulAsylum_020890a4(unsigned char* stats);
extern "C" int IsProtagonistOrProtagonistCompanion_ov000_0215fd24(int unused, int index);

static inline short inline_ov000_0215440c(short* arg0, int arg1) { return arg0[arg1]; }

// USA: UpdateRoundEndEffectWearOff_ov000_02157e1c
extern "C" ARM void UpdateRoundEndEffectWearOff_ov000_02157e1c(struct Random* battle) {
    Struct_ov000_02182cb4 wornOffTable = data_ov000_02182cb4;
    short* wornOffIndices = wornOffTable.combatantIndices_0_;
    short wornOffCount = 0;
    Struct_ov000_02182cb4 combatantTable = data_ov000_02182cd4;
    short* combatantIndices = combatantTable.combatantIndices_0_;
    int combatantCount = CollectCombatantIndices_ov000_02153e40(battle, combatantIndices, 16, 1);
    struct Struct_ov000_02157e1c* stats;
    unsigned short messageIds[40];
    unsigned char messageCounts[8];
    unsigned char messageTotal;
    int i;
    __clear(messageIds, sizeof(messageIds));
    messageTotal = 0;
    unsigned short* messageIdList = messageIds;
    __clear(messageCounts, sizeof(messageCounts));
    unsigned char* messageCountList = messageCounts;
    GameObject* combatant;
    float soulAsylumRoll = (float)NextRandomMax(battle, 100) / 100.0f;

    for (i = 0; i < combatantCount; i++) {
        short combatantIndex = inline_ov000_0215440c(combatantIndices, i);
        combatant = GameState::GetInstance()->GetCombatantByIndex(combatantIndex);
        if (combatant == 0) {
            continue;
        }
        messageCountList[wornOffCount] = 0;
        unsigned char hasWornOff = 0;
        if (TIMERS(combatant)->statusFlags_18_ & 0x20) {
            func_02088dc8((unsigned char*)combatant->currentStats_);
        }
        stats = TIMERS(combatant);

        if (func_ov000_0215830c(combatant)) {
            float focusPocusRoll = (float)NextRandomMax(battle, 100) / 100.0f;
            if (stats->focusPocusWearOffCount_8b_ != 0) {
                stats->focusPocusWearOffCount_8b_--;
                if (data_ov000_02182ad4[stats->focusPocusWearOffCount_8b_] > focusPocusRoll) {
                    stats->focusPocusWearOffCount_8b_ = 0;
                    ClearFocusPocus_02088b84((unsigned char*)combatant->currentStats_);
                    messageIdList[messageTotal] = 0x1c8;
                    messageTotal++;
                    messageCountList[wornOffCount]++;
                    hasWornOff = 1;
                }
            } else if (stats->focusPocusTurns_68_ != 0) {
                stats->focusPocusTurns_68_--;
                if (stats->focusPocusTurns_68_ == 0) {
                    stats->focusPocusTurns_68_ = 0;
                    stats->focusPocusWearOffCount_8b_ = 4;
                }
            }
        }

        if (func_ov000_02158324(combatant)) {
            float rainstormRoll = (float)NextRandomMax(battle, 100) / 100.0f;
            if (stats->restorativeRainstormWearOffCount_8c_ != 0) {
                stats->restorativeRainstormWearOffCount_8c_--;
                if (data_ov000_02182ad4[stats->restorativeRainstormWearOffCount_8c_] > rainstormRoll) {
                    stats->restorativeRainstormWearOffCount_8c_ = 0;
                    ClearRestorativeRainstorm_02088bd4((unsigned char*)combatant->currentStats_);
                    messageIdList[messageTotal] = 0x24c;
                    messageTotal++;
                    messageCountList[wornOffCount]++;
                    hasWornOff = 1;
                }
            } else if (stats->restorativeRainstormTurns_69_ != 0) {
                stats->restorativeRainstormTurns_69_--;
                if (stats->restorativeRainstormTurns_69_ == 0) {
                    stats->restorativeRainstormTurns_69_ = 0;
                    stats->restorativeRainstormWearOffCount_8c_ = 4;
                }
            }
        }

        if (func_ov000_02156af0(combatant)) {
            float knightWatchRoll = (float)NextRandomMax(battle, 100) / 100.0f;
            if (stats->knightWatchWearOffCount_9f_ != 0) {
                stats->knightWatchWearOffCount_9f_--;
                if (data_ov000_02182ad4[stats->knightWatchWearOffCount_9f_] > knightWatchRoll) {
                    stats->knightWatchWearOffCount_9f_ = 0;
                    func_02089194((unsigned char*)combatant->currentStats_);
                    messageIdList[messageTotal] = 0x249;
                    messageTotal++;
                    messageCountList[wornOffCount]++;
                    hasWornOff = 1;
                }
            } else if (stats->knightWatchTurns_7c_ != 0) {
                stats->knightWatchTurns_7c_--;
                if (stats->knightWatchTurns_7c_ == 0) {
                    stats->knightWatchTurns_7c_ = 0;
                    stats->knightWatchWearOffCount_9f_ = 1;
                }
            }
        }

        if (func_ov000_02156b08(combatant)) {
            if (stats->soulAsylumWearOffCount_9d_ != 0) {
                stats->soulAsylumWearOffCount_9d_--;
                if (data_ov000_02182bd4[stats->soulAsylumWearOffCount_9d_] > soulAsylumRoll) {
                    stats->soulAsylumWearOffCount_9d_ = 0;
                    ClearSoulAsylum_020890a4((unsigned char*)combatant->currentStats_);
                    messageIdList[messageTotal] = 0x1c6;
                    messageTotal++;
                    messageCountList[wornOffCount]++;
                    hasWornOff = 1;
                }
            } else if (stats->soulAsylumTurns_7a_ != 0) {
                stats->soulAsylumTurns_7a_--;
                if (stats->soulAsylumTurns_7a_ == 0) {
                    stats->soulAsylumTurns_7a_ = 0;
                    stats->soulAsylumWearOffCount_9d_ = 1;
                }
            }
        }

        if (TIMERS(combatant)->isCoupDeGraceReady_3b_3_) {
            TIMERS(combatant)->coupDeGraceTurnsLeft_3b_4_--;
            int coupDeGraceTurnsLeft = TIMERS(combatant)->coupDeGraceTurnsLeft_3b_4_;
            if (coupDeGraceTurnsLeft <= 0) {
                TIMERS(combatant)->isCoupDeGraceReady_3b_3_ = 0;
                if (IsProtagonistOrProtagonistCompanion_ov000_0215fd24((int)battle, combatantIndices[i])) {
                    messageIdList[messageTotal] = 0x25b;
                    messageTotal++;
                    messageCountList[wornOffCount]++;
                    hasWornOff = 1;
                }
            }
        }

        if (hasWornOff != 0) {
            wornOffIndices[wornOffCount] = combatantIndices[i];
            wornOffCount++;
        }
    }

    if (wornOffCount > 0) {
        AddCombatantMessagesAction_ov000_0215cac8(battle, wornOffIndices, wornOffCount, 0x3a8, messageIds, messageCounts);
    }
}

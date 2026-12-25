#include "GameState/BattleRecordSnapshot.h"
#include <globaldefs.h>
#include <GameState/GameState.h>

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_ov008_0218747c { char unknown_0_[0x3c]; PlayTime_020ac4f8 playTimes_3c_[2]; };
#if defined(jpn)
enum { Enum_ov008_0218747c_29956 = 0x72c4, Enum_ov008_0218747c_24 = 0x14 };
#else
enum { Enum_ov008_0218747c_29956 = 0x7504, Enum_ov008_0218747c_24 = 0x18 };
#endif
struct Struct_01ff91ac_37 { char unknown_0_[Enum_ov008_0218747c_29956]; Struct_ov008_0218747c unknown_7504_; };
struct Struct_ov008_0218747c_2 {
    char unknown_0_[0xb10];
    signed char state_b10_;
    unsigned char step_b11_;
    char unknown_b12_[6];
    unsigned int flags_b18_;
    char unknown_b1c_[Enum_ov008_0218747c_24];
    int pRecordsSummary_b34_;
    char unknown_b38_[8];
    PlayTime_020ac4f8 shownPlayTimes_b40_[2];
};
struct Struct_ov008_0218747c_3 { char unknown_0_[0x100d]; unsigned char playerCount_100d_; };
struct GameState_020103f0;
struct GameState_020104cc;
extern "C" void GetElapsedPlayTime_020103f0(GameState_020103f0*, unsigned short*, unsigned char*, unsigned char*);
extern "C" Struct_ov008_0218747c_3* func_0202ae18();
extern "C" int GetLocalWirelessState_0202ba00(int*);
extern "C" void GetElapsedMultiplayerTime_020104cc(GameState_020104cc*, unsigned short*, unsigned char*, unsigned char*);
extern "C" void AddPlayTimeHours_020ac614(PlayTime_020ac4f8*, int);
extern "C" void AddPlayTimeMinutes_020ac644(PlayTime_020ac4f8*, int);
static inline Struct_ov008_0218747c* inline_ov008_0218747c(GameState* arg0) { return &((Struct_01ff91ac_37*)arg0)->unknown_7504_; }

// USA: UpdateBattleRecordsPlayTime_ov008_0218747c
extern "C" ARM void UpdateBattleRecordsPlayTime_ov008_0218747c(Struct_ov008_0218747c_2* battleRecords, int playTimeIndex) {
    if (battleRecords->pRecordsSummary_b34_) return;
    if (battleRecords->state_b10_ == 12 && battleRecords->step_b11_ < 6) return;
    GameState* gameState = GameState::GetInstance();
    PlayTime_020ac4f8* shownTime = 0;
    Struct_ov008_0218747c* recordsBase = inline_ov008_0218747c(gameState);
    PlayTime_020ac4f8* recordedTime = 0;
    unsigned short elapsedHours = 0;
    unsigned char elapsedMinutes = 0;
    unsigned char elapsedSeconds = 0;
    PlayTime_020ac4f8* recordedPlayTime = &recordsBase->playTimes_3c_[0];
    PlayTime_020ac4f8* recordedMultiplayerTime = recordedPlayTime + 1;
    if (playTimeIndex == 0) {
        shownTime = &battleRecords->shownPlayTimes_b40_[0];
        recordedTime = recordedPlayTime;
        GetElapsedPlayTime_020103f0((GameState_020103f0*)gameState, &elapsedHours, &elapsedMinutes, &elapsedSeconds);
    } else if (playTimeIndex == 1) {
        shownTime = &battleRecords->shownPlayTimes_b40_[1];
        recordedTime = recordedMultiplayerTime;
        Struct_ov008_0218747c_3* wireless = func_0202ae18();
        int wirelessState = GetLocalWirelessState_0202ba00((int*)wireless);
        int playerCount = wireless->playerCount_100d_;
        if ((wirelessState == 5 && playerCount > 1) || wirelessState == 6) {
            GetElapsedMultiplayerTime_020104cc((GameState_020104cc*)gameState, &elapsedHours, &elapsedMinutes, &elapsedSeconds);
        } else {
            elapsedHours = 0;
            elapsedMinutes = 0;
            elapsedSeconds = 0;
        }
    }
    if (!shownTime || !recordedTime) return;
    unsigned char previousMinutes = shownTime->minutes_2_;
    ClearPlayTime_ov008_02184598(shownTime);
    AddPlayTimeHours_020ac614(shownTime, (unsigned short)(recordedTime->hours_0_ + elapsedHours));
    AddPlayTimeMinutes_020ac644(shownTime, (unsigned char)(recordedTime->minutes_2_ + elapsedMinutes));
    shownTime->seconds_3_ += (unsigned char)(recordedTime->seconds_3_ + elapsedSeconds);
    unsigned char seconds = shownTime->seconds_3_;
    if (seconds > 59) {
        unsigned char extraMinutes = seconds / 60;
        if (shownTime->hours_0_ == 9999 && shownTime->minutes_2_ + extraMinutes > 59) {
            shownTime->hours_0_ = 9999;
            shownTime->minutes_2_ = 59;
            shownTime->seconds_3_ = 59;
        } else {
            AddPlayTimeMinutes_020ac644(shownTime, extraMinutes);
            shownTime->seconds_3_ %= 60;
        }
    }
    if (shownTime->minutes_2_ != previousMinutes) {
        if (playTimeIndex == 0) battleRecords->flags_b18_ |= 0x800;
        else if (playTimeIndex == 1) battleRecords->flags_b18_ |= 0x1000;
    }
}

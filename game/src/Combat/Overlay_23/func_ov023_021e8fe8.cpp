#include "GameState/BattleRecordSnapshot.h"
#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void AddPlayTimeHours_020ac614(struct PlayTime_020ac4f8* playTime, int hours);

extern "C" void AddPlayTimeMinutes_020ac644(struct PlayTime_020ac4f8* playTime, int minutes);

struct GameState_020103f0;
extern "C" void GetElapsedPlayTime_020103f0(struct GameState_020103f0* gameState, unsigned short* hours, unsigned char* minutes, unsigned char* seconds);

struct GameState_020104cc;
extern "C" void GetElapsedMultiplayerTime_020104cc(struct GameState_020104cc* gameState, unsigned short* hours, unsigned char* minutes, unsigned char* seconds);

extern "C" void* func_0202ae18(void);
extern "C" int GetLocalWirelessState_0202ba00(int* wireless);

extern "C" int _s32_div_f(int arg0, int arg1);

// USA: GetPlayTimeWithElapsedTime_ov023_021e8fe8
extern "C" ARM struct PlayTime_020ac4f8 GetPlayTimeWithElapsedTime_ov023_021e8fe8(struct PlayTime_020ac4f8 playTime, int isMultiplayerTime) {
    GameState* gameState = GameState::GetInstance();
    struct PlayTime_020ac4f8 totalTime;
    unsigned short hours;
    unsigned char minutes;
    unsigned char seconds;

    hours = 0;
    minutes = 0;
    seconds = 0;
    totalTime.hours_0_ = 0;
    totalTime.minutes_2_ = 0;
    totalTime.seconds_3_ = 0;

    if (isMultiplayerTime == 0) {
        GetElapsedPlayTime_020103f0((struct GameState_020103f0*)gameState, &hours, &minutes, &seconds);
    } else {
        void* wireless = func_0202ae18();
        int wirelessState = GetLocalWirelessState_0202ba00((int*)wireless);
        int playerCount = *((unsigned char*)wireless + 0x100d);
        if ((wirelessState == 5 && playerCount > 1) || wirelessState == 6) {
            GetElapsedMultiplayerTime_020104cc((struct GameState_020104cc*)gameState, &hours, &minutes, &seconds);
        } else {
            hours = 0;
            minutes = 0;
            seconds = 0;
        }
    }

    AddPlayTimeHours_020ac614(&totalTime, (unsigned short)(playTime.hours_0_ + hours));
    AddPlayTimeMinutes_020ac644(&totalTime, (unsigned char)(playTime.minutes_2_ + minutes));

    totalTime.seconds_3_ = totalTime.seconds_3_ + (unsigned char)(playTime.seconds_3_ + seconds);
    unsigned char totalSeconds = totalTime.seconds_3_;
    if (totalSeconds > 0x3b) {
        unsigned char carriedMinutes = totalSeconds / 0x3c;
        if (totalTime.hours_0_ == 0x270f) {
            int totalMinutes = totalTime.minutes_2_ + carriedMinutes;
            if (totalMinutes > 0x3b) {
                totalTime.hours_0_ = 0x270f;
                totalTime.minutes_2_ = 0x3b;
                totalTime.seconds_3_ = 0x3b;
                goto done;
            }
        }
        AddPlayTimeMinutes_020ac644(&totalTime, carriedMinutes);
        totalTime.seconds_3_ = totalTime.seconds_3_ % 0x3c;
    }
done:
    return totalTime;
}

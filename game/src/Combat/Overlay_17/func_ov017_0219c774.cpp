#include <globaldefs.h>
#include "GameState/GameState.h"
#include "GameState/Overlay17DayCycle.h"
#include "Graphics/LightingManager.h"

struct Struct_ov017_0219c774 {
    unsigned char unknown_0_[12];
    unsigned char zoneType_c_0_ : 4;
    unsigned char unknown_c_4_ : 4;
};
extern "C" float func_020103e8(GameState*);
extern "C" void SetHostDayTimer_020103c8(GameState*, float);
// USA: SyncDayTimerWithHost_ov017_0219c774
extern "C" ARM int SyncDayTimerWithHost_ov017_0219c774(Struct_ov017_0219c774* zoneMap, int isTimeOfDayChangeAllowed) {
    GameState* gameState = GameState::GetInstance();
    float dayTimer = func_020103e8(gameState);
    float hostDayTimer = dayTimer;
    if (isTimeOfDayChangeAllowed && zoneMap != 0 && zoneMap->zoneType_c_0_ == 0) {
        gameState->SetDayTimer(dayTimer);
        SetHostDayTimer_020103c8(gameState, dayTimer);
        LightingManager* lightingManager = LightingManager::GetInstance();
        lightingManager->dayNightTimer_ = gameState->GetDayTimer();
        lightingManager->timeOfDayIndex_ = gameState->GetTimeOfDay();
        return 0;
    }
    int hostTimeOfDay = TimeOfDay_Night;
    if (dayTimer >= gTimeOfDayStartTimes_ov017_021d837c.eveningStartTime_8_) hostTimeOfDay = TimeOfDay_Evening;
    else if (dayTimer >= gTimeOfDayStartTimes_ov017_021d837c.dayStartTime_4_) hostTimeOfDay = TimeOfDay_Day;
    else if (dayTimer >= gTimeOfDayStartTimes_ov017_021d837c.morningStartTime_c_) hostTimeOfDay = TimeOfDay_Morning;
    int currentTimeOfDay = gameState->GetTimeOfDay();
    if (hostTimeOfDay == currentTimeOfDay) {
        int i;
        float timeOfDayEndTimes[4] = {gTimeOfDayStartTimes_ov017_021d837c.morningStartTime_c_, gTimeOfDayStartTimes_ov017_021d837c.dayStartTime_4_, gTimeOfDayStartTimes_ov017_021d837c.eveningStartTime_8_, gTimeOfDayStartTimes_ov017_021d837c.eveningStartTime_8_ + data_ov017_021d75b8.eveningDuration_10_};
        float boundaryMargin;
        i = 0;
        for (; i < 4; i++) {
            boundaryMargin = data_ov017_021d75b8.boundaryMargin_0_;
            if (timeOfDayEndTimes[i] - 2.0f * boundaryMargin < dayTimer && dayTimer < timeOfDayEndTimes[i]) {
                dayTimer = timeOfDayEndTimes[i] - 2.0f * boundaryMargin;
                hostDayTimer = timeOfDayEndTimes[i];
            }
        }
        if (gTimeOfDayStartTimes_ov017_021d837c.dayLength_14_ <= hostDayTimer) hostDayTimer = 0.0f;
        if (zoneMap == 0 || zoneMap->zoneType_c_0_ != 0) dayTimer = hostDayTimer;
    }
    if ((hostTimeOfDay + 1) % 4 == currentTimeOfDay) {
        float timeOfDayEndTimes[4] = {gTimeOfDayStartTimes_ov017_021d837c.morningStartTime_c_, gTimeOfDayStartTimes_ov017_021d837c.dayStartTime_4_, gTimeOfDayStartTimes_ov017_021d837c.eveningStartTime_8_, gTimeOfDayStartTimes_ov017_021d837c.eveningStartTime_8_ + data_ov017_021d75b8.eveningDuration_10_};
        float timeOfDayStartTimes[4] = {gTimeOfDayStartTimes_ov017_021d837c.nightStartTime_10_, gTimeOfDayStartTimes_ov017_021d837c.morningStartTime_c_, gTimeOfDayStartTimes_ov017_021d837c.dayStartTime_4_, gTimeOfDayStartTimes_ov017_021d837c.eveningStartTime_8_};
        if (timeOfDayEndTimes[hostTimeOfDay] - 2.0f * data_ov017_021d75b8.boundaryMargin_0_ < dayTimer && dayTimer < timeOfDayEndTimes[hostTimeOfDay]) {
            dayTimer = timeOfDayStartTimes[currentTimeOfDay];
            hostDayTimer = dayTimer;
        }
    }
    hostTimeOfDay = TimeOfDay_Night;
    if (dayTimer >= gTimeOfDayStartTimes_ov017_021d837c.eveningStartTime_8_) hostTimeOfDay = TimeOfDay_Evening;
    else if (dayTimer >= gTimeOfDayStartTimes_ov017_021d837c.dayStartTime_4_) hostTimeOfDay = TimeOfDay_Day;
    else if (dayTimer >= gTimeOfDayStartTimes_ov017_021d837c.morningStartTime_c_) hostTimeOfDay = TimeOfDay_Morning;
    if (hostTimeOfDay == currentTimeOfDay) isTimeOfDayChangeAllowed = 1;
    if (isTimeOfDayChangeAllowed) {
        gameState->SetDayTimer(dayTimer);
        SetHostDayTimer_020103c8(gameState, hostDayTimer);
        LightingManager* lightingManager = LightingManager::GetInstance();
        lightingManager->dayNightTimer_ = gameState->GetDayTimer();
        lightingManager->timeOfDayIndex_ = gameState->GetTimeOfDay();
    }
    return hostTimeOfDay != currentTimeOfDay;
}

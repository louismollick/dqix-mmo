#include <globaldefs.h>
#include "GameState/Overlay17DayCycle.h"

#pragma define_section initcode ".init" RX

// USA: func_ov017_021d6ed0
extern "C" __declspec(initcode) ARM void __sinit_ov017_021d6ed0(void) {
    gTimeOfDayStartTimes_ov017_021d837c.dayLength_14_ = data_ov017_021d75b8.eveningDuration_10_ +
        (data_ov017_021d75b8.unknown_14_ +
        (data_ov017_021d75b8.unknown_8_ + data_ov017_021d75b8.unknown_c_));
    float var0 = gTimeOfDayStartTimes_ov017_021d837c.nightStartTime_10_ + data_ov017_021d75b8.unknown_8_;
    float var1 = data_ov017_021d75b8.unknown_c_;
    gTimeOfDayStartTimes_ov017_021d837c.morningStartTime_c_ = var0;
    var0 += var1;
    float var2 = data_ov017_021d75b8.unknown_14_;
    gTimeOfDayStartTimes_ov017_021d837c.dayStartTime_4_ = var0;
    var0 += var2;
    gTimeOfDayStartTimes_ov017_021d837c.eveningStartTime_8_ = var0;
}

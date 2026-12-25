#include <globaldefs.h>

struct Struct_ov004_021589e8 {
    unsigned int year_0_0_ : 12;
    unsigned int month_1_4_  : 4;
    unsigned int day_2_0_  : 5;
    unsigned int hour_2_5_  : 5;
    unsigned int minute_3_2_  : 6;
};

// USA: IsDateTimeBefore_ov017_021b2090
// JPN: func_ov017_021b27b0
extern "C" ARM int IsDateTimeBefore_ov017_021b2090(Struct_ov004_021589e8 dateTime, Struct_ov004_021589e8 otherDateTime) {
    if (dateTime.year_0_0_ < otherDateTime.year_0_0_) return 1;
#if !defined(jpn)
    if (dateTime.year_0_0_ > otherDateTime.year_0_0_) return 0;
#endif
    unsigned int monthToMinute = 0;
    monthToMinute = dateTime.month_1_4_ * 1000000 + monthToMinute;
    monthToMinute = dateTime.day_2_0_ * 10000 + monthToMinute;
    monthToMinute = dateTime.hour_2_5_ * 100 + monthToMinute;
    monthToMinute = dateTime.minute_3_2_ + monthToMinute;
    unsigned int otherMonthToMinute = 0;
    otherMonthToMinute = otherDateTime.month_1_4_ * 1000000 + otherMonthToMinute;
    otherMonthToMinute = otherDateTime.day_2_0_ * 10000 + otherMonthToMinute;
    otherMonthToMinute = otherDateTime.hour_2_5_ * 100 + otherMonthToMinute;
    otherMonthToMinute = otherDateTime.minute_3_2_ + otherMonthToMinute;
    if ((int)monthToMinute < (int)otherMonthToMinute) return 1;
    return 0;
}

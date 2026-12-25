#include <globaldefs.h>

struct Struct_020cfc00 {
    unsigned int year_0_;
    unsigned int month_4_;
    unsigned int day_8_;
    int unknown_c_;
};

// USA: ComputeWeekday_020cfc00  (NitroSDK: RTC_GetDayOfWeek)
extern "C" ARM int ComputeWeekday_020cfc00(struct Struct_020cfc00* date) {
    int century;
    int year = (int)(2000 + date->year_0_);
    int month = (int)date->month_4_;
    int day = (int)date->day_8_;

    month -= 2;

    if (month < 1) {
        month += 12;
        --year;
    }

    century = year / 100;
    year %= 100;
    return ((26 * month - 2) / 10 + day + year + year / 4 + century / 4 + 5 * century) % 7;
}

#include <globaldefs.h>

#if defined(jpn)

struct Struct_ov004_021589e8 {
    unsigned int year_0_0_ : 12;
    unsigned int month_1_4_ : 4;
    unsigned int day_2_0_ : 5;
    unsigned int hour_2_5_ : 5;
    unsigned int minute_3_2_ : 6;
};

extern "C" void GetCurrentDate_020cf0fc(int* date);
extern "C" void GetCurrentTime_020cf1a8(int* time);
extern "C" int IsDateTimeBefore_ov017_021b2090(Struct_ov004_021589e8 dateTime, Struct_ov004_021589e8 otherDateTime);

// JPN: func_ov017_021b2718
extern "C" ARM int func_ov017_021b2718(Struct_ov004_021589e8 arg0) {
    Struct_ov004_021589e8 var0;
    int var2[4];
    int var1[3];
    GetCurrentDate_020cf0fc(var2);
    GetCurrentTime_020cf1a8(var1);
    var0.year_0_0_ = var2[0] + 2000;
    var0.month_1_4_ = var2[1];
    var0.day_2_0_ = var2[2];
    var0.hour_2_5_ = var1[0];
    var0.minute_3_2_ = var1[1];
    return IsDateTimeBefore_ov017_021b2090(arg0, var0);
}

#endif

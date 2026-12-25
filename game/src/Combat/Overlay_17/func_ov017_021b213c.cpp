#include <globaldefs.h>

struct Struct_ov004_021589e8 {
    unsigned int year_0_0_ : 12;
    unsigned int month_1_4_ : 4;
    unsigned int day_2_0_ : 5;
    unsigned int hour_2_5_ : 5;
    unsigned int minute_3_2_ : 6;
};

extern "C" int IsDateTimeBefore_ov017_021b2090(Struct_ov004_021589e8 dateTime, Struct_ov004_021589e8 otherDateTime);

// USA: func_ov017_021b213c
extern "C" ARM int func_ov017_021b213c(Struct_ov004_021589e8 arg0, Struct_ov004_021589e8 arg1) {
	return IsDateTimeBefore_ov017_021b2090(arg1, arg0);
}

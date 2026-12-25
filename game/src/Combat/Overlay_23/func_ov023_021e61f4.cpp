#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int CalculateAge_02098f20(int birthYear, int birthMonth, int birthDay);

struct Struct_ov023_021fd72c { int dayCounts_0_[12]; };
extern struct Struct_ov023_021fd72c data_ov023_021fd72c;

// USA: UpdateBirthDateArrowFlags_ov023_021e61f4
extern "C" ARM void UpdateBirthDateArrowFlags_ov023_021e61f4(void* profileMenu) {
#if defined(jpn)
 enum {Enum_ov023_021e61f4_5035=0x1373, Enum_ov023_021e61f4_5116=0x1454, Enum_ov023_021e61f4_5118=0x1456, Enum_ov023_021e61f4_5119=0x1457};
#else
 enum {Enum_ov023_021e61f4_5035=0x13ab, Enum_ov023_021e61f4_5116=0x13fc, Enum_ov023_021e61f4_5118=0x13fe, Enum_ov023_021e61f4_5119=0x13ff};
#endif
    struct Struct_ov023_021fd72c monthDayCounts = data_ov023_021fd72c;
    char* profileMenuBytes = (char*)profileMenu;
    *(unsigned char*)(profileMenuBytes + Enum_ov023_021e61f4_5035) = 0;

    GameState::GetInstance();

    int age = CalculateAge_02098f20(*(unsigned short*)(profileMenuBytes + Enum_ov023_021e61f4_5116), *(unsigned char*)(profileMenuBytes + Enum_ov023_021e61f4_5118), *(unsigned char*)(profileMenuBytes + Enum_ov023_021e61f4_5119));
    if (age < 0x82) *(unsigned char*)(profileMenuBytes + Enum_ov023_021e61f4_5035) |= 0x2;
    if (age > 0) *(unsigned char*)(profileMenuBytes + Enum_ov023_021e61f4_5035) |= 0x1;

    if (*(unsigned char*)(profileMenuBytes + Enum_ov023_021e61f4_5118) < 12) {
        int nextMonthAge = CalculateAge_02098f20(*(unsigned short*)(profileMenuBytes + Enum_ov023_021e61f4_5116), *(unsigned char*)(profileMenuBytes + Enum_ov023_021e61f4_5118) + 1, *(unsigned char*)(profileMenuBytes + Enum_ov023_021e61f4_5119));
        if (nextMonthAge >= 0) *(unsigned char*)(profileMenuBytes + Enum_ov023_021e61f4_5035) |= 0x4;
    }
    if (*(unsigned char*)(profileMenuBytes + Enum_ov023_021e61f4_5118) > 1) {
        int previousMonthAge = CalculateAge_02098f20(*(unsigned short*)(profileMenuBytes + Enum_ov023_021e61f4_5116), *(unsigned char*)(profileMenuBytes + Enum_ov023_021e61f4_5118) - 1, *(unsigned char*)(profileMenuBytes + Enum_ov023_021e61f4_5119));
        if (previousMonthAge <= 0x82) *(unsigned char*)(profileMenuBytes + Enum_ov023_021e61f4_5035) |= 0x8;
    }

    if (*(unsigned short*)(profileMenuBytes + Enum_ov023_021e61f4_5116) % 4 == 0) monthDayCounts.dayCounts_0_[1] = 29;
    unsigned char birthMonth = *(unsigned char*)(profileMenuBytes + Enum_ov023_021e61f4_5118);
    unsigned char birthDay = *(unsigned char*)(profileMenuBytes + Enum_ov023_021e61f4_5119);
    if (birthDay < monthDayCounts.dayCounts_0_[birthMonth - 1]) {
        int nextDayAge = CalculateAge_02098f20(*(unsigned short*)(profileMenuBytes + Enum_ov023_021e61f4_5116), birthMonth, birthDay + 1);
        if (nextDayAge >= 0) *(unsigned char*)(profileMenuBytes + Enum_ov023_021e61f4_5035) |= 0x10;
    }

    if (*(unsigned char*)(profileMenuBytes + Enum_ov023_021e61f4_5119) > 1) {
        int previousDayAge = CalculateAge_02098f20(*(unsigned short*)(profileMenuBytes + Enum_ov023_021e61f4_5116), *(unsigned char*)(profileMenuBytes + Enum_ov023_021e61f4_5118), *(unsigned char*)(profileMenuBytes + Enum_ov023_021e61f4_5119) - 1);
        if (previousDayAge <= 0x82) *(unsigned char*)(profileMenuBytes + Enum_ov023_021e61f4_5035) |= 0x20;
    }
}

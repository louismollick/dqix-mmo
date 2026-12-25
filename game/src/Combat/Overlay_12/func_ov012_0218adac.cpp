#define LOW_REGION(j, u) (u)
#include <globaldefs.h>

#include "GameState/GameState.h"
#include "std_library_functions.h"

struct Struct_ov008_02188f5c {
    unsigned int birthYear_0_0_ : 12;
    unsigned int birthMonth_1_4_ : 4;
    unsigned int birthDay_2_0_ : 5;
    unsigned int speechStyle_2_5_ : 4;
    unsigned int gender_3_1_ : 1;
    unsigned int isProfileSet_3_2_ : 1;
    unsigned int isSpeechStyleSet_3_3_ : 1;
    unsigned int isBirthDateSet_3_4_ : 1;
    unsigned int isTitleSet_3_5_ : 1;
    unsigned int isVocationTitle_3_6_ : 1;
    unsigned int isAgeShown_3_7_ : 1;
    char unknown_4_[0x78];
};

struct Struct_ov012_0218adac_2 {
    char unknown_0_[LOW_REGION(0x543c, 0x569c)];
    Struct_ov008_02188f5c unknown_569c_;
};

struct Struct_ov012_02185ab8 {
    char unknown_0_[LOW_REGION(0xd0c, 0xd28)];
    char unknown_d28_[0x60c];
    unsigned char unknown_1334_;
    char unknown_1335_[0x1374 - 0x1335];
    char* unknown_1374_;
    char unknown_1378_[LOW_REGION(0x1408 - 0x1348, 0x13b0 - 0x1378)];
    const char* unknown_13b0_;
    void* unknown_13b4_;
    unsigned int unknown_13b8_;
    char* unknown_13bc_;
    char unknown_13c0_[LOW_REGION(0x1458 - 0x1418, 0x1400 - 0x13c0)];
    char unknown_1400_[0x40];
    char unknown_1440_[0x40];
    char unknown_1480_[0x14bd - 0x1480];
    unsigned char unknown_14bd_;
};

extern "C" void func_ov023_021e6594(Struct_ov012_02185ab8* arg0);
extern "C" void func_ov023_021e66ac(void* arg0);

class Struct_ov002_021650d4;
class Struct_ov012_0218adac;
extern "C" void func_ov023_021e7bc4(Struct_ov002_021650d4* arg0, unsigned int arg1, int arg2);
extern "C" void func_ov023_021e7c58(Struct_ov012_0218adac* arg0, unsigned int arg1, int arg2);

extern "C" int func_ov012_0218ae74(Struct_ov012_02185ab8* arg0, const Struct_ov008_02188f5c* arg1);


// USA: func_ov012_0218adac
extern "C" ARM void func_ov012_0218adac(Struct_ov012_02185ab8* arg0, int arg1, int arg2, int arg3) {
    GameState* var0 = GameState::GetInstance();
    func_ov023_021e6594(arg0);

    Struct_ov008_02188f5c var1;
    const Struct_ov008_02188f5c* var2;

    if (arg2 == -1) {
        var2 = &((Struct_ov012_0218adac_2*)var0)->unknown_569c_;
    } else {
        memcpy(&var1, &((Struct_ov012_0218adac_2*)var0)->unknown_569c_, sizeof(var1));
        var1.speechStyle_2_5_ = arg2;
        var2 = &var1;
    }

    if (arg3 == 0) {
        arg0->unknown_14bd_ = 0;
        arg0->unknown_1334_ = 0;
    }

    int var6 = func_ov012_0218ae74(arg0, var2);

    if (var6 != 0 || arg3 == 0) {
        if (arg1 != 0) {
            func_ov023_021e7bc4((Struct_ov002_021650d4*)arg0->unknown_d28_, 2, 0);
        } else {
            func_ov023_021e7c58((Struct_ov012_0218adac*)arg0->unknown_d28_, 2, 0);
        }
    }

    func_ov023_021e66ac(arg0);
}

#include <globaldefs.h>

struct Struct_ov015_0218c03c_2
{
    char pScene_0_[0x3a];
    unsigned char unknown_3a_;
    char gender_3b_[0x44 - 0x3b];
    int unknown_44_;
    int unknown_48_;
};

struct Struct_ov015_02190acc
{
    char unknown_0_[0x30];
    Struct_ov015_0218c03c_2* unknown_30_;
    char unknown_34_[0x194 - 0x34];
    int unknown_194_;
    char unknown_198_[0x1a1 - 0x198];
    unsigned char unknown_1a1_;
    char unknown_1a2_[2];
    int unknown_1a4_;
};

extern "C" void func_020290e8(int arg0, int arg1, const char* arg2, ...);
extern "C" int func_ov015_02190c2c(Struct_ov015_02190acc* arg0);

extern char data_ov015_021942a2[];
extern char gSelectHelpLabel_ov015_021942ae[];
extern char gStepChangeHelpLabel_ov015_021942ba[];
extern char gNoLoopHelpLabel_ov015_021942c8[];
extern char gLoopHelpLabel_ov015_021942d4[];
extern char gPlayHelpLabel_ov015_021942e0[];
extern char gFrameAdvanceHelpLabel_ov015_021942ec[];
extern char gStopHelpLabel_ov015_021942f6[];
extern char gBattleHelpLabel_ov015_02194302[];
extern char gNoBattleHelpLabel_ov015_0219430e[];
extern char gMonsterBattleHelpLabel_ov015_0219431a[];
extern char gMonsterFieldHelpLabel_ov015_02194324[];

// USA: func_ov015_02190acc
extern "C" ARM void func_ov015_02190acc(Struct_ov015_02190acc* arg0)
{
    func_020290e8(0x87, 0xa, data_ov015_021942a2);
    func_020290e8(0x91, 0x18, gSelectHelpLabel_ov015_021942ae);
    if (arg0->unknown_194_ == 1)
    {
        func_020290e8(0x91, 0x26, gStepChangeHelpLabel_ov015_021942ba);
        if (arg0->unknown_30_->unknown_44_ == 0)
            func_020290e8(0x91, 0x34, gNoLoopHelpLabel_ov015_021942c8);
        else
            func_020290e8(0x91, 0x34, gLoopHelpLabel_ov015_021942d4);
        if (arg0->unknown_30_->unknown_3a_)
        {
            func_020290e8(0x91, 0x42, gPlayHelpLabel_ov015_021942e0);
            func_020290e8(0x91, 0x50, gFrameAdvanceHelpLabel_ov015_021942ec);
            return;
        }
        func_020290e8(0x91, 0x42, gStopHelpLabel_ov015_021942f6);
        return;
    }
    if (arg0->unknown_1a4_ == 0x22 || func_ov015_02190c2c(arg0))
    {
        if (arg0->unknown_30_->unknown_48_ == 0)
            func_020290e8(0x91, 0x26, gBattleHelpLabel_ov015_02194302);
        else
            func_020290e8(0x91, 0x26, gNoBattleHelpLabel_ov015_0219430e);
    }
    if (arg0->unknown_1a4_ != 6)
        return;
    if (arg0->unknown_1a1_)
    {
        func_020290e8(0x91, 0x26, gMonsterBattleHelpLabel_ov015_0219431a);
        return;
    }
    func_020290e8(0x91, 0x26, gMonsterFieldHelpLabel_ov015_02194324);
}

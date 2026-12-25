#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/StringList.h"

struct Struct_ov023_021d94e4_4
{
    unsigned int unknown_0_0_ : 10;
    unsigned int unknown_1_2_ : 10;
    unsigned int unknown_2_4_ : 10;
};

struct Struct_ov023_021d94e4
{
    int unknown_0_;
    unsigned short unknown_4_0_ : 7;
    unsigned short unknown_4_7_ : 9;
    short unknown_6_;
    Struct_ov023_021d94e4_4 levelStats_8_[3];
};

struct Struct_ov023_021d94e4_2
{
#if defined(jpn)
    char unknown_0_[0x7b8];
#else
    char unknown1_0_[0x850];
#endif

    Struct_ov023_021d94e4_4 seedBonuses_850_[13][3];
};

struct Struct_ov023_021d94e4_3
{
    unsigned char unknown_0_;
    unsigned char vocation_1_;
    unsigned char unknown_2_;
    unsigned char unknown_3_;
    int unknown_4_;
#if defined(jpn)
    char unknown_8_[0xc];
#else
    char unknown1_8_[0x30];
#endif

    Struct_ov023_021d94e4_2 memberData_38_;
};

struct Struct_0201099c_3;

struct Struct_ov023_021d94e4_5
{
    struct Struct_0201099c_3* pStringList_0_;
    char unknown_4_[0xec - 4];
    int memberIndex_ec_;
    Struct_ov023_021d94e4 levelEntry_f0_;
    Struct_ov023_021d94e4 levelUpGains_104_;
    unsigned char unknown_118_;
    unsigned char unknown_119_;
    unsigned char unknown_11a_;
    unsigned char unknown_11b_;
    unsigned char unknown_11c_;
    signed char unknown_11d_;
    unsigned char unknown_11e_;
    Struct_ov023_021d94e4_3* pMemberRecords_120_;
};

struct Struct_02046574_2;
struct MessageWindow_020465c0;

extern "C" void* GetMessageWindow_020421a0();
extern "C" Struct_ov023_021d94e4_3* func_ov023_021d994c(void* arg0, int arg1);
extern "C" int GetSkillStrengthBonus_02085fb4(unsigned char* memberData);
extern "C" int GetSkillAgilityBonus_02086020(unsigned char* memberData);
extern "C" int GetSkillResilienceBonus_0208608c(unsigned char* memberData);
extern "C" int GetSkillDeftnessBonus_020860f8(unsigned char* memberData);
extern "C" int GetSkillCharmBonus_02086164(unsigned char* memberData);
extern "C" int GetSkillMagicalMendingBonus_020861d0(unsigned char* memberData);
extern "C" int GetSkillMagicalMightBonus_0208623c(unsigned char* memberData);
extern "C" int GetSkillMaxHPBonus_020862a8(unsigned char* memberData);
extern "C" int GetSkillMaxMPBonus_02086314(unsigned char* memberData);
extern "C" int func_020420e8(const char* arg0, int arg1);
extern "C" void AppendPositionTag_02041a90(char* buffer, int x, int y);
extern "C" void func_02041fac(char* arg0, int arg1, int arg2);
extern "C" void __clear(void* arg0, unsigned long arg1);
extern "C" void ClearMessageParams_02046380(void* window);
extern "C" void SetMessageString_02046574(struct Struct_02046574_2* window, int index, char* text);
extern "C" void SetMessageNumber_020465c0(struct MessageWindow_020465c0* window, int index, int number);
extern "C" void SetMessageNumberAlignment_020465d8(unsigned char* window, int index, unsigned char alignment);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char* window, int index, unsigned char width);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern "C" void func_02046608(void* arg0, int, const char* arg2, char* arg3, int, int, unsigned char);
extern "C" void AppendText_02042058(char* buffer, const char* text);

#if defined(jpn)
extern "C" void func_020474a8(void*,int,const char*,char*);
#endif
// USA: BuildAttributesIncreasedText_ov023_021d94e4
extern "C" ARM void BuildAttributesIncreasedText_ov023_021d94e4(Struct_ov023_021d94e4_5* resultPanel, char* textBuffer, unsigned char rowCount)
{
    if (textBuffer == NULL || resultPanel->memberIndex_ec_ == -1)
        return;
    GameState::GetInstance();
    void* messageWindow = GetMessageWindow_020421a0();
    if (resultPanel->pMemberRecords_120_ == NULL)
        return;
    Struct_ov023_021d94e4_3* memberRecord = func_ov023_021d994c(resultPanel, resultPanel->memberIndex_ec_);
    if (memberRecord == NULL)
        return;
    Struct_ov023_021d94e4_4* seedBonuses = memberRecord->memberData_38_.seedBonuses_850_[memberRecord->vocation_1_];
    unsigned char* memberData = (unsigned char*)&memberRecord->memberData_38_;
    short statValues[9][2];
    statValues[0][0] = GetSkillStrengthBonus_02085fb4(memberData) + resultPanel->levelEntry_f0_.levelStats_8_[0].unknown_0_0_ + seedBonuses[0].unknown_0_0_;
    statValues[1][0] = GetSkillAgilityBonus_02086020(memberData) + resultPanel->levelEntry_f0_.levelStats_8_[0].unknown_1_2_ + seedBonuses[0].unknown_1_2_;
    statValues[2][0] = GetSkillResilienceBonus_0208608c(memberData) + resultPanel->levelEntry_f0_.levelStats_8_[0].unknown_2_4_ + seedBonuses[0].unknown_2_4_;
    statValues[3][0] = GetSkillDeftnessBonus_020860f8(memberData) + resultPanel->levelEntry_f0_.levelStats_8_[1].unknown_0_0_ + seedBonuses[1].unknown_0_0_;
    statValues[4][0] = GetSkillCharmBonus_02086164(memberData) + resultPanel->levelEntry_f0_.levelStats_8_[1].unknown_1_2_ + seedBonuses[1].unknown_1_2_;
    statValues[5][0] = GetSkillMagicalMendingBonus_020861d0(memberData) + resultPanel->levelEntry_f0_.levelStats_8_[1].unknown_2_4_ + seedBonuses[1].unknown_2_4_;
    statValues[6][0] = GetSkillMagicalMightBonus_0208623c(memberData) + resultPanel->levelEntry_f0_.levelStats_8_[2].unknown_0_0_ + seedBonuses[2].unknown_0_0_;
    statValues[7][0] = GetSkillMaxHPBonus_020862a8(memberData) + resultPanel->levelEntry_f0_.levelStats_8_[2].unknown_1_2_ + seedBonuses[2].unknown_1_2_;
    statValues[8][0] = GetSkillMaxMPBonus_02086314(memberData) + resultPanel->levelEntry_f0_.levelStats_8_[2].unknown_2_4_ + seedBonuses[2].unknown_2_4_;
    statValues[0][1] = statValues[0][0] + resultPanel->levelUpGains_104_.levelStats_8_[0].unknown_0_0_;
    statValues[1][1] = statValues[1][0] + resultPanel->levelUpGains_104_.levelStats_8_[0].unknown_1_2_;
    statValues[2][1] = statValues[2][0] + resultPanel->levelUpGains_104_.levelStats_8_[0].unknown_2_4_;
    statValues[3][1] = statValues[3][0] + resultPanel->levelUpGains_104_.levelStats_8_[1].unknown_0_0_;
    statValues[4][1] = statValues[4][0] + resultPanel->levelUpGains_104_.levelStats_8_[1].unknown_1_2_;
    statValues[5][1] = statValues[5][0] + resultPanel->levelUpGains_104_.levelStats_8_[1].unknown_2_4_;
    statValues[6][1] = statValues[6][0] + resultPanel->levelUpGains_104_.levelStats_8_[2].unknown_0_0_;
    statValues[7][1] = statValues[7][0] + resultPanel->levelUpGains_104_.levelStats_8_[2].unknown_1_2_;
    statValues[8][1] = statValues[8][0] + resultPanel->levelUpGains_104_.levelStats_8_[2].unknown_2_4_;
    for (int i = 0; i < 9; i++)
    {
        if (i == 7)
        {
            if (statValues[i][0] <= 0)
                statValues[i][0] = 1;
            if (statValues[i][1] <= 0)
                statValues[i][1] = 1;
        }
        else
        {
            if (statValues[i][0] < 0)
                statValues[i][0] = 0;
            if (statValues[i][1] < 0)
                statValues[i][1] = 0;
        }
        if (statValues[i][0] > 999)
            statValues[i][0] = 999;
        if (statValues[i][1] > 999)
            statValues[i][1] = 999;
    }
#if defined(jpn)
    const char* title = ((StringList*)(resultPanel->pStringList_0_))->GetString(0x7602);
    AppendText_02042058(textBuffer, title);
    for (int i = 0; i < 9; i++) {
        if (rowCount != 0) {
            AppendPositionTag_02041a90(textBuffer, 10, i * 15 + 0x15);
            char rowText[0x100] = {0};
    ClearMessageParams_02046380(messageWindow);
    SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, (char*)((StringList*)(resultPanel->pStringList_0_))->GetString((short)(i + 0x760c)));
    short previousValue = statValues[i][0];
    SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 0, previousValue);
    SetMessageNumberAlignment_020465d8((unsigned char*)messageWindow, 0, 1);
    SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 0, 3);
    short newValue = statValues[i][1];
    SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 1, newValue);
    SetMessageNumberAlignment_020465d8((unsigned char*)messageWindow, 1, 1);
    SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 1, 3);
    int colorIndex = 15;
    if (newValue > previousValue)
        colorIndex = 5;
            SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 2, colorIndex);
            SetMessageNumberAlignment_020465d8((unsigned char*)messageWindow, 2, 1);
            SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 2, 0);
            func_020474a8(messageWindow,12,((StringList*)(resultPanel->pStringList_0_))->GetString(0x7603),rowText);
            AppendText_02042058(textBuffer, rowText);
            rowCount--;
        }
    }

#else
    const char* title = ((StringList*)(resultPanel->pStringList_0_))->GetString(0x7602);
    AppendPositionTag_02041a90(textBuffer, (0xd0 - func_020420e8(title, 0)) >> 1, 1);
    func_02041fac(textBuffer, (int)title, 0x10);
    int statIndex;
    const char* rowFormat = ((StringList*)(resultPanel->pStringList_0_))->GetString(0x7603);
    statIndex = rowCount - 1;
    if (statIndex < 0)
        return;
    AppendPositionTag_02041a90(textBuffer, 10, statIndex * 15 + 0x15);
    char rowText[0x100] = {0};
    char rowTemplate[0x100] = {0};
    ClearMessageParams_02046380(messageWindow);
    SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, (char*)((StringList*)(resultPanel->pStringList_0_))->GetString((short)(statIndex + 0x760c)));
    short previousValue = statValues[statIndex][0];
    SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 0, previousValue);
    SetMessageNumberAlignment_020465d8((unsigned char*)messageWindow, 0, 1);
    SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 0, 3);
    short newValue = statValues[statIndex][1];
    SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 1, newValue);
    SetMessageNumberAlignment_020465d8((unsigned char*)messageWindow, 1, 1);
    SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 1, 3);
    int colorIndex = 15;
    if (newValue > previousValue)
        colorIndex = 5;
    sprintf(rowTemplate, rowFormat, colorIndex);
    func_02046608(messageWindow, 12, rowTemplate, rowText, 0xe3, 0, 1);
    AppendText_02042058(textBuffer, rowText);

#endif
}

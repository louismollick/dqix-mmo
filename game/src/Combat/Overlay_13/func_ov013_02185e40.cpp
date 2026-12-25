#include <globaldefs.h>

#include "GameState/GameState.h"
#include "Resource/GameStrings.h"
#include "Resource/StringList.h"

extern "C" void __clear(void* arg0, int arg1);
extern "C" int func_020420e8(void* arg0, int arg1);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
#if defined(jpn)
extern "C" void ClearMessageParams_02046380(void*);
extern "C" unsigned int strlen(const char*);
extern "C" int func_02042638(char*, const char*, int);
extern char data_ov013_02188d4c[];
#else
extern "C" void ClearMessageParams_02046380(void);
#endif

struct Struct_ov013_021846a0_2 {
    char unknown_0_[0x1e];
    short unknown_1e_;
#if defined(jpn)
    char unknown_20_[0x5ac - 0x20];
#else
    char unknown1_20_[0x620 - 0x20];
#endif
    char stringList_620_[0x18];
#if defined(jpn)
    char unknown_5c4_[0x62c - 0x5c4];
#else
    char unknown_638_[0x6a4 - 0x638];
#endif
    const char* unknown_6a4_;
    unsigned char unknown_6a8_;
    unsigned char skills_6a9_[5];
    char unknown_6ae_[2];
    int unknown_6b0_;
    unsigned char unknown_6b4_;
    char unknown_6b5_[3];
    int unknown_6b8_;
    unsigned char cursorSpriteFlags_6bc_;
    unsigned char unknown_6bd_;
    unsigned short currHP_6be_;
    unsigned short maxHP_6c0_;
    unsigned short currMP_6c2_;
    unsigned short maxMP_6c4_;
    unsigned short attack_6c6_;
    unsigned short defense_6c8_;
    unsigned short agility_6ca_;
};

struct Struct_0201099c_3;
extern "C" ARM int func_02041a5c(char* arg0, int arg1);
extern "C" ARM int AppendXPositionTag_02041a28(char* buffer, int x);
extern "C" ARM int AppendXOffsetTag_02041acc(char* buffer, int xOffset);
extern "C" ARM int AppendTextColorTag_02041e70(char* buffer, int colorIndex);
extern "C" ARM int AppendText_02042058(char* buffer, const char* text);
extern "C" ARM int func_02041fac(char* arg0, int arg1, int arg2);
extern "C" void* GetMessageWindow_020421a0(void);

struct MessageWindow_020465c0;
extern "C" ARM void SetMessageNumberAlignment_020465d8(unsigned char* window, int index, unsigned char alignment);
extern "C" ARM void SetMessageNumberWidth_020465f0(unsigned char* window, int index, unsigned char width);
extern "C" ARM void SetMessageNumber_020465c0(struct MessageWindow_020465c0* window, int index, int number);

extern char gDecimalFormat_ov013_02187e3c;
extern char gLevelTextFormat_ov013_02187e3f;
extern char data_ov013_02187e44;
extern char data_ov013_02187e45;
extern short data_ov013_02187dac[];

// USA: BuildSkillPointAllocationStatusWindowText_ov013_02185e40
extern "C" ARM void BuildSkillPointAllocationStatusWindowText_ov013_02185e40(Struct_ov013_021846a0_2* allocationWindows, char* buffer) {
    if (buffer == 0) return;

    GameState::GetInstance();

    short labelStringId = 0x190;
    short valueStringId = 0x1f4;
#if defined(jpn)
    int var2 = strlen(allocationWindows->unknown_6a4_) + 6;
    int var3;
    int var4;
    int var5;
    int var6 = allocationWindows->unknown_6b8_;
    var3 = 0;
    var4 = 2;
    if (allocationWindows->unknown_6b4_ != 0) {
        var4 = 0;
        var2++;
        var3 = 1;
    }
    var5 = 5;
    if (var6 == 0xa) var5 = 0xd;
    int var7 = 0x31 - (int)(((float)var2 / 4.0f) * 10.0f);
    int var8 = ((int)((StringList*)((Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString((short)(var6 + 0x12c)));
    int var9 = ((int)((StringList*)((Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString((short)(allocationWindows->unknown_6a8_ + 0xc8)));
    sprintf(buffer, data_ov013_02188d4c, var7, allocationWindows->unknown_6a4_, var9, var3, var5, var8, var4, allocationWindows->unknown_6b0_);
#else
    char header[0x200];
    __clear(header, 0x200);

    int nameWidth = func_020420e8((void*)allocationWindows->unknown_6a4_, 0);
    if (allocationWindows->unknown_6b8_ != 0) {
        int revocationStringId = (short)(allocationWindows->unknown_6b8_ + 0x12c);
        int revocationText = ((int)((StringList*)((Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(revocationStringId));
        int revocationColor = 5;
        if (allocationWindows->unknown_6b8_ == 0xa) revocationColor = 0xd;

        func_02041a5c(header, 4);
        AppendText_02042058(header, allocationWindows->unknown_6a4_);
        AppendXOffsetTag_02041acc(header, 0x10);
        AppendTextColorTag_02041e70(header, revocationColor);
        AppendText_02042058(header, (const char*)revocationText);
        AppendXOffsetTag_02041acc(header, 4);
        AppendTextColorTag_02041e70(header, 0xf);
        int levelLabel = ((int)GetGameString((eGameString)(0x3f3)));
        AppendText_02042058(header, (const char*)levelLabel);

        char levelDigits[0x10];
        __clear(levelDigits, 0x10);
        sprintf(levelDigits, &gDecimalFormat_ov013_02187e3c, allocationWindows->unknown_6b0_);
        AppendText_02042058(header, levelDigits);
    } else {
        func_02041a5c(header, 4);
        AppendText_02042058(header, allocationWindows->unknown_6a4_);
        AppendXOffsetTag_02041acc(header, 0x12);
        int levelLabel = ((int)GetGameString((eGameString)(0x3f3)));
        AppendText_02042058(header, (const char*)levelLabel);

        char plainLevelDigits[0x10];
        __clear(plainLevelDigits, 0x10);
        sprintf(plainLevelDigits, &gDecimalFormat_ov013_02187e3c, allocationWindows->unknown_6b0_);
        AppendText_02042058(header, plainLevelDigits);
    }

    char levelText[0x100];
    __clear(levelText, 0x100);
    int levelLabel = ((int)GetGameString((eGameString)(0x3f3)));
    sprintf(levelText, &gLevelTextFormat_ov013_02187e3f, levelLabel, allocationWindows->unknown_6b0_);
    int levelTextWidth = func_020420e8(levelText, 0);

    int var22 = nameWidth + 0x12 + levelTextWidth;
    if (allocationWindows->unknown_6b8_ != 0) var22 += 9;
    var22 = 0x78 - var22;

    allocationWindows->unknown_1e_ = (short)(nameWidth + (var22 >> 1) + 1);
    AppendXPositionTag_02041a28(buffer, var22 >> 1);

    AppendText_02042058(buffer, header);
#endif
#if defined(jpn)
    func_02042638(buffer, &data_ov013_02187e44, 0x10);
#else
    func_02041fac(buffer, (int)&data_ov013_02187e44, 0x10);
#endif

    void* messageWindow = GetMessageWindow_020421a0();
#if defined(jpn)
    ClearMessageParams_02046380(messageWindow);
#else
    ClearMessageParams_02046380();
#endif

    int statValues[7] = {
        allocationWindows->currHP_6be_, allocationWindows->maxHP_6c0_, allocationWindows->currMP_6c2_, allocationWindows->maxMP_6c4_,
        allocationWindows->attack_6c6_, allocationWindows->defense_6c8_, allocationWindows->agility_6ca_
    };

    for (int i = 0; i < 7; i++) {
        SetMessageNumberAlignment_020465d8((unsigned char*)messageWindow, i, 1);
        SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, i, 3);
        SetMessageNumber_020465c0((struct MessageWindow_020465c0*)messageWindow, i, statValues[i]);
    }

    for (int i = 0; i < 5; i++) {
        int label = ((int)((StringList*)((Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(labelStringId++));
        AppendText_02042058(buffer, (const char*)label);

        short valueX = data_ov013_02187dac[i];
        AppendXPositionTag_02041a28(buffer, valueX);

        int valueText = ((int)((StringList*)((Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(valueStringId++));
        AppendText_02042058(buffer, (const char*)valueText);

        if (i != 4) {
            AppendText_02042058(buffer, &data_ov013_02187e45);
        }
    }
}

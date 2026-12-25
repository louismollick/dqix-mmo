#include "Resource/StringList.h"

#if defined(jpn)
#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_0201099c_3;
struct Struct_ov023_021d9290_3 {
    char unknown_0_[8];
    char name_8_[0xc];
};

struct Struct_ov023_021d9290_2 {
    Struct_0201099c_3* pStringList_0_;
    char unknown_4_[0xc0 - 4];
    short unknown_c0_;
    short windowHeight_c2_;
    char unknown_c4_[0xdc - 0xc4];
    int experienceGains_dc_[4];
    char unknown_ec_[0x119 - 0xec];
    unsigned char gainCount_119_;
    char unknown_11a_[0x120 - 0x11a];
    Struct_ov023_021d9290_3* pMemberRecords_120_;
    unsigned char partyOrder_124_[4];
    unsigned char partyOrderCount_128_;
};

extern "C" int GetMessageWindow_020421a0(void);
extern "C" int func_020420e8(char*, int);
extern "C" int AppendYOffsetTag_02041b00(char*, int);
extern "C" void __clear(void*, int);
extern "C" Struct_ov023_021d9290_3* func_ov023_021d994c(Struct_ov023_021d9290_2*, int);
extern "C" int AppendText_02042058(char*, const char*);
extern "C" void ClearMessageParams_02046380(int);
extern "C" void SetMessageString_02046574(int, int, void*);
extern "C" void SetMessageNumber_020465c0(int, int, int);
extern "C" void func_020474a8(int, int, char*, char*);

// JPN: BuildExperienceEarnedText_ov023_021d9290
extern "C" ARM void BuildExperienceEarnedText_ov023_021d9290(Struct_ov023_021d9290_2* resultPanel, char* textBuffer, unsigned char rowCount) {
    if (!textBuffer) return;

    GameState::GetInstance();
    int messageWindow = GetMessageWindow_020421a0();

    AppendText_02042058(textBuffer, (const char*)(((int)((StringList*)(resultPanel->pStringList_0_))->GetString(0x75f8))));

    int hasRow = 0;
    int windowHeight = resultPanel->windowHeight_c2_;
    int gainCount = resultPanel->gainCount_119_;
    unsigned char* partyOrder = resultPanel->partyOrder_124_;
    int partyOrderCount = resultPanel->partyOrderCount_128_;
    signed char rowGap = (signed char)(((windowHeight << 3) - (gainCount * 10 + 0x1d)) / (gainCount - 1));

    if (resultPanel->pMemberRecords_120_ == NULL) return;

    for (int i = 0; i < partyOrderCount; i++) {
        if (resultPanel->experienceGains_dc_[i] != 0 && rowCount != 0) {
            Struct_ov023_021d9290_3* memberRecord = func_ov023_021d994c(resultPanel, partyOrder[i]);
            if (memberRecord != NULL) {
                char rowText[0x100];
                __clear(rowText, 0x100);
                if (hasRow != 0) {
                    AppendText_02042058(textBuffer, (const char*)(((int)((StringList*)(resultPanel->pStringList_0_))->GetString(0))));
                    AppendYOffsetTag_02041b00(textBuffer, rowGap);
                }
                ClearMessageParams_02046380(messageWindow);
                SetMessageString_02046574(messageWindow, 0, memberRecord->name_8_);
                int var16 = resultPanel->experienceGains_dc_[i];
                int var17 = 0;
                do {
                    var16 /= 10;
                    var17++;
                } while (var16 != 0);
                SetMessageNumber_020465c0(messageWindow, 0, 0xaa - (var17 * 8 + 10));
                SetMessageNumber_020465c0(messageWindow, 1, resultPanel->experienceGains_dc_[i]);
                func_020474a8(messageWindow, 0xc, (char*)(((int)((StringList*)(resultPanel->pStringList_0_))->GetString(0x75f9))), rowText);
                AppendText_02042058(textBuffer, rowText);
                hasRow = 1;
                rowCount = rowCount - 1;
            }
        }
    }

    if (hasRow == 0) {
        func_020420e8(textBuffer, ((windowHeight << 3) - 0x1a) / 2 + 0x10);
        AppendText_02042058(textBuffer, (const char*)(((int)((StringList*)(resultPanel->pStringList_0_))->GetString(0x75fa))));
    }
}
#else
struct Struct_0201099c_3;
struct Struct_ov023_021d9290_3 {
    unsigned char unknown_0_;
    unsigned char unknown_1_;
    unsigned char unknown_2_;
    unsigned char unknown_3_;
    int unknown_4_;
    char name_8_[0x30];
};

struct Struct_ov023_021d9290_2 {
    Struct_0201099c_3* pStringList_0_;
    char unknown_4_[0xc0 - 4];
    short unknown_c0_;
    short windowHeight_c2_;
    char unknown_c4_[0xdc - 0xc4];
    int experienceGains_dc_[4];
    char unknown_ec_[0x119 - 0xec];
    unsigned char gainCount_119_;
    char unknown_11a_[0x120 - 0x11a];
    Struct_ov023_021d9290_3* pMemberRecords_120_;
    unsigned char partyOrder_124_[4];
    unsigned char partyOrderCount_128_;
};

#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"

struct Struct_0201099c_3;
extern "C" int GetMessageWindow_020421a0(void);
extern "C" int func_020420e8(void*, int);
extern "C" int AppendXPositionTag_02041a28(char*, int);
extern "C" int AppendYOffsetTag_02041b00(char*, int);
extern "C" int func_02041fac(char*, int, int);
extern "C" void __clear(void*, int);
extern "C" void* func_ov023_021d994c(void*, int);
extern "C" int AppendText_02042058(char*, const char*);
extern "C" void ClearMessageParams_02046380(int);
extern "C" ARM void InitPartyMemberNoun_020e4bf4(void*, int);
extern "C" int GetNumberTextWidth_020426a4(int, int);
struct MessageWindow_020465c0;
extern "C" void SetMessageNumber_020465c0(struct MessageWindow_020465c0*, int, int);
extern "C" void func_02046608(int, int, void*, void*, int, int, unsigned char);
extern "C" int AppendPositionTag_02041a90(char*, int, int);
extern "C" int sprintf(char*, const char*, ...);

struct Struct_ov023_021d9290 {
    void* pSingularText_0_;
    void* pPluralText_4_;
    int unknown_8_;
};

// USA: BuildExperienceEarnedText_ov023_021d9290
extern "C" ARM void BuildExperienceEarnedText_ov023_021d9290(char* resultPanel, char* textBuffer, unsigned char rowCount) {
    Struct_ov023_021d9290_2* var0 = (Struct_ov023_021d9290_2*)resultPanel;
    if (!textBuffer) return;

    GameState::GetInstance();
    int messageWindow = GetMessageWindow_020421a0();

    char* title = (char*)((int)((StringList*)(var0->pStringList_0_))->GetString(0x75f8));
    int titleWidth = func_020420e8(title, 0);
    AppendXPositionTag_02041a28(textBuffer, (0xc0 - titleWidth) >> 1);
    AppendYOffsetTag_02041b00(textBuffer, 1);
    func_02041fac(textBuffer, (int)title, 0x10);

    unsigned char* partyOrder = var0->partyOrder_124_;
    int windowHeight = var0->windowHeight_c2_;
    int gainCount = var0->gainCount_119_;
    int partyOrderCount = var0->partyOrderCount_128_;
    int hasRow = 0;
    signed char rowGap = (signed char)(((windowHeight << 3) - (gainCount * 10 + 0x1d)) / (gainCount - 1));
    int windowHeightPixels = windowHeight << 3;

    if (var0->pMemberRecords_120_ == NULL) return;

    char* rowFormat = (char*)((int)((StringList*)(var0->pStringList_0_))->GetString(0x75f9));
    int i;
    for (i = 0; i < partyOrderCount; i++) {
        if (var0->experienceGains_dc_[i] != 0 && rowCount != 0) {
            int memberIndex = partyOrder[i];
            Struct_ov023_021d9290_3* memberRecord = (Struct_ov023_021d9290_3*)func_ov023_021d994c(resultPanel, memberIndex);
            if (memberRecord != NULL) {
                char rowText[0x100];
                char var16[0x100];
                __clear(rowText, 0x100);
                __clear(var16, 0x100);
                if (hasRow != 0) {
                    char* var17 = (char*)((int)((StringList*)(var0->pStringList_0_))->GetString(0));
                    AppendText_02042058(textBuffer, var17);
                    AppendYOffsetTag_02041b00(textBuffer, rowGap);
                }
                ClearMessageParams_02046380(messageWindow);
                struct Struct_ov023_021d9290 noun;
                InitPartyMemberNoun_020e4bf4(&noun, memberIndex);
                void* memberName = memberRecord->name_8_;
                noun.pSingularText_0_ = memberName;
                noun.pPluralText_4_ = memberName;
                *(void**)(messageWindow + 0x10) = &noun;
                int amountWidth = GetNumberTextWidth_020426a4(8, var0->experienceGains_dc_[i]);
                sprintf(var16, rowFormat, 0x94 - amountWidth);
                SetMessageNumber_020465c0((struct MessageWindow_020465c0*)messageWindow, 1, var0->experienceGains_dc_[i]);
                func_02046608(messageWindow, 0xa, var16, rowText, 0x100, 0, 0);
                AppendText_02042058(textBuffer, rowText);
                hasRow = 1;
                rowCount = rowCount - 1;
            }
        }
    }

    if (hasRow == 0) {
        char* emptyText = (char*)((int)((StringList*)(var0->pStringList_0_))->GetString(0x75fa));
        int freeWidth = func_020420e8(emptyText, 0);
        freeWidth = 0xc0 - freeWidth;
        AppendPositionTag_02041a90(textBuffer, freeWidth >> 1, (windowHeightPixels - 0x1a) / 2 + 0x10);
        AppendText_02042058(textBuffer, emptyText);
    }
}
#endif

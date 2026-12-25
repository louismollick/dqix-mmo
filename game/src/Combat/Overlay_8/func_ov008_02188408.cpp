#include "GameState/BattleRecordSnapshot.h"
#include <globaldefs.h>
#include <std_library_functions.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

struct Struct_0201099c_3;
struct MessageWindow_02021b84;
struct MessageWindow_020465c0;

extern "C" void __clear(void* arg0, unsigned long arg1);
extern "C" int func_020420e8(const char* arg0, int arg1);
extern "C" char* func_0205ec34();
extern "C" void ClearMessageParams_02046380(MessageWindow_02021b84* window);

extern "C" MessageWindow_02021b84* GetMessageWindow_020421a0();
extern "C" void AppendPositionTag_02041a90(char* buffer, int x, int y);
extern "C" void func_02041a5c(char* arg0, int arg1);
extern "C" void AppendText_02042058(char* buffer, const char* text);
extern "C" void AppendRightAlignedText_0204201c(char* buffer, int text, int);
extern "C" int func_0206dfb0(int, unsigned char*, int);
extern "C" int GetDefeatedMonsterListCompletion_020a0870(BattleRecords_02061c04* records);
extern "C" int GetWardrobeCompletion_020a08d8(BattleRecords_02061c04* records);
extern "C" int GetItemListCompletion_020a08a4(BattleRecords_02061c04* records);
extern "C" int GetAlchenomiconCompletion_020a090c(BattleRecords_02061c04* records);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0* window, int index, int number);

#if defined(jpn)
extern char gProfileTitlePathFormat_ov008_jpn_0218c0d5[];
extern "C" void func_02041f50(char*, char*);
extern "C" int func_020d2ff0(const char*);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char*, int, unsigned char);
extern "C" void SetMessageNumberAlignment_020465d8(unsigned char*, int, unsigned char);
#endif
extern char gProfileTitlePathFormat_ov008_0218b465[];
extern char gProfileTitleFileNameFormat_ov008_0218b47c[];

struct Struct_ov008_021843f8_2
{
    char unknown_0_[0x10];
    unsigned int accoladeCount_10_0_ : 9;
    unsigned int completedGrottoCount_11_1_ : 14;
    unsigned int clearAccoladeId_12_7_ : 9;
};

struct Struct_ov008_02187278
{
    unsigned int unknown_0_0_ : 14;
    unsigned int alchemyCount_1_6_ : 17;
    unsigned int unknown_3_7_ : 1;
    unsigned int unknown_4_0_ : 14;
    unsigned int battleVictoryCount_5_6_ : 17;
    unsigned int unknown_7_7_ : 1;
    unsigned int unknown_8_0_ : 7;
    unsigned int unknown_8_7_ : 7;
    unsigned int defeatedMonsterListCompletion_9_6_ : 7;
    unsigned int itemListCompletion_a_5_ : 7;
    unsigned int unknown_b_4_ : 4;
    unsigned int accoladeCount_c_0_ : 10;
    unsigned int completedGrottoCount_d_2_ : 14;
    unsigned int wardrobeCompletion_f_0_ : 7;
    unsigned int unknown_f_7_ : 1;
    unsigned int completedQuestCount_10_0_ : 9;
    unsigned int canvassedGuestCount_11_1_ : 14;
    unsigned int alchenomiconCompletion_12_7_ : 7;
    unsigned int unknown_13_6_ : 2;
};

struct Struct_ov008_02187f6c
{
    unsigned char gender_0_0_ : 1;
};

struct Struct_ov008_02187f6c_2
{
    char unknown_0_[0x49c];
    Struct_ov008_02187f6c unknown_49c_;
};

struct Struct_ov008_02187f6c_3
{
#if defined(jpn)
    char unknown_0_[0x144];
#else
    char unknown1_0_[0x150];
#endif
    Struct_ov008_02187f6c_2* pPartyMemberData_150_;
};

struct Struct_ov008_021842a0_2
{
    char unknown_0_[0xa0];
    char unknown_a0_[0x18];
    char* unknown_b8_;
#if defined(jpn)
    char unknown_bc_[0xb30 - 0xbc];
#else
    char unknown1_bc_[0xb34 - 0xbc];
#endif
    Struct_ov008_02187278* pRecordsSummary_b34_;
};

// JPN: AppendListCompletionText_ov008_02188408 (021890ec)
// USA: AppendListCompletionText_ov008_02188408
extern "C" ARM void AppendListCompletionText_ov008_02188408(Struct_ov008_021842a0_2* battleRecords, char* buffer, int column, Struct_ov008_021843f8_2* clearRecords)
{
    if (buffer == NULL)
        return;
    MessageWindow_02021b84* messageWindow = GetMessageWindow_020421a0();
    if (clearRecords != NULL)
    {
        Struct_ov008_02187f6c_3* protagonist = (Struct_ov008_02187f6c_3*)GameState::GetInstance()->GetProtagonist();
#if defined(jpn)
        char* accoladeName = battleRecords->unknown_b8_ + 0x780;
        GetStringFromNAT(accoladeName, gProfileTitlePathFormat_ov008_jpn_0218c0d5, clearRecords->clearAccoladeId_12_7_, protagonist->pPartyMemberData_150_->unknown_49c_.gender_0_0_, 1);
        char baseText[0x80];
        __clear(baseText, sizeof(baseText));
        func_02041f50(accoladeName, baseText);
        int length = func_020d2ff0(baseText);
        int x = (0x80 - (length / 2) * 12) / 2;
        int y = 6;
        if (length != func_020d2ff0(accoladeName)) y = 8;
        AppendPositionTag_02041a90(buffer, x, y);
        AppendText_02042058(buffer, accoladeName);
#else
        char* accoladeName = battleRecords->unknown_b8_ + 0x8e0;
        BackgroundLoader::AddLockGlobal();
        unsigned int natLength = 0;
        char gp2Path[0x40];
        char innerFilePath[0x20];
        __clear(gp2Path, sizeof(gp2Path));
        __clear(innerFilePath, sizeof(innerFilePath));
        sprintf(gp2Path, gProfileTitlePathFormat_ov008_0218b465, protagonist->pPartyMemberData_150_->unknown_49c_.gender_0_0_);
        sprintf(innerFilePath, gProfileTitleFileNameFormat_ov008_0218b47c, protagonist->pPartyMemberData_150_->unknown_49c_.gender_0_0_);
        void* nat = ExtractFileFromGP2((const char*)(gp2Path), (const char*)(innerFilePath), (unsigned int*)(&natLength));
        if (nat != NULL)
            GetStringFromNAT((char*)(accoladeName), (void*)(nat), natLength, (short)clearRecords->clearAccoladeId_12_7_);
        BackgroundLoader::RemoveLockGlobal();
        int x = (0xa0 - func_020420e8(accoladeName, 1)) / 2;
        if (x < 0)
            x = 0;
        AppendPositionTag_02041a90(buffer, x, 6);
        if (accoladeName != NULL)
            AppendText_02042058(buffer, accoladeName);
#endif
        return;
    }
    int rowCount = 3;
    char* flagManager = func_0205ec34();
    if (func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, 0x1198))
        rowCount = 4;
    if (column == 0)
    {
        for (int i = 0; i < rowCount; i++)
        {
            AppendPositionTag_02041a90(buffer, 4, i * 15 + 4);
            AppendText_02042058(buffer, ((StringList*)((Struct_0201099c_3*)&battleRecords->unknown_a0_))->GetString((short)(i + 0x82)));
        }
    }
    else if (column == 1)
    {
        unsigned int defeatedMonsterListCompletion;
        unsigned int wardrobeCompletion;
        unsigned int itemListCompletion;
        unsigned int alchenomiconCompletion;
        Struct_ov008_02187278* recordsSummary = battleRecords->pRecordsSummary_b34_;
        if (recordsSummary != NULL)
        {
            defeatedMonsterListCompletion = recordsSummary->defeatedMonsterListCompletion_9_6_;
            wardrobeCompletion = recordsSummary->wardrobeCompletion_f_0_;
            itemListCompletion = recordsSummary->itemListCompletion_a_5_;
            alchenomiconCompletion = recordsSummary->alchenomiconCompletion_12_7_;
        }
        else
        {
            BattleRecords_02061c04 records;
            GetBattleRecords_020ac4c0(&records);
            int defeatedMonsterListCount = records.defeatedMonsterListCount_14_0_;
            int wardrobeCount = records.wardrobeCount_16_2_;
            int itemListCount = records.itemListCount_15_1_;
            int alchenomiconCount = records.alchenomiconCount_12_7_;
            defeatedMonsterListCompletion = GetDefeatedMonsterListCompletion_020a0870(&records);
            wardrobeCompletion = GetWardrobeCompletion_020a08d8(&records);
            itemListCompletion = GetItemListCompletion_020a08a4(&records);
            alchenomiconCompletion = GetAlchenomiconCompletion_020a090c(&records);
            if (defeatedMonsterListCompletion == 0 && defeatedMonsterListCount > 0)
                defeatedMonsterListCompletion = 1;
            if (wardrobeCompletion == 0 && wardrobeCount > 0)
                wardrobeCompletion = 1;
            if (itemListCompletion == 0 && itemListCount > 0)
                itemListCompletion = 1;
            if (alchenomiconCompletion == 0 && alchenomiconCount > 0)
                alchenomiconCompletion = 1;
        }
        ClearMessageParams_02046380(messageWindow);
        SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 0, defeatedMonsterListCompletion);
#if defined(jpn)
        SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 0, 3);
        SetMessageNumberAlignment_020465d8((unsigned char*)messageWindow, 0, 1);
#endif
        SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 1, wardrobeCompletion);
#if defined(jpn)
        SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 1, 3);
        SetMessageNumberAlignment_020465d8((unsigned char*)messageWindow, 1, 1);
#endif
        SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 2, itemListCompletion);
#if defined(jpn)
        SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 2, 3);
        SetMessageNumberAlignment_020465d8((unsigned char*)messageWindow, 2, 1);
#endif
        SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 3, alchenomiconCompletion);
#if defined(jpn)
        SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 3, 3);
        SetMessageNumberAlignment_020465d8((unsigned char*)messageWindow, 3, 1);
#endif
        for (int i = 0; i < rowCount; i++)
        {
#if defined(jpn)
            AppendText_02042058(buffer, ((StringList*)((Struct_0201099c_3*)&battleRecords->unknown_a0_))->GetString((short)(i + 0x8c)));
#else
            func_02041a5c(buffer, i * 15 + 4);
            AppendRightAlignedText_0204201c(buffer, (int)((StringList*)((Struct_0201099c_3*)&battleRecords->unknown_a0_))->GetString((short)(i + 0x8c)), 0x18);
#endif
        }
    }
}

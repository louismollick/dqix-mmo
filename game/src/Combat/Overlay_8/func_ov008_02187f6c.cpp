#include <globaldefs.h>

#if defined(jpn)
#define LOW_REGION(j,u) (j)
#else
#define LOW_REGION(j,u) (u)
#endif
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

extern "C" void __clear(void* arg0, unsigned long arg1);
extern "C" int func_020420e8(const char* arg0, int arg1);
extern "C" char* func_0205ec34();

struct Struct_02081870_2;
#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(Struct_02081870_2* windowManager, char* text, int, int, int, int, int);
extern "C" void func_02041f50(char*, char*);
extern "C" int func_020d2ff0(const char*);
extern char gProfileTitlePathFormat_ov008_jpn_0218c0d5[];
#else
extern "C" void OpenTextWindow_0205d304(Struct_02081870_2* windowManager, char* text, int, int, int, int, int, int);
#endif

extern "C" MessageWindow_02021b84* GetMessageWindow_020421a0();
extern "C" void AppendPositionTag_02041a90(char* buffer, int x, int y);
extern "C" void AppendText_02042058(char* buffer, const char* text);
extern "C" int func_0206dfb0(int, unsigned char*, int);

extern char gProfileTitlePathFormat_ov008_0218b465[];
extern char gProfileTitleFileNameFormat_ov008_0218b47c[];

struct Struct_02081870_2
{
    char unknown_0_[0xa0];
    short unknown_a0_;
    short nextHeight_a2_;
    short nextX_a4_;
    short nextY_a6_;
    short unknown_a8_;
    short unknown_aa_;
    short nextCharacterAdvance_ac_;
    short nextLineHeight_ae_;
    unsigned char unknown_b0_;
    unsigned char nextWindowId_b1_;
    unsigned char unknown_b2_;
    unsigned char unknown_b3_;
    unsigned char unknown_b4_;
    unsigned char isNextWindowTransparent_b5_;
    unsigned char unknown_b6_;
    unsigned char fontSize_b7_;
    unsigned char unknown_b8_;
    unsigned char unknown_b9_;
    unsigned char unknown_ba_;
    unsigned char unknown_bb_;
};

struct Struct_ov008_021843f8_2
{
    char unknown_0_[0x10];
    unsigned int accoladeCount_10_0_ : 9;
    unsigned int completedGrottoCount_11_1_ : 14;
    unsigned int clearAccoladeId_12_7_ : 9;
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
    char unknown_0_[LOW_REGION(0x144,0x150)];
    Struct_ov008_02187f6c_2* pPartyMemberData_150_;
};

struct Struct_ov008_021842a0_2
{
    char unknown_0_[0xa0];
    char unknown_a0_[0x18];
    char* unknown_b8_;
    char unknown_bc_[0x130 - 0xbc];
    Struct_02081870_2 unknown_130_;
};

extern "C" void AppendListCompletionText_ov008_02188408(Struct_ov008_021842a0_2* battleRecords, char* buffer, int column, Struct_ov008_021843f8_2* clearRecords);

// USA: OpenListCompletionWindows_ov008_02187f6c
extern "C" ARM void OpenListCompletionWindows_ov008_02187f6c(Struct_ov008_021842a0_2* battleRecords, Struct_ov008_021843f8_2* clearRecords)
{
    if (clearRecords != NULL)
    {
        battleRecords->unknown_130_.unknown_a0_ = LOW_REGION(0x10,0x14);
        battleRecords->unknown_130_.nextHeight_a2_ = 3;
        battleRecords->unknown_130_.nextX_a4_ = LOW_REGION(8,6);
        battleRecords->unknown_130_.nextY_a6_ = 0x11;
        battleRecords->unknown_130_.unknown_a8_ = 0;
        battleRecords->unknown_130_.unknown_aa_ = LOW_REGION(5,6);
        battleRecords->unknown_130_.nextCharacterAdvance_ac_ = 0xc;
        battleRecords->unknown_130_.nextLineHeight_ae_ = 0xe;
        battleRecords->unknown_130_.fontSize_b7_ = 0xc;
        battleRecords->unknown_130_.nextWindowId_b1_ = 4;
        battleRecords->unknown_130_.isNextWindowTransparent_b5_ = 1;
        battleRecords->unknown_130_.unknown_b6_ = 1;
        memset(battleRecords->unknown_b8_, 0, LOW_REGION(0x800,0x960));
        char* accoladeBuffer = battleRecords->unknown_b8_;
        if (accoladeBuffer != NULL)
        {
            GetMessageWindow_020421a0();
            if (clearRecords != NULL)
            {
    #if defined(jpn)
            Struct_ov008_02187f6c_3* protagonist = (Struct_ov008_02187f6c_3*)GameState::GetInstance()->GetProtagonist();
            char* accoladeName = battleRecords->unknown_b8_ + 0x780;
            GetStringFromNAT(accoladeName, gProfileTitlePathFormat_ov008_jpn_0218c0d5, clearRecords->clearAccoladeId_12_7_, protagonist->pPartyMemberData_150_->unknown_49c_.gender_0_0_, 1);
            char baseText[0x80];
            __clear(baseText, sizeof(baseText));
            func_02041f50(accoladeName, baseText);
            int length = func_020d2ff0(baseText);
            int y;
            int x = (0x80 - (length / 2) * 12) / 2;
            y = 6;
            if (length != func_020d2ff0(accoladeName)) y = 8;
            AppendPositionTag_02041a90(accoladeBuffer, x, y);
            AppendText_02042058(accoladeBuffer, accoladeName);
#else
            Struct_ov008_02187f6c_3* protagonist = (Struct_ov008_02187f6c_3*)GameState::GetInstance()->GetProtagonist();
                char* accoladeName = battleRecords->unknown_b8_ + 0x8e0;
                BackgroundLoader::AddLockGlobal();
                unsigned int natLength = 0;
                char innerFilePath[0x20];
                char gp2Path[0x40];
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
                AppendPositionTag_02041a90(accoladeBuffer, x, 6);
                if (accoladeName != NULL)
                    AppendText_02042058(accoladeBuffer, accoladeName);
#endif
            }
            else
            {
                int i;
                int rowCount = 3;
                char* flagManager = func_0205ec34();
                if (func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, 0x1198))
                    rowCount = 4;
                for (i = 0; i < rowCount; i++)
                {
                    AppendPositionTag_02041a90(accoladeBuffer, 4, i * 15 + 4);
                    AppendText_02042058(accoladeBuffer, ((StringList*)((Struct_0201099c_3*)&battleRecords->unknown_a0_))->GetString((short)(i + 0x82)));
                }
            }
        }
        #if defined(jpn)
    OpenTextWindow_0205d304(&battleRecords->unknown_130_, battleRecords->unknown_b8_, 0, 0, 0, 0, 0);
#else
    OpenTextWindow_0205d304(&battleRecords->unknown_130_, battleRecords->unknown_b8_, 0, 0, 0, 0, 0, 1);
#endif
        return;
    }
    battleRecords->unknown_130_.unknown_a0_ = LOW_REGION(0x12,0x16);
    battleRecords->unknown_130_.nextHeight_a2_ = 8;
    battleRecords->unknown_130_.nextX_a4_ = 1;
    battleRecords->unknown_130_.nextY_a6_ = 0xf;
    battleRecords->unknown_130_.unknown_a8_ = 4;
    battleRecords->unknown_130_.unknown_aa_ = 5;
    battleRecords->unknown_130_.nextCharacterAdvance_ac_ = 0xa;
    battleRecords->unknown_130_.nextLineHeight_ae_ = 0xe;
    battleRecords->unknown_130_.fontSize_b7_ = 0xa;
    battleRecords->unknown_130_.nextWindowId_b1_ = 4;
    battleRecords->unknown_130_.isNextWindowTransparent_b5_ = 1;
    battleRecords->unknown_130_.unknown_b6_ = 1;
    memset(battleRecords->unknown_b8_, 0, LOW_REGION(0x800,0x960));
    char* labelBuffer = battleRecords->unknown_b8_;
    if (labelBuffer != NULL)
    {
        GetMessageWindow_020421a0();
        if (clearRecords != NULL)
        {
#if defined(jpn)
            Struct_ov008_02187f6c_3* protagonist = (Struct_ov008_02187f6c_3*)GameState::GetInstance()->GetProtagonist();
            char* accoladeText = battleRecords->unknown_b8_ + 0x780;
            GetStringFromNAT(accoladeText, gProfileTitlePathFormat_ov008_jpn_0218c0d5, clearRecords->clearAccoladeId_12_7_, protagonist->pPartyMemberData_150_->unknown_49c_.gender_0_0_, 1);
            char plainText[0x80];
            __clear(plainText, sizeof(plainText));
            func_02041f50(accoladeText, plainText);
            int textLength = func_020d2ff0(plainText);
            int textY;
            int textX = (0x80 - (textLength / 2) * 12) / 2;
            textY = 6;
            if (textLength != func_020d2ff0(accoladeText)) textY = 8;
            AppendPositionTag_02041a90(labelBuffer, textX, textY);
            AppendText_02042058(labelBuffer, accoladeText);
#else
            Struct_ov008_02187f6c_3* protagonist = (Struct_ov008_02187f6c_3*)GameState::GetInstance()->GetProtagonist();
            char* accoladeText = battleRecords->unknown_b8_ + 0x8e0;
            BackgroundLoader::AddLockGlobal();
            unsigned int natSize = 0;
            char natPath[0x20];
            char archivePath[0x40];
            __clear(archivePath, sizeof(archivePath));
            __clear(natPath, sizeof(natPath));
            sprintf(archivePath, gProfileTitlePathFormat_ov008_0218b465, protagonist->pPartyMemberData_150_->unknown_49c_.gender_0_0_);
            sprintf(natPath, gProfileTitleFileNameFormat_ov008_0218b47c, protagonist->pPartyMemberData_150_->unknown_49c_.gender_0_0_);
            void* natFile = ExtractFileFromGP2((const char*)(archivePath), (const char*)(natPath), (unsigned int*)(&natSize));
            if (natFile != NULL)
                GetStringFromNAT((char*)(accoladeText), (void*)(natFile), natSize, (short)clearRecords->clearAccoladeId_12_7_);
            BackgroundLoader::RemoveLockGlobal();
            int textX = (0xa0 - func_020420e8(accoladeText, 1)) / 2;
            if (textX < 0)
                textX = 0;
            AppendPositionTag_02041a90(labelBuffer, textX, 6);
            if (accoladeText != NULL)
                AppendText_02042058(labelBuffer, accoladeText);
#endif
        }
        else
        {
            int i;
            int labelRowCount = 3;
            char* eventFlagManager = func_0205ec34();
            if (func_0206dfb0((int)eventFlagManager, (unsigned char*)eventFlagManager + 0x8c, 0x1198))
                labelRowCount = 4;
            for (i = 0; i < labelRowCount; i++)
            {
                AppendPositionTag_02041a90(labelBuffer, 4, i * 15 + 4);
                AppendText_02042058(labelBuffer, ((StringList*)((Struct_0201099c_3*)&battleRecords->unknown_a0_))->GetString((short)(i + 0x82)));
            }
        }
    }
    #if defined(jpn)
    OpenTextWindow_0205d304(&battleRecords->unknown_130_, battleRecords->unknown_b8_, 0, 0, 0, 0, 0);
#else
    OpenTextWindow_0205d304(&battleRecords->unknown_130_, battleRecords->unknown_b8_, 0, 0, 0, 0, 0, 0);
#endif
    battleRecords->unknown_130_.unknown_a0_ = LOW_REGION(5,3);
    battleRecords->unknown_130_.nextHeight_a2_ = 8;
    battleRecords->unknown_130_.nextX_a4_ = LOW_REGION(0x1a,0x1b);
    battleRecords->unknown_130_.nextY_a6_ = 0xf;
    battleRecords->unknown_130_.unknown_a8_ = 4;
    battleRecords->unknown_130_.unknown_aa_ = 5;
    battleRecords->unknown_130_.nextCharacterAdvance_ac_ = 0xa;
    battleRecords->unknown_130_.nextLineHeight_ae_ = 0xe;
    battleRecords->unknown_130_.fontSize_b7_ = 0xa;
    battleRecords->unknown_130_.nextWindowId_b1_ = 5;
    battleRecords->unknown_130_.isNextWindowTransparent_b5_ = 1;
    battleRecords->unknown_130_.unknown_b6_ = 1;
    memset(battleRecords->unknown_b8_, 0, LOW_REGION(0x800,0x960));
    AppendListCompletionText_ov008_02188408(battleRecords, battleRecords->unknown_b8_, 1, clearRecords);
    #if defined(jpn)
    OpenTextWindow_0205d304(&battleRecords->unknown_130_, battleRecords->unknown_b8_, 0, 0, 0, 0, 0);
#else
    OpenTextWindow_0205d304(&battleRecords->unknown_130_, battleRecords->unknown_b8_, 0, 0, 0, 0, 0, 0);
#endif
}

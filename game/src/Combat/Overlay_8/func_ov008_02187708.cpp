#include <globaldefs.h>
extern unsigned char g_fileScratchSpace[0x30000];
#include <Memory/SafeAllocator.h>
#include <World/Object3D.h>
#include <Filesystem/BackgroundLoader.h>
#include "Resource/StringList.h"
#include "Filesystem/FileIO.h"

#if defined(jpn)
#include <Filesystem/FileIO.h>
struct Struct_ov008_02187278 {
    char unknown_0_[0x14];
    short titleId_14_;
    unsigned char gender_16_0_ : 1;
};

struct Struct_ov008_021842a0_2 {
    char unknown_0_[0xa0];
    char unknown_a0_[0x18];
    char unknown_b8_[0xb2c - 0xb8];
    const void* unknown_b2c_;
    Struct_ov008_02187278* unknown_b30_;
    void* pRecordsSummary_b34_;
    void* unknown_b38_;
};

struct Struct_ov005_0215840c_2 {
    char unknown_0_[0x49c];
    unsigned char gender_49c_0_ : 1;
    char unknown_49d_[0x8b8 - 0x49d];
    int vocation_8b8_;
};

struct GameObject {
    char unknown_0_[0x134];
    void* unknown_134_;
    char unknown_138_[0x144 - 0x138];
    Struct_ov005_0215840c_2* unknown_144_;
};

struct GameState {
    static GameState* GetInstance();
    GameObject* GetProtagonist();
};

struct Struct_ov008_02187708 {
    unsigned int unknown_0_0_ : 19;
    int titleId_2_3_ : 11;
    unsigned int unknown_3_6_ : 2;
};

static inline char* inline_ov008_02187708(GameState* arg0)
{
    return (char*)arg0 + 0x543c;
}

struct MessageWindow_02021b84;
struct Struct_ov008_021843f8_2;
struct StringList_020727d8;
struct Struct_0201099c_3;
struct StringList_02072a68_2;
struct Struct_02013fb4;

struct Struct_ov008_02185dc0 {
    int unknown_0_[2];
};

extern char gProfileTitlePathFormat_ov008_jpn_0218c0d5[];
extern char data_ov008_0218c0fc[];

extern "C" MessageWindow_02021b84* GetMessageWindow_020421a0();
extern "C" void ResetStringList_020727d8(StringList_020727d8* stringList);
extern "C" const char* FindStringInList_02072a68(StringList_02072a68_2* stringList, int stringId);
extern "C" void LoadStringById_02072928(void* stringList, Struct_02013fb4* scriptData, int scriptSize, int stringId, void* destination, unsigned char skippedStringCount);
extern "C" void SetMessageString_02046574(MessageWindow_02021b84* window, int index, const void* text);
extern "C" void AppendText_02042058(char* buffer, const char* text);
extern "C" void ClearMessageParams_02046380(MessageWindow_02021b84* window);
extern "C" void func_020474a8(MessageWindow_02021b84* arg0, int arg1, const char* arg2, char* arg3);
extern "C" void __clear(void* arg0, unsigned long arg1);

static inline bool inline_ov008_02187708_2(const Struct_ov008_021842a0_2* arg0)
{
    return arg0->unknown_b2c_ != NULL;
}

static inline unsigned int inline_ov008_02187708_3(const Struct_ov008_021842a0_2* arg0)
{
    return arg0->unknown_b30_->gender_16_0_;
}

// JPN: AppendBattleRecordsHeading_ov008_02187708
extern "C" ARM void AppendBattleRecordsHeading_ov008_02187708(Struct_ov008_021842a0_2* battleRecords, char* buffer, Struct_ov008_021843f8_2* clearRecords)
{
    if (buffer == NULL)
        return;
    GameState* gameState = GameState::GetInstance();
    BackgroundLoader::GetInstance();
    MessageWindow_02021b84* messageWindow = GetMessageWindow_020421a0();
    short titleId = 0;
    char titleNameBuffer[0x40];
    __clear(titleNameBuffer, sizeof(titleNameBuffer));
    short gender = 0;
    ClearMessageParams_02046380(messageWindow);
    if (!inline_ov008_02187708_2(battleRecords))
    {
        char* profileBase = inline_ov008_02187708(gameState);
        titleId = ((Struct_ov008_02187708*)(profileBase + 4))->titleId_2_3_;
        GameObject* protagonist = gameState->GetProtagonist();
        if (protagonist != NULL)
        {
            if (titleId <= 0)
                titleId = 700 + protagonist->unknown_144_->vocation_8b8_;
            gender = protagonist->unknown_144_->gender_49c_0_;
            SetMessageString_02046574(messageWindow, 1, protagonist->unknown_134_);
        }
    }
    else
    {
        if (battleRecords->unknown_b30_ != NULL)
            titleId = battleRecords->unknown_b30_->titleId_14_;
        gender = inline_ov008_02187708_3(battleRecords);
        SetMessageString_02046574(messageWindow, 1, battleRecords->unknown_b2c_);
    }
    if (titleId > 0)
    {
        Struct_ov008_02185dc0 stringList;
        ResetStringList_020727d8((StringList_020727d8*)&stringList);
        const char* titleName = NULL;
        unsigned int scriptSize = 0;
        if (titleId < 700)
        {
            if (battleRecords->unknown_b38_ != NULL)
            {
                titleName = ((StringList*)((Struct_0201099c_3*)battleRecords->unknown_b38_))->GetString(titleId);
            }
            else
            {
                titleName = GetStringFromNAT(titleNameBuffer, gProfileTitlePathFormat_ov008_jpn_0218c0d5, titleId, gender, 1);
            }
        }
        else
        {
            if (battleRecords->pRecordsSummary_b34_ != NULL)
            {
                titleName = FindStringInList_02072a68((StringList_02072a68_2*)battleRecords->pRecordsSummary_b34_, (short)(titleId + 20000));
            }
            else
            {
                char var17[0x40] = "data/bin/";
                AppendText_02042058(var17, data_ov008_0218c0fc);
                BackgroundLoader::AddLockGlobal();
                void* scriptData = LoadFileIntoMemory(var17, g_fileScratchSpace, &scriptSize);
                if (scriptData != NULL)
                {
                    LoadStringById_02072928(&stringList, (Struct_02013fb4*)scriptData, scriptSize, (short)(titleId + 20000), titleNameBuffer, 0);
                    titleName = titleNameBuffer;
                }
                BackgroundLoader::RemoveLockGlobal();
            }
        }
        SetMessageString_02046574(messageWindow, 0, titleName);
    }
    int headingStringId = 100;
    if (clearRecords != NULL)
        headingStringId = 101;
    func_020474a8(messageWindow, 10, ((StringList*)((Struct_0201099c_3*)&battleRecords->unknown_a0_))->GetString(headingStringId), buffer);
}
#else

struct Struct_01ff8b48_26 {
    unsigned short unknown_0_;
    unsigned char unknown_2_;
    unsigned char unknown_3_;
};

struct Struct_ov008_021843f8_2;

struct Struct_ov008_02187278 {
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
    short titleId_14_;
    unsigned char gender_16_0_ : 1;
    unsigned char unknown_16_1_ : 4;
    unsigned char unknown_16_5_ : 3;
    unsigned char unknown_17_;
};

struct Struct_01ff8b48_13 {
    int unknown_0_[0x18 / 4];
};

struct Struct_ov008_02185dc0 {
    int unknown_0_[2];
};

struct Struct_ov003_021594c4 {
    int unknown_0_[0x20 / 4];
};

struct Struct_02081870_2 {
    int unknown_0_[0xbc / 4];
};

struct Struct_ov006_02158478 {
    int unknown_0_[0xe0 / 4];
};

struct Struct_ov009_02186e00_2 {
    int unknown_0_[0x40 / 4];
};

struct Struct_ov008_021842a0_2 {
    SafeAllocator unknown_0_;
    SafeAllocator subBGAllocator_14_;
    SafeAllocator unknown_28_;
    SafeAllocator spriteAllocator_3c_;
    SafeAllocator subSpriteAllocator_50_;
    SafeAllocator unknown_64_;
    SafeAllocator workAllocator_78_;
    SafeAllocator accoladeTableAllocator_8c_;
    Struct_01ff8b48_13 unknown_a0_;
    char* unknown_b8_;
    char unknown_bc_[0x14];
    Struct_ov003_021594c4 unknown_d0_[3];
    Struct_02081870_2 unknown_130_;
    Struct_ov006_02158478 unknown_1ec_[6];
    void* unknown_72c_;
    void* unknown_730_;
    void* unknown_734_;
    void* unknown_738_;
    void* unknown_73c_;
    void* unknown_740_;
    unsigned char unknown_744_[8];
    unsigned char entryCount_74c_;
    Struct_ov009_02186e00_2 unknown_750_;
    Object3D obj3D_790_;
    char camera_83c_[0x2c8];
    void* pSelectionScript_b04_;
    void* pAccoladeDisplay_b08_;
    void* pDisplayEntry_b0c_;
    signed char state_b10_;
    unsigned char step_b11_;
    unsigned char loadStep_b12_;
    unsigned char unknown_b13_;
    short commentId_b14_;
    short commentFileId_b16_;
    int flags_b18_;
    int unknown_b1c_;
    int loadTaskId_b20_;
    int isSubScreenOnly_b24_;
    unsigned char listId_b28_;
    unsigned char firstVisibleIndex_b29_;
    unsigned char isHostDisconnectHandled_b2a_;
    int unknown_b2c_;
    const void* unknown_b30_;
    Struct_ov008_02187278* pRecordsSummary_b34_;
    void* unknown_b38_;
    void* pAccoladeNames_b3c_;
    Struct_01ff8b48_26 unknown_b40_[2];
};

struct Struct_ov005_0215840c_2 {
    char unknown_0_[0x49c];
    unsigned char gender_49c_0_ : 1;
    char unknown_49d_[0x950 - 0x49d];
    int vocation_950_;
};

struct GameObject {
    char unknown_0_[0x150];
    Struct_ov005_0215840c_2* unknown_150_;
};

struct GameState {
    static GameState* GetInstance();
    GameObject* GetProtagonist();
};

struct Struct_ov008_02187708 {
    unsigned int unknown_0_0_ : 19;
    int titleId_2_3_ : 11;
    unsigned int unknown_3_6_ : 2;
};

static inline char* inline_ov008_02187708(GameState* arg0)
{
    return (char*)arg0 + 0x569c;
}

struct MessageWindow_02021b84 {
    char unknown_0_[0x10];
    void* pTargetNoun_10_;
};

struct Struct_ov008_02187708_2 {
    int unknown_0_[3];
};

struct StringList_020727d8;
struct Struct_0201099c_3;
struct StringList_02072a68_2;
struct Struct_02013fb4;
struct Struct_02046574_2;

extern char gProfileTitlePathFormat_ov008_0218b465[];
extern char gProfileTitleFileNameFormat_ov008_0218b47c[];
extern char gProfileStringPath_ov008_0218b49b[];
extern char gProfileStringFileName_ov008_0218b4b0[];
extern char data_ov008_0218b4c1[];

extern "C" MessageWindow_02021b84* GetMessageWindow_020421a0();
extern "C" void InitNoun_020e46c4(void* noun);
extern "C" void InitMemberNoun_020e4c74(void* noun, GameObject* member);
extern "C" void ResetStringList_020727d8(StringList_020727d8* stringList);
extern "C" const char* FindStringInList_02072a68(StringList_02072a68_2* stringList, int stringId);
extern "C" void LoadStringById_02072928(void* stringList, Struct_02013fb4* scriptData, int scriptSize, int stringId, void* destination, unsigned char skippedStringCount);
extern "C" void SetMessageString_02046574(Struct_02046574_2* window, int index, char* text);
extern "C" char* func_020d2f88(char* arg0, char* arg1);
extern "C" void func_02041a5c(char* arg0, int arg1);
extern "C" void AppendText_02042058(char* buffer, const char* text);

extern "C" {
void __clear(void* arg0, unsigned long arg1);
int sprintf(char* arg0, const char* arg1, ...);
void ClearMessageParams_02046380(MessageWindow_02021b84* window);
void func_02042764(const void* arg0, char* arg1, int arg2);
void SetNoun_020e4b34(Struct_ov008_02187708_2* noun, char* singularText, char* pluralText, int singularIndefiniteArticle, int pluralIndefiniteArticle, int singularDefiniteArticle, int pluralDefiniteArticle, int gender, int isPluralOnly,
                   int isProperName, int hasInitialVowelSound, int isInitialVowelFromText);
void func_02046608(MessageWindow_02021b84* arg0, int arg1, const char* arg2, char* arg3, int arg4, int arg5, int arg6);
int func_020420e8(const char* arg0, int arg1);
}

// USA: AppendBattleRecordsHeading_ov008_02187708
extern "C" ARM void AppendBattleRecordsHeading_ov008_02187708(Struct_ov008_021842a0_2* battleRecords, char* buffer, Struct_ov008_021843f8_2* clearRecords)
{
    if (buffer == NULL)
        return;
    GameState* gameState = GameState::GetInstance();
    BackgroundLoader::GetInstance();
    MessageWindow_02021b84* messageWindow = GetMessageWindow_020421a0();
    char ownerNameText[0x30];
    __clear(ownerNameText, sizeof(ownerNameText));
    short titleId = 0;
    char titleNameBuffer[0x40];
    __clear(titleNameBuffer, sizeof(titleNameBuffer));
    unsigned int gender = 0;
    ClearMessageParams_02046380(messageWindow);
    Struct_ov008_02187708_2 protagonistNoun;
    Struct_ov008_02187708_2 ownerNoun;
    const void* ownerName = battleRecords->unknown_b30_;
    if (ownerName == NULL)
    {
        char* profileBase = inline_ov008_02187708(gameState);
        titleId = ((Struct_ov008_02187708*)(profileBase + 4))->titleId_2_3_;
        GameObject* protagonist = gameState->GetProtagonist();
        if (protagonist != NULL)
        {
            if (titleId <= 0)
            {
                Struct_ov005_0215840c_2* memberData = protagonist->unknown_150_;
                int vocationTitleBaseId = 0x50dc;
                if (memberData->gender_49c_0_ == 1)
                    vocationTitleBaseId = 0x510e;
                titleId = vocationTitleBaseId - 20000 + memberData->vocation_950_;
            }
            gender = protagonist->unknown_150_->gender_49c_0_;
            InitNoun_020e46c4(&protagonistNoun);
            InitMemberNoun_020e4c74(&protagonistNoun, protagonist);
            messageWindow->pTargetNoun_10_ = &protagonistNoun;
        }
    }
    else
    {
        Struct_ov008_02187278* recordsSummary = battleRecords->pRecordsSummary_b34_;
        if (recordsSummary != NULL)
            titleId = recordsSummary->titleId_14_;
        gender = recordsSummary->gender_16_0_;
        func_02042764(ownerName, ownerNameText, 1);
        InitNoun_020e46c4(&ownerNoun);
        SetNoun_020e4b34(&ownerNoun, ownerNameText, ownerNameText, 0, 0, 0, 0, gender, 0, 1, 0, 1);
        messageWindow->pTargetNoun_10_ = &ownerNoun;
    }
    if (titleId > 0)
    {
        Struct_ov008_02185dc0 stringList;
        ResetStringList_020727d8((StringList_020727d8*)&stringList);
        const char* titleName = NULL;
        unsigned int scriptSize = 0;
        if (titleId < 700)
        {
            if (battleRecords->pAccoladeNames_b3c_ != NULL)
            {
                titleName = ((StringList*)((Struct_0201099c_3*)battleRecords->pAccoladeNames_b3c_))->GetString(titleId);
            }
            else
            {
                BackgroundLoader::AddLockGlobal();
                unsigned int var17 = 0;
                char gp2Path[0x40];
                char innerFilePath[0x20];
                __clear(gp2Path, sizeof(gp2Path));
                __clear(innerFilePath, sizeof(innerFilePath));
                sprintf(gp2Path, gProfileTitlePathFormat_ov008_0218b465, gender);
                sprintf(innerFilePath, gProfileTitleFileNameFormat_ov008_0218b47c, gender);
                void* nat = ExtractFileFromGP2((const char*)(gp2Path), (const char*)(innerFilePath), (unsigned int*)(&var17));
                if (nat != NULL)
                    titleName = ((const char*)GetStringFromNAT((char*)(titleNameBuffer), (void*)(nat), var17, titleId));
                BackgroundLoader::RemoveLockGlobal();
            }
        }
        else
        {
            if (battleRecords->unknown_b38_ != NULL)
            {
                titleName = FindStringInList_02072a68((StringList_02072a68_2*)battleRecords->unknown_b38_, (short)(titleId + 20000));
            }
            else
            {
                BackgroundLoader::AddLockGlobal();
                void* scriptData = ExtractFileFromGP2((const char*)(gProfileStringPath_ov008_0218b49b), (const char*)(gProfileStringFileName_ov008_0218b4b0), (unsigned int*)(&scriptSize));
                if (scriptData != NULL)
                {
                    LoadStringById_02072928(&stringList, (Struct_02013fb4*)scriptData, scriptSize, (short)(titleId + 20000), titleNameBuffer, 0);
                    titleName = titleNameBuffer;
                }
                BackgroundLoader::RemoveLockGlobal();
            }
        }
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, (char*)titleName);
    }
    char* textBuffer = battleRecords->unknown_b8_;
    int headingStringId = 100;
    int wrapWidth = 0xee;
    if (clearRecords != NULL)
    {
        headingStringId = 101;
        wrapWidth = 0xdf;
    }
    func_02046608(messageWindow, 10, ((StringList*)((Struct_0201099c_3*)&battleRecords->unknown_a0_))->GetString(headingStringId), textBuffer + 0x760, wrapWidth, 1, 0);
    int y = 7;
    if (func_020d2f88(textBuffer + 0x760, data_ov008_0218b4c1) != NULL)
        y = 2;
    if (clearRecords != NULL)
    {
        battleRecords->unknown_b2c_ = (func_020420e8(textBuffer + 0x760, 0) + 0x10) << 12;
        if (y == 2)
            battleRecords->unknown_b2c_ = 0xe0000;
    }
    func_02041a5c(buffer, y);
    AppendText_02042058(buffer, textBuffer + 0x760);
}
#endif

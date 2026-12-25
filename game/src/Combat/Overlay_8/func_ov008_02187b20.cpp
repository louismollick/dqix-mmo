#if defined(jpn)

#define LOW_REGION(j, u) (j)
#else
#define LOW_REGION(j, u) (u)
#endif
#include <globaldefs.h>

#include <Memory/SafeAllocator.h>
#include <World/Object3D.h>
#include <GameState/GameState.h>
#include "Resource/StringList.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


struct Struct_01ff8b48_26 {
    unsigned short unknown_0_;
    unsigned char unknown_2_;
    unsigned char unknown_3_;
};

struct Struct_ov008_021843f8_2 {
    Struct_01ff8b48_26 unknown_0_[2];
    unsigned int battleVictoryCount_8_0_ : 17;
    unsigned int unknown_a_1_ : 7;
    unsigned int unknown_b_0_ : 7;
    unsigned int unknown_b_7_ : 1;
    unsigned int alchemyCount_c_0_ : 17;
    unsigned int unknown_e_1_ : 7;
    unsigned int unknown_f_0_ : 7;
    unsigned int unknown_f_7_ : 1;
    unsigned int accoladeCount_10_0_ : 9;
    unsigned int completedGrottoCount_11_1_ : 14;
    unsigned int clearAccoladeId_12_7_ : 9;
    unsigned int completedQuestCount_14_0_ : 8;
    unsigned int canvassedGuestCount_15_0_ : 14;
    unsigned int unknown_16_6_ : 10;
};

struct Struct_ov008_021843f8_3 {
    Struct_01ff8b48_26 unknown_0_;
    Struct_01ff8b48_26 unknown_4_;
    unsigned int battleVictoryCount_8_0_ : 24;
    unsigned int completedQuestCount_b_0_ : 8;
    unsigned int unknown_c_0_ : 7;
    unsigned int unknown_c_7_ : 7;
    unsigned int completedGrottoCount_d_6_ : 14;
    unsigned int unknown_f_4_ : 4;
    unsigned int accoladeCount_10_0_ : 9;
    unsigned int canvassedGuestCount_11_1_ : 14;
    unsigned int unknown_12_7_ : 9;
};

struct Struct_ov000_021735d0 {
    unsigned int unknown_0_[15];
};

struct Struct_ov008_021843f8 {
    Struct_ov000_021735d0 unknown_0_;
    Struct_ov008_021843f8_3 battleRecords_3c_;
};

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
#if !defined(jpn)
    int unknown_b2c_;
#endif
    const void* unknown_b30_;
    Struct_ov008_02187278* pRecordsSummary_b34_;
    void* unknown_b38_;
    void* pAccoladeNames_b3c_;
    Struct_01ff8b48_26 unknown_b40_[2];
};

struct MessageWindow_020465c0;
struct Struct_0201099c_3;

#if !defined(jpn)
extern char data_ov008_0218b4c3[];
#endif

extern "C" unsigned char* GetMessageWindow_020421a0();
extern "C" void GetAlchemyCount_020ac0b4(void* count);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0* window, int index, int number);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char* window, int index, unsigned char width);
extern "C" void SetMessageNumberAlignment_020465d8(unsigned char* window, int index, unsigned char alignment);
extern "C" void AppendTextColorTag_02041e70(char* buffer, int colorIndex);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);
extern "C" void AppendPositionTag_02041a90(char* buffer, int x, int y);
extern "C" void AppendText_02042058(char* buffer, const char* text);

extern "C" {
void __clear(void* arg0, unsigned long arg1);
void ClearMessageParams_02046380(unsigned char* window);
char* func_0205ec34();
}

// USA: AppendBattleRecordsCounts_ov008_02187b20
extern "C" ARM void AppendBattleRecordsCounts_ov008_02187b20(Struct_ov008_021842a0_2* battleRecords, char* buffer, Struct_ov008_021843f8_2* clearRecords)
{
    Struct_ov008_021843f8* recordsBase;
    int rowY;
    if (buffer == NULL)
        return;
    unsigned char* messageWindow = GetMessageWindow_020421a0();
    int battleVictoryCount;
    unsigned int alchemyCount;
    unsigned char shownRowMask;
    alchemyCount = 0;
    recordsBase = (Struct_ov008_021843f8*)((char*)GameState::GetInstance() + LOW_REGION(0x2c4 + 0x7000, 0x104 + 0x7400));
    int accoladeCount;
    Struct_ov008_02187278* recordsSummary = battleRecords->pRecordsSummary_b34_;
    int completedQuestCount;
    int completedGrottoCount;
    int canvassedGuestCount;
    if (recordsSummary != NULL)
    {
        battleVictoryCount = recordsSummary->battleVictoryCount_5_6_;
        alchemyCount = recordsSummary->alchemyCount_1_6_;
        accoladeCount = battleRecords->pRecordsSummary_b34_->accoladeCount_c_0_;
        completedQuestCount = battleRecords->pRecordsSummary_b34_->completedQuestCount_10_0_;
        completedGrottoCount = battleRecords->pRecordsSummary_b34_->completedGrottoCount_d_2_;
        canvassedGuestCount = battleRecords->pRecordsSummary_b34_->canvassedGuestCount_11_1_;
    }
    else if (clearRecords != NULL)
    {
        battleVictoryCount = clearRecords->battleVictoryCount_8_0_;
        alchemyCount = clearRecords->alchemyCount_c_0_;
        accoladeCount = clearRecords->accoladeCount_10_0_;
        completedQuestCount = clearRecords->completedQuestCount_14_0_;
        completedGrottoCount = clearRecords->completedGrottoCount_11_1_;
        canvassedGuestCount = clearRecords->canvassedGuestCount_15_0_;
    }
    else
    {
        battleVictoryCount = recordsBase->battleRecords_3c_.battleVictoryCount_8_0_;
        GetAlchemyCount_020ac0b4(&alchemyCount);
        accoladeCount = recordsBase->battleRecords_3c_.accoladeCount_10_0_;
        completedQuestCount = recordsBase->battleRecords_3c_.completedQuestCount_b_0_;
        completedGrottoCount = recordsBase->battleRecords_3c_.completedGrottoCount_d_6_;
        canvassedGuestCount = recordsBase->battleRecords_3c_.canvassedGuestCount_11_1_;
    }
    if (battleRecords->pDisplayEntry_b0c_ != NULL)
        accoladeCount--;
    if (battleVictoryCount > 99999)
        battleVictoryCount = 99999;
    if ((int)alchemyCount > 99999)
        alchemyCount = 99999;
    if (accoladeCount > 999)
        accoladeCount = 999;
    if (completedQuestCount > 999)
        completedQuestCount = 999;
    if (completedGrottoCount > 9999)
        completedGrottoCount = 9999;
    if (canvassedGuestCount > 9999)
        canvassedGuestCount = 9999;
    ClearMessageParams_02046380(messageWindow);
    SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 0, battleVictoryCount);
    SetMessageNumberWidth_020465f0(messageWindow, 0, 5);
    SetMessageNumberAlignment_020465d8(messageWindow, 0, 1);
    SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 1, alchemyCount);
    SetMessageNumberWidth_020465f0(messageWindow, 1, 5);
    SetMessageNumberAlignment_020465d8(messageWindow, 1, 1);
    SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 2, accoladeCount);
    SetMessageNumberWidth_020465f0(messageWindow, 2, LOW_REGION(3, 5));
    char* flagManager;
    SetMessageNumberAlignment_020465d8(messageWindow, 2, 1);
    SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 3, completedQuestCount);
    SetMessageNumberWidth_020465f0(messageWindow, 3, LOW_REGION(3, 5));
    SetMessageNumberAlignment_020465d8(messageWindow, 3, 1);
    SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 4, completedGrottoCount);
    SetMessageNumberWidth_020465f0(messageWindow, 4, LOW_REGION(4, 5));
    SetMessageNumberAlignment_020465d8(messageWindow, 4, 1);
    SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 5, canvassedGuestCount);
    SetMessageNumberWidth_020465f0(messageWindow, 5, LOW_REGION(4, 5));
    SetMessageNumberAlignment_020465d8(messageWindow, 5, 1);
    AppendTextColorTag_02041e70(buffer, 0xe);
    flagManager = func_0205ec34();
    shownRowMask = 0;
    if (clearRecords != NULL)
    {
        for (int i = 0; i < 6; i++)
            shownRowMask += 1 << i;
    }
    else
    {
        shownRowMask += 1;
        if (func_0206dfb0((int)flagManager, (unsigned char*)(flagManager + 0x8c), 0x1198))
            shownRowMask += 2;
        shownRowMask += 4;
        if (recordsBase->battleRecords_3c_.completedQuestCount_b_0_ != 0)
            shownRowMask += 8;
        if (recordsBase->battleRecords_3c_.completedGrottoCount_d_6_ != 0)
            shownRowMask += 0x10;
        if (func_0206dfb0((int)flagManager, (unsigned char*)(flagManager + 0x8c), 0x1199))
            shownRowMask += 0x20;
    }
    int rowIndex = 0;
    for (int i = 0; i < 6; i++)
    {
        if (shownRowMask & (1 << i))
        {
#if defined(jpn)
            AppendPositionTag_02041a90(buffer, 2, rowIndex * 15 + 1);
            AppendText_02042058(buffer, ((StringList*)((Struct_0201099c_3*)&battleRecords->unknown_a0_))->GetString((short)(i + 0x78)));
#else
            char labelText[0x40];
            rowY = rowIndex * 14;
            AppendPositionTag_02041a90(buffer, 2, rowY + 7);
            __clear(labelText, sizeof(labelText));
            const char* rowText = ((StringList*)((Struct_0201099c_3*)&battleRecords->unknown_a0_))->GetString((short)(i + 0x78));
            memcpy(labelText, rowText, strlen(rowText));
            char* valueTag = strstr(labelText, data_ov008_0218b4c3);
            if (valueTag != NULL)
                *valueTag = 0;
            AppendText_02042058(buffer, labelText);
            AppendPositionTag_02041a90(buffer, 0x62, rowY + 7);
            AppendText_02042058(buffer, ((StringList*)((Struct_0201099c_3*)&battleRecords->unknown_a0_))->GetString((short)(i + 500)));
#endif
            rowIndex++;
        }
    }
}

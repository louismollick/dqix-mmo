#if defined(jpn)

#define LOW_REGION(j, u) (j)
#else
#define LOW_REGION(j, u) (u)
#endif
#include <globaldefs.h>
#include "GameState/BattleRecordSnapshot.h"
#include "GameState/GameState.h"
#include "World/Object3D.h"

#include <Memory/SafeAllocator.h>
#include "Resource/StringList.h"

struct Struct_ov008_021843f8_2 {
    PlayTime_020ac4f8 unknown_0_[2];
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
    PlayTime_020ac4f8 unknown_b40_[2];
};

struct Struct_0201099c_3;

extern "C" void* GetMessageWindow_020421a0();
extern "C" void AppendTextColorTag_02041e70(char* buffer, int colorIndex);
extern "C" void func_02041a5c(char* arg0, int arg1);
extern "C" void AppendText_02042058(char* buffer, const char* text);

extern "C" {
void __clear(void* arg0, unsigned long arg1);
int sprintf(char* arg0, const char* arg1, ...);
}

#if defined(jpn)
struct MessageWindow_020465c0;
extern "C" void ClearMessageParams_02046380(void*);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0*, int, int);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char*, int, unsigned char);
extern "C" void SetMessageNumberAlignment_020465d8(unsigned char*, int, unsigned char);
extern "C" void func_020474a8(void*, int, const char*, char*);
#endif

// USA: func_ov008_02187278
extern "C" ARM void func_ov008_02187278(Struct_ov008_021842a0_2* arg0, char* arg1, int arg2, Struct_ov008_021843f8_2* arg3)
{
    if (arg1 == NULL)
        return;
    PlayTime_020ac4f8* var0 = NULL;
    PlayTime_020ac4f8 var1;
    ClearPlayTime_ov008_02184598(&var1);
    if (arg2 == 0)
    {
        Struct_ov008_02187278* var2 = arg0->pRecordsSummary_b34_;
        var0 = &arg0->unknown_b40_[0];
        if (var2 != NULL)
        {
            var0 = &var1;
            var1.hours_0_ = var2->unknown_0_0_;
            var1.minutes_2_ = arg0->pRecordsSummary_b34_->unknown_8_0_;
        }
        else if (arg3 != NULL)
        {
            var0 = &arg3->unknown_0_[0];
        }
    }
    else if (arg2 == 1)
    {
        Struct_ov008_02187278* var3 = arg0->pRecordsSummary_b34_;
        var0 = &arg0->unknown_b40_[1];
        if (var3 != NULL)
        {
            var0 = &var1;
            var1.hours_0_ = var3->unknown_4_0_;
            var1.minutes_2_ = arg0->pRecordsSummary_b34_->unknown_8_7_;
        }
        else if (arg3 != NULL)
        {
            var0 = &arg3->unknown_0_[1];
        }
    }
    if (var0 == NULL)
        return;
    GameState::GetInstance();
#if defined(jpn)
    void* var4 = GetMessageWindow_020421a0();
    char var5[0x40];
    __clear(var5, sizeof(var5));
    ClearMessageParams_02046380(var4);
    SetMessageNumber_020465c0((MessageWindow_020465c0*)var4, 0, var0->hours_0_);
    SetMessageNumberWidth_020465f0((unsigned char*)var4, 0, 4);
    SetMessageNumberAlignment_020465d8((unsigned char*)var4, 0, 1);
    SetMessageNumber_020465c0((MessageWindow_020465c0*)var4, 1, var0->minutes_2_);
    SetMessageNumberWidth_020465f0((unsigned char*)var4, 1, 2);
    SetMessageNumberAlignment_020465d8((unsigned char*)var4, 1, 1);
    func_020474a8(var4, 10, ((StringList*)((Struct_0201099c_3*)&arg0->unknown_a0_))->GetString(0x6e), var5);
    AppendTextColorTag_02041e70(arg1, 0xe);
    AppendText_02042058(arg1, var5);
#else
    GetMessageWindow_020421a0();
    AppendTextColorTag_02041e70(arg1, 0xe);
    func_02041a5c(arg1, 2);
    char var6[0x40];
    __clear(var6, sizeof(var6));
    const char* var7 = ((StringList*)((Struct_0201099c_3*)&arg0->unknown_a0_))->GetString(0x6e);
    if (var7 != NULL)
        sprintf(var6, var7, var0->hours_0_, var0->minutes_2_);
    AppendText_02042058(arg1, var6);
#endif
}

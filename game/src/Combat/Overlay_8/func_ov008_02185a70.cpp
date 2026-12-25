#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#if defined(jpn)
#define func_ov008_02188d74 func_ov008_02189a9c
#define func_ov008_0218712c func_ov008_02188008
#endif

#include <Memory/SafeAllocator.h>
#include <World/Object3D.h>
#include <Resource/MessageSystem.h>
#include <Filesystem/BackgroundLoader.h>
#include "Input/Input.h"
#include "Resource/GameResources.h"

struct Struct_01ff8b48_26 {
    unsigned short unknown_0_;
    unsigned char unknown_2_;
    unsigned char unknown_3_;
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
    char unknown_0_[0xc2];
    unsigned short palette_c2_;
    char unknown_c4_[0xe0 - 0xc4];
};

struct Struct_ov009_02186e00_2 {
    int unknown_0_[0x40 / 4];
};

struct Struct_ov008_02185a70 {
    char unknown_0_[0x438];
    unsigned short flags_438_;
    char unknown_43a_[0x44c - 0x43a];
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
    Struct_ov008_02185a70* pAccoladeDisplay_b08_;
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
    void* pRecordsSummary_b34_;
    void* unknown_b38_;
    void* pAccoladeNames_b3c_;
    Struct_01ff8b48_26 unknown_b40_[2];

    int inline_ov008_02185a70(int arg0)
    {
        return flags_b18_ & arg0 ? 1 : 0;
    }
};

struct GameResources;
struct TextWindowManager_0205d6a0;
struct Struct_ov008_02184a4c_13;
struct TextWindowManager_0205d81c;

extern "C" MessageWindow_02021b84* GetMessageWindow_020421a0();
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0* windowManager, int isAll);
void SetMainBrightness(GameResources* resources, int screen, int brightness);
extern "C" void func_ov008_02187664(Struct_ov008_02184a4c_13* arg0, int arg1);
extern "C" Struct_ov006_02158478* FindTextWindow_0205d81c(TextWindowManager_0205d81c* windowManager, int windowId);
int IsBrightnessTransitionActive(GameResources* resources);

extern "C" {
void InitAccoladeDisplay_ov023_021eb138(Struct_ov008_02185a70* display, int kind);
void AllocateAccoladeDisplayBuffers_ov023_021eb080(Struct_ov008_02185a70* display, SafeAllocator* allocator);
void SetAccoladeDisplayEntries_ov023_021eb564(Struct_ov008_02185a70* display, void* entries, int entryCount);
void DestroyAccoladeDisplay_ov023_021eb26c(Struct_ov008_02185a70* display);
void func_ov008_02186964(Struct_ov008_021842a0_2* arg0);
int func_ov008_02188d74(Struct_ov008_021842a0_2* arg0);
int LoadBattleRecordsSubScreenBG_ov008_02188a54(Struct_ov008_021842a0_2* battleRecords, int isClearRecords);
void func_ov008_0218712c(Struct_ov008_021842a0_2* arg0, void* arg1);
void func_ov008_02187a70(Struct_ov008_021842a0_2* arg0, void* arg1);
void OpenListCompletionWindows_ov008_02187f6c(Struct_ov008_021842a0_2* battleRecords, void* clearRecords);
void BuildBattleRecordsMenuEntries_ov008_02186cec(Struct_ov008_021842a0_2* battleRecords);
}

// USA: ShowAwardedAccolade_ov008_02185a70
extern "C" ARM void ShowAwardedAccolade_ov008_02185a70(Struct_ov008_021842a0_2* battleRecords, unsigned int tickCount)
{
    MessageWindow_02021b84* messageWindow = GetMessageWindow_020421a0();
    GameResources* gameResources = GetGameResources();
    BackgroundLoader::GetInstance();
    FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
    unsigned char step = battleRecords->step_b11_;
    if (step >= 2)
        messageWindow->nextPageMarkerCounter_19ae_ = 0;
    if (step == 0)
    {
        if (messageWindow->messageState_9a0_ != 3)
            return;
        battleRecords->step_b11_++;
    }
    if (step == 1 && (g_keyManager.TestKeysPressed(0xff3) || g_touchInput.pressed_))
        battleRecords->step_b11_++;
    if (step == 2)
    {
        battleRecords->pAccoladeDisplay_b08_ = (Struct_ov008_02185a70*)battleRecords->workAllocator_78_.Allocate(sizeof(Struct_ov008_02185a70));
        InitAccoladeDisplay_ov023_021eb138(battleRecords->pAccoladeDisplay_b08_, 0);
        AllocateAccoladeDisplayBuffers_ov023_021eb080(battleRecords->pAccoladeDisplay_b08_, &battleRecords->workAllocator_78_);
        SetAccoladeDisplayEntries_ov023_021eb564(battleRecords->pAccoladeDisplay_b08_, battleRecords->pDisplayEntry_b0c_, 1);
        {
            int isFirstAward = battleRecords->inline_ov008_02185a70(0x8000);
            Struct_ov008_02185a70* accoladeDisplay = battleRecords->pAccoladeDisplay_b08_;
            if (isFirstAward)
                accoladeDisplay->flags_438_ |= 0x400;
            else
                accoladeDisplay->flags_438_ &= ~0x400;
        }
        {
            int isClearAccolade = battleRecords->inline_ov008_02185a70(2);
            Struct_ov008_02185a70* clearAccoladeDisplay = battleRecords->pAccoladeDisplay_b08_;
            if (isClearAccolade)
                clearAccoladeDisplay->flags_438_ |= 0x800;
            else
                clearAccoladeDisplay->flags_438_ &= ~0x800;
        }
        battleRecords->step_b11_++;
    }
    if (step == 3 && (battleRecords->pAccoladeDisplay_b08_->flags_438_ & 4))
        battleRecords->step_b11_++;
    if (step == 4)
    {
        DestroyAccoladeDisplay_ov023_021eb26c(battleRecords->pAccoladeDisplay_b08_);
        battleRecords->workAllocator_78_.Reset();
        battleRecords->pAccoladeDisplay_b08_ = NULL;
        battleRecords->pDisplayEntry_b0c_ = NULL;
        battleRecords->flags_b18_ &= ~0x200000;
        func_ov008_02186964(battleRecords);
        int flags = battleRecords->flags_b18_;
        if ((flags & 0x8000) || (flags & 2))
            battleRecords->flags_b18_ &= ~0x200;
        battleRecords->flags_b18_ &= ~0x8000;
        battleRecords->step_b11_++;
    }
    if (step == 5)
    {
        CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)&battleRecords->unknown_130_, 1);
        ClearLoadedFontSets_02094b40(fontLoader);
        RequestFontLoad_02094b34(fontLoader, 0x6b, 0x1fc, 0, 0);
        battleRecords->step_b11_++;
    }
    if (step == 6)
    {
        if (!UpdateFontLoad_02094b4c(fontLoader))
            return;
        if (func_ov008_02188d74(battleRecords))
        {
            battleRecords->step_b11_++;
            step++;
        }
    }
    if (step == 7 && LoadBattleRecordsSubScreenBG_ov008_02188a54(battleRecords, 0))
    {
        SetMainBrightness(gameResources, 0, 0xf);
        func_ov008_0218712c(battleRecords, NULL);
        func_ov008_02187664((Struct_ov008_02184a4c_13*)battleRecords, 0);
        func_ov008_02187a70(battleRecords, NULL);
        OpenListCompletionWindows_ov008_02187f6c(battleRecords, NULL);
        for (int i = 0; i < 6; i++)
        {
            Struct_ov006_02158478* textWindow = FindTextWindow_0205d81c((TextWindowManager_0205d81c*)&battleRecords->unknown_130_, (unsigned char)i);
            if (textWindow != NULL)
                textWindow->palette_c2_ = 0;
        }
        battleRecords->step_b11_++;
    }
    if (step == 8 && !IsBrightnessTransitionActive(gameResources))
    {
        battleRecords->flags_b18_ |= 0x2000;
        BuildBattleRecordsMenuEntries_ov008_02186cec(battleRecords);
        battleRecords->state_b10_ = 3;
        battleRecords->step_b11_ = 0;
        battleRecords->flags_b18_ |= 0x20000;
        if (battleRecords->flags_b18_ & 2)
            battleRecords->listId_b28_ = 7;
        func_ov008_02186964(battleRecords);
        battleRecords->step_b11_ = 1;
    }
}

#include <globaldefs.h>
#if defined(jpn)
#define REGION_LAYOUT(j,u) j
#define REGION_FLAG(obj,flag) ((obj)->flags_b18_ & (flag))
#define data_ov008_0218b400 data_ov008_0218c080
#define func_ov008_0218712c func_ov008_02188008
#else
#define REGION_LAYOUT(j,u) u
#define REGION_FLAG(obj,flag) ((obj)->inline_ov008_02185a70(flag))
#endif
#include <Memory/SafeAllocator.h>
#include <GameState/GameState.h>
#include <Filesystem/BackgroundLoader.h>
#include <Resource/MessageSystem.h>
#include "Input/Input.h"
#include "Filesystem/FileIO.h"
#include "Resource/StringList.h"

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
    unsigned int unknown_14_;
};

struct Struct_ov008_021843f8_3 {
    Struct_01ff8b48_26 unknown_0_;
    Struct_01ff8b48_26 unknown_4_;
    unsigned int unknown_8_;
    unsigned int unknown_c_;
    unsigned int accoladeCount_10_0_ : 9;
    unsigned int canvassedGuestCount_11_1_ : 14;
    unsigned int unknown_12_7_ : 9;
    char unknown_14_[0x90 - 0x14];
    Struct_ov008_021843f8_2 unknown_90_[1];
    unsigned int unknown_a8_;
    unsigned int unknown_ac_;
};

struct Struct_ov000_021735d0 {
    unsigned int unknown_0_[15];
};

struct Struct_ov008_021843f8 {
    Struct_ov000_021735d0 unknown_0_;
    Struct_ov008_021843f8_3 battleRecords_3c_;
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
    char unknown_0_[0xc2];
    unsigned short palette_c2_;
    char unknown_c4_[0xe0 - 0xc4];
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
    void* pRecordsSummary_b34_;
    void* unknown_b38_;
    void* pAccoladeNames_b3c_;
    Struct_01ff8b48_26 unknown_b40_[2];

    int inline_ov008_02185a70(int arg0)
    {
        return flags_b18_ & arg0 ? 1 : 0;
    }
};

struct Struct_ov000_02171ffc_2 {
    char unknown_0_[0x49c];
    unsigned char gender_49c_0_ : 1;
};

struct Struct_ov000_02179cdc_4 : GameObject {
    char unknown_13c_[REGION_LAYOUT(0x144, 0x150) - 0x13c];
    Struct_ov000_02171ffc_2* unknown_150_;
};

struct GameResources;
struct StringList_020727d8;
struct Struct_02013fb4;
struct Struct_0201099c_3;
struct TextWindowManager_0205d81c;
struct SoundEffectManager_02108760;

extern char data_ov008_0218b400[] __attribute__((aligned(4)));
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;

extern "C" GameResources* GetResources_0200fb8c(int* gameState);
extern "C" MessageWindow_02021b84* GetMessageWindow_020421a0();
void SetSubBrightness(GameResources* resources, int brightness, int frames);
int IsBrightnessTransitionActive(GameResources* resources);
void* LoadFileIntoMemory(const char* path, void* archive, unsigned int* size);
extern "C" void ResetStringList_020727d8(StringList_020727d8* stringList);
extern "C" void LoadStringById_02072928(void* stringList, Struct_02013fb4* scriptData, int scriptSize, int stringId, void* destination, unsigned char skippedStringCount);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void AppendText_02042058(char* buffer, const char* text);
extern "C" Struct_ov006_02158478* FindTextWindow_0205d81c(TextWindowManager_0205d81c* windowManager, int windowId);
struct Struct_ov008_02184a4c_13;
extern "C" void func_ov008_02187664(Struct_ov008_02184a4c_13*, int);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
#if defined(jpn)
extern "C" void LoadStringByIdFromFile_020727f8(void* stringList, const char* path, int stringId, void* destination, unsigned char skippedStringCount);
#endif

extern "C" {
void SetMenuCursorIndex_0205bb04(Struct_ov009_02186e00_2* cursor, int index);
int LoadBattleRecordsSubScreenBG_ov008_02188a54(Struct_ov008_021842a0_2* battleRecords, int isClearRecords);
void func_ov008_0218712c(Struct_ov008_021842a0_2* arg0, Struct_ov008_021843f8_2* arg1);
void func_ov008_02187a70(Struct_ov008_021842a0_2* arg0, Struct_ov008_021843f8_2* arg1);
void OpenListCompletionWindows_ov008_02187f6c(Struct_ov008_021842a0_2* battleRecords, Struct_ov008_021843f8_2* clearRecords);
void func_ov008_02186964(Struct_ov008_021842a0_2* arg0);
int func_ov008_02186b18(Struct_ov008_021842a0_2* arg0, int arg1, int arg2);
}

static inline Struct_ov008_021843f8* inline_ov008_021843f8(GameState* arg0)
{
    return (Struct_ov008_021843f8*)((char*)arg0 + REGION_LAYOUT(0x2c4, 0x104) + REGION_LAYOUT(0x7000, 0x7400));
}

static inline Struct_ov008_021843f8_2* inline_ov008_02186388(Struct_ov008_021843f8* arg0, int arg1)
{
    return &arg0->battleRecords_3c_.unknown_90_[arg1];
}

// USA: ShowClearRecords_ov008_02186388
extern "C" ARM void ShowClearRecords_ov008_02186388(Struct_ov008_021842a0_2* battleRecords)
{
#if defined(jpn)
    Struct_ov008_021843f8* recordsBase;
#endif
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetResources_0200fb8c((int*)gameState);
    BackgroundLoader::GetInstance();
    MessageWindow_02021b84* messageWindow = GetMessageWindow_020421a0();
#if defined(jpn)
    recordsBase = inline_ov008_021843f8(gameState);
#define CLEAR_RECORDS inline_ov008_02186388(recordsBase, 0)
#define CLEAR_TITLE recordsBase->battleRecords_3c_.unknown_90_[0].clearAccoladeId_12_7_
#else
    Struct_ov008_021843f8_2* clearRecords = inline_ov008_02186388(inline_ov008_021843f8(gameState), 0);
#define CLEAR_RECORDS clearRecords
#define CLEAR_TITLE clearRecords->clearAccoladeId_12_7_
#endif
    messageWindow->nextPageMarkerCounter_19ae_ = 0;
    unsigned char step = battleRecords->step_b11_;
    if (step == 0)
    {
        SetSubBrightness(gameResources, -16, 15);
        battleRecords->step_b11_++;
        step++;
    }
    if (step == 1 && LoadBattleRecordsSubScreenBG_ov008_02188a54(battleRecords, 1))
    {
        func_ov008_0218712c(battleRecords, CLEAR_RECORDS);
        func_ov008_02187664((Struct_ov008_02184a4c_13*)battleRecords, (int)CLEAR_RECORDS);
        func_ov008_02187a70(battleRecords, CLEAR_RECORDS);
        OpenListCompletionWindows_ov008_02187f6c(battleRecords, CLEAR_RECORDS);
        for (int i = 0; i < 5; i++)
        {
            Struct_ov006_02158478* textWindow = FindTextWindow_0205d81c((TextWindowManager_0205d81c*)&battleRecords->unknown_130_, (unsigned char)i);
            if (textWindow != NULL)
                textWindow->palette_c2_ = 0;
        }
        battleRecords->flags_b18_ |= 0x10000;
        battleRecords->step_b11_++;
    }
    if (step == 2)
    {
        SetSubBrightness(gameResources, 0, 15);
        battleRecords->step_b11_++;
    }
    if (step == 3)
    {
        if (IsBrightnessTransitionActive(gameResources))
            return;
        if (battleRecords->commentId_b14_ != CLEAR_TITLE)
        {
            memset(battleRecords->unknown_b8_, 0, REGION_LAYOUT(0x800, 0x960));
#if defined(jpn)
            char* commentFilePath = battleRecords->unknown_b8_;
            char* commentText = commentFilePath + 0x80;
            Struct_ov008_02185dc0 stringList;
            ResetStringList_020727d8((StringList_020727d8*)&stringList);
            LoadStringByIdFromFile_020727f8(&stringList, data_ov008_0218b400, 1001, commentFilePath, 0);
            Struct_ov000_02179cdc_4* protagonist = (Struct_ov000_02179cdc_4*)GetPartyMemberBaseByIndex_0200ff1c(gameState, GetProtagonistObjectIndex_020100a8(gameState));
            ResetStringList_020727d8((StringList_020727d8*)&stringList);
            unsigned char gender = protagonist->unknown_150_->gender_49c_0_;
            LoadStringByIdFromFile_020727f8(&stringList, commentFilePath, CLEAR_TITLE, commentText, gender);
#else
            char* gp2Path = battleRecords->unknown_b8_;
            char* innerFilePath = gp2Path + 0x80;
            char* commentText = gp2Path + 0x100;
            BackgroundLoader::AddLockGlobal();
            Struct_ov008_02185dc0 stringList;
            unsigned int scriptSize;
            void* scriptData = LoadFileIntoMemory(data_ov008_0218b400, g_fileScratchSpace, &scriptSize);
            if (scriptData != NULL)
            {
                ResetStringList_020727d8((StringList_020727d8*)&stringList);
                LoadStringById_02072928(&stringList, (Struct_02013fb4*)scriptData, scriptSize, 1001, gp2Path, 0);
                ResetStringList_020727d8((StringList_020727d8*)&stringList);
                LoadStringById_02072928(&stringList, (Struct_02013fb4*)scriptData, scriptSize, 1001, innerFilePath, 1);
            }
            scriptData = ExtractFileFromGP2((const char*)(gp2Path), (const char*)(innerFilePath), (unsigned int*)(&scriptSize));
            if (scriptData != NULL)
            {
                Struct_ov000_02179cdc_4* protagonist = (Struct_ov000_02179cdc_4*)GetPartyMemberBaseByIndex_0200ff1c(gameState, GetProtagonistObjectIndex_020100a8(gameState));
                ResetStringList_020727d8((StringList_020727d8*)&stringList);
                unsigned char gender = protagonist->unknown_150_->gender_49c_0_;
                LoadStringById_02072928(&stringList, (Struct_02013fb4*)scriptData, scriptSize, CLEAR_TITLE, commentText, gender);
            }
            BackgroundLoader::RemoveLockGlobal();
#endif
            AppendText_02042058(commentText, ((StringList*)((Struct_0201099c_3*)&battleRecords->unknown_a0_))->GetString(1000));
#if defined(jpn)
            StartMessage_0204500c(messageWindow, commentText, 0);
#else
            StartMessage_0204500c(messageWindow, commentText, 0, 0xe3);
#endif
            messageWindow->hasTextSound_19b2_ = 1;
            messageWindow->hasSpeakerlessTextSound_19c8_ = 1;
            messageWindow->textSoundType_99c_ = 2;
            if (REGION_FLAG(battleRecords, 0x40000))
            {
                messageWindow->isFastText_19c5_ = 1;
                messageWindow->hasTextSound_19b2_ = 0;
            }
            else
            {
                messageWindow->isFastText_19c5_ = 0;
            }
            battleRecords->flags_b18_ |= 0x40000;
        }
        battleRecords->step_b11_++;
        step++;
    }
    if (step == 4)
    {
        if (messageWindow->messageState_9a0_ != 3)
            return;
        int touchX;
        int touchY;
        int isDismissed = 0;
        if (g_keyManager.TestKeysPressed(0x403))
            isDismissed = 1;
        g_touchInput.GetTouchPoint(&touchX, &touchY);
        if (g_touchInput.pressed_)
        {
            int entryIndex = func_ov008_02186b18(battleRecords, touchX, touchY);
            if (entryIndex == -2)
                isDismissed = 1;
            if (battleRecords->unknown_744_[entryIndex] == 7)
                isDismissed = 1;
        }
        if (isDismissed)
        {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            battleRecords->step_b11_++;
        }
    }
    if (step == 5)
    {
        SetSubBrightness(gameResources, -16, 15);
        battleRecords->step_b11_++;
    }
    if (step == 6 && LoadBattleRecordsSubScreenBG_ov008_02188a54(battleRecords, 0))
    {
        func_ov008_0218712c(battleRecords, NULL);
        func_ov008_02187664((Struct_ov008_02184a4c_13*)battleRecords, (int)NULL);
        func_ov008_02187a70(battleRecords, NULL);
        OpenListCompletionWindows_ov008_02187f6c(battleRecords, NULL);
        for (int i = 0; i < 6; i++)
        {
            Struct_ov006_02158478* restoredTextWindow = FindTextWindow_0205d81c((TextWindowManager_0205d81c*)&battleRecords->unknown_130_, (unsigned char)i);
            if (restoredTextWindow != NULL)
                restoredTextWindow->palette_c2_ = 0;
        }
        battleRecords->flags_b18_ &= ~0x10000;
        battleRecords->step_b11_++;
    }
    if (step == 7)
    {
        SetSubBrightness(gameResources, 0, 15);
        battleRecords->step_b11_++;
    }
    if (step == 8 && !IsBrightnessTransitionActive(gameResources))
    {
        if (battleRecords->commentId_b14_ == CLEAR_TITLE)
        {
            battleRecords->flags_b18_ |= 0x200;
        }
        else
        {
            battleRecords->flags_b18_ |= 0x20000;
            battleRecords->flags_b18_ &= ~0x200;
        }
        battleRecords->state_b10_ = 3;
        battleRecords->step_b11_ = 2;
        func_ov008_02186964(battleRecords);
        for (int i = 0; i < battleRecords->entryCount_74c_; i++)
        {
            if (battleRecords->unknown_744_[i] == 7)
            {
                SetMenuCursorIndex_0205bb04(&battleRecords->unknown_750_, i);
#if defined(jpn)
                int lastVisibleIndex = 5;
                int firstVisibleIndex = battleRecords->firstVisibleIndex_b29_;
                lastVisibleIndex += firstVisibleIndex;
                if (i > lastVisibleIndex)
                    battleRecords->firstVisibleIndex_b29_ = i - 5;
                else if (i < firstVisibleIndex)
                    battleRecords->firstVisibleIndex_b29_ = i;
#else
                if (i > battleRecords->firstVisibleIndex_b29_ + 5)
                    battleRecords->firstVisibleIndex_b29_ = i - 5;
                else if (i < battleRecords->firstVisibleIndex_b29_)
                    battleRecords->firstVisibleIndex_b29_ = i;
#endif
                return;
            }
        }
    }
}

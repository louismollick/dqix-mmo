#include <globaldefs.h>
#if defined(jpn)
#define REGION_LAYOUT(j,u) j
#define REGION_FLAG(obj,flag) ((obj)->flags_b18_ & (flag))
#define REGION_MESSAGE(obj,shown) (!((obj)->flags_b18_ & 0x200))
#define data_ov008_0218b400 data_ov008_0218c080
#else
#define REGION_LAYOUT(j,u) u
#define REGION_FLAG(obj,flag) ((obj)->inline_ov008_02185a70(flag))
#define REGION_MESSAGE(obj,shown) (!(shown))
#endif

#include <Memory/SafeAllocator.h>
#include "World/Object3D.h"
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Resource/MessageSystem.h"
#include "Input/Input.h"
#include "Filesystem/FileIO.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_01ff8b48_26 {
    unsigned short unknown_0_;
    unsigned char unknown_2_;
    unsigned char unknown_3_;
};

struct Struct_ov008_021843f8_3 {
    int unknown_0_[0xb0 / 4];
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
    void* pRecordsSummary_b34_;
    void* unknown_b38_;
    void* pAccoladeNames_b3c_;
    Struct_01ff8b48_26 unknown_b40_[2];

    int inline_ov008_02185a70(int arg0)
    {
#if defined(jpn)
        return flags_b18_ & arg0 ? 1 : 0;
#else
        return *(int*)&flags_b18_ & arg0 ? 1 : 0;
#endif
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

struct Struct_020a05d8;
struct StringList_020727d8;
struct Struct_02013fb4;
struct Struct_0201099c_3;
struct MenuCursor_0205bb84;
struct SoundEffectManager_02108760;

extern char data_ov008_0218b400[] __attribute__((aligned(4)));
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;

extern "C" GameResources* GetResources_0200fb8c(int* gameState);
extern "C" MessageWindow_02021b84* GetMessageWindow_020421a0();
void SetBrightness(GameResources* resources, int screen, int brightness);
int IsBrightnessTransitionActive(GameResources* resources);
extern "C" void GetBattleRecords_020ac4c0(void* records);
extern "C" void func_020a05d8(Struct_020a05d8* arg0, unsigned int arg1);
extern "C" void SetBattleRecords_020ac494(void* records);
void* LoadFileIntoMemory(const char* path, void* archive, unsigned int* size);
extern "C" void ResetStringList_020727d8(StringList_020727d8* stringList);
extern "C" void LoadStringById_02072928(void* stringList, Struct_02013fb4* scriptData, int scriptSize, int stringId, void* destination, int skippedStringCount);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void AppendText_02042058(char* buffer, const char* text);
extern "C" int GetMenuCursorIndex_0205bb84(MenuCursor_0205bb84* cursor);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);

extern "C" {
void func_ov008_02186964(Struct_ov008_021842a0_2* arg0);
int UpdateBattleRecordsMenuInput_ov008_02186a30(Struct_ov008_021842a0_2* battleRecords, int ticks);
void* func_0202ae18();
int IsLocalWirelessGuest_0202c540(void* wireless);
}

#if defined(jpn)
extern "C" void LoadStringByIdFromFile_020727f8(void*, const char*, int, void*, int);
#endif

// USA: UpdateBattleRecordsMenu_ov008_02185dc0
extern "C" ARM void UpdateBattleRecordsMenu_ov008_02185dc0(Struct_ov008_021842a0_2* battleRecords, unsigned int ticks)
{
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetResources_0200fb8c((int*)gameState);
    MessageWindow_02021b84* messageWindow = GetMessageWindow_020421a0();
    if (messageWindow->isOpen_998_ != NULL)
        messageWindow->nextPageMarkerCounter_19ae_ = 0;
    signed char step = battleRecords->step_b11_;
    if (step == 0)
    {
        func_ov008_02186964(battleRecords);
        battleRecords->step_b11_++;
    }
    if (step == 1)
    {
        if (REGION_FLAG(battleRecords, 0x20000) && REGION_FLAG(battleRecords, 0x200))
        {
            if (messageWindow->messageState_9a0_ != 3)
                return;
            battleRecords->flags_b18_ &= ~0x20000;
        }
        if (REGION_FLAG(battleRecords, 0x20000))
            step++;
        else
            SetBrightness(gameResources, 0, 0xf);
        battleRecords->step_b11_++;
    }
    if (step == 2)
    {
        if (IsBrightnessTransitionActive(gameResources))
            return;
        if (!REGION_FLAG(battleRecords, 0x80))
        {
#if !defined(jpn)
            int isMessageShown = 1;
#endif
            messageWindow->isOpen_998_ = 1;
            if (battleRecords->commentId_b14_ > 0)
            {
#if !defined(jpn)
                if (!(battleRecords->flags_b18_ & 0x200))
                    isMessageShown = 0;
#endif
                if (REGION_MESSAGE(battleRecords, isMessageShown))
                {
                    if (REGION_FLAG(battleRecords, 1) && !REGION_FLAG(battleRecords, 0x8000))
                    {
                        Struct_ov008_021843f8_3 records;
                        GetBattleRecords_020ac4c0(&records);
                        func_020a05d8((Struct_020a05d8*)&records, 1);
                        SetBattleRecords_020ac494(&records);
                    }
                    memset(battleRecords->unknown_b8_, 0, REGION_LAYOUT(0x800, 0x960));
#if defined(jpn)
                    char* commentFilePath = battleRecords->unknown_b8_;
                    char* commentText = commentFilePath + 0x80;
                    Struct_ov008_02185dc0 stringList;
                    ResetStringList_020727d8((StringList_020727d8*)&stringList);
                    LoadStringByIdFromFile_020727f8(&stringList, data_ov008_0218b400, battleRecords->commentFileId_b16_, commentFilePath, 0);
                    Struct_ov000_02179cdc_4* protagonist = (Struct_ov000_02179cdc_4*)GetPartyMemberBaseByIndex_0200ff1c(gameState, GetProtagonistObjectIndex_020100a8(gameState));
                    ResetStringList_020727d8((StringList_020727d8*)&stringList);
                    int gender = protagonist->unknown_150_->gender_49c_0_;
                    LoadStringByIdFromFile_020727f8(&stringList, commentFilePath, battleRecords->commentId_b14_, commentText, gender);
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
                        LoadStringById_02072928(&stringList, (Struct_02013fb4*)scriptData, scriptSize, battleRecords->commentFileId_b16_, gp2Path, 0);
                        ResetStringList_020727d8((StringList_020727d8*)&stringList);
                        LoadStringById_02072928(&stringList, (Struct_02013fb4*)scriptData, scriptSize, battleRecords->commentFileId_b16_, innerFilePath, 1);
                    }
                    scriptData = ExtractFileFromGP2((const char*)(gp2Path), (const char*)(innerFilePath), (unsigned int*)(&scriptSize));
                    if (scriptData != NULL)
                    {
                        Struct_ov000_02179cdc_4* protagonist = (Struct_ov000_02179cdc_4*)GetPartyMemberBaseByIndex_0200ff1c(gameState, GetProtagonistObjectIndex_020100a8(gameState));
                        ResetStringList_020727d8((StringList_020727d8*)&stringList);
                        int gender = protagonist->unknown_150_->gender_49c_0_;
                        LoadStringById_02072928(&stringList, (Struct_02013fb4*)scriptData, scriptSize, battleRecords->commentId_b14_, commentText, gender);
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
                    if (battleRecords->pDisplayEntry_b0c_ != NULL)
                    {
                        battleRecords->flags_b18_ |= 0x200;
                        battleRecords->state_b10_ = 2;
                        battleRecords->step_b11_ = 0;
                        return;
                    }
                }
            }
            else
            {
#if !defined(jpn)
                if (!(battleRecords->flags_b18_ & 0x200))
                    isMessageShown = 0;
#endif
                if (REGION_MESSAGE(battleRecords, isMessageShown))
                {
#if defined(jpn)
                    StartMessage_0204500c(messageWindow, ((StringList*)((Struct_0201099c_3*)&battleRecords->unknown_a0_))->GetString(10000), 0);
#else
                    StartMessage_0204500c(messageWindow, ((StringList*)((Struct_0201099c_3*)&battleRecords->unknown_a0_))->GetString(10000), 0, 0xe3);
#endif
                    messageWindow->hasTextSound_19b2_ = 1;
                    messageWindow->hasSpeakerlessTextSound_19c8_ = 1;
                    messageWindow->textSoundType_99c_ = 2;
                }
            }
            if (REGION_FLAG(battleRecords, 0x20000))
            {
                messageWindow->isFastText_19c5_ = 1;
                messageWindow->hasTextSound_19b2_ = 0;
                battleRecords->flags_b18_ |= 0x200;
                battleRecords->step_b11_ = 1;
                return;
            }
            battleRecords->flags_b18_ |= 0x20;
        }
        battleRecords->flags_b18_ |= 8;
        battleRecords->step_b11_++;
    }
    if (step == 3)
    {
        int inputResult = UpdateBattleRecordsMenuInput_ov008_02186a30(battleRecords, ticks);
        int cursorIndex = GetMenuCursorIndex_0205bb84((MenuCursor_0205bb84*)&battleRecords->unknown_750_);
#if defined(jpn)
        int lastVisibleIndex = 5;
        int firstVisibleIndex = battleRecords->firstVisibleIndex_b29_;
        lastVisibleIndex += firstVisibleIndex;
        if (cursorIndex > lastVisibleIndex)
            battleRecords->firstVisibleIndex_b29_ = cursorIndex - 5;
        else if (cursorIndex < firstVisibleIndex)
            battleRecords->firstVisibleIndex_b29_ = cursorIndex;
#else
        if (cursorIndex > battleRecords->firstVisibleIndex_b29_ + 5)
            battleRecords->firstVisibleIndex_b29_ = cursorIndex - 5;
        else if (cursorIndex < battleRecords->firstVisibleIndex_b29_)
            battleRecords->firstVisibleIndex_b29_ = cursorIndex;
#endif
        unsigned char entryId = battleRecords->unknown_744_[cursorIndex];
        if (g_keyManager.TestKeysPressed(0x401) || inputResult == 1)
        {
            if (!IsLocalWirelessGuest_0202c540(func_0202ae18()) || entryId != 5)
            {
                PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
                battleRecords->state_b10_ = entryId + 5;
                battleRecords->step_b11_ = 0;
                battleRecords->flags_b18_ &= ~8;
                battleRecords->flags_b18_ &= ~0x20;
                return;
            }
        }
        else if (g_keyManager.TestKeysPressed(0x806) || inputResult == -2)
        {
            battleRecords->state_b10_ = 13;
            battleRecords->step_b11_ = 0;
            battleRecords->flags_b18_ &= ~8;
            battleRecords->flags_b18_ &= ~0x20;
        }
    }
}

#include <globaldefs.h>
#include <std_library_functions.h>
#include <Filesystem/BackgroundLoader.h>
#include <Memory/SafeAllocator.h>
#include "Filesystem/FileIO.h"
#include "Resource/StringList.h"

#define GUIDE_WINDOW_MESSAGE_WINDOW 4

struct SelectionScript_0209fee4;
struct SelectionScript_0209ff64;
struct SelectionScript_0209ff6c;
struct Struct_ov023_021f1868_10;
struct Struct_020a13c4;
struct AccoladeTable_020a15bc;
struct Struct_ov023_021f1868_11;

struct Struct_ov023_021f3aac_5 {
    unsigned char gender_0_0_ : 1;
};

struct Struct_ov023_021f3aac_6 {
    char unknown_0_[0x49c];
    Struct_ov023_021f3aac_5 unknown_49c_;
};

struct Struct_ov023_021f3aac_7 {
#if defined(jpn)
    char unknown_0_[0x144];
#else
    char unknown1_0_[0x150];
#endif

    Struct_ov023_021f3aac_6* pPartyMemberData_150_;
};

struct GameState {
    static GameState* GetInstance();
    Struct_ov023_021f3aac_7* GetProtagonist();
};

struct Struct_ov023_021f3aac_8 {
    char unknown_0_[0x68];
    short idCount_68_;
    short ids_6a_[1];
};

struct Struct_ov023_021f3aac_9 {
#if defined(jpn)
    char unknown1_0_[0x15c];
#else
    char unknown_0_[0x244];
#endif

};

struct Struct_ov023_021f3aac {
    char unknown_0_[0x438];
    unsigned short flags_438_;
};

struct Struct_ov023_021f3aac_3 {
    int state_0_;
    int loadTaskId_4_;
};

struct Struct_ov023_021f3aac_4 {
    char unknown_0_[0x30];
    SafeAllocator workAllocator_30_;
#if defined(jpn)
    char unknown_44_[0xe28 - 0x44];
#else
    char unknown1_44_[0xeac - 0x44];
#endif

    int step_eac_;
#if defined(jpn)
    char unknown_e2c_[0x371c - 0xe2c];
#else
    char unknown_eb0_[0x3760 - 0xeb0];
#endif

#if defined(jpn)
    char battleUI_3760_[0x1bf8];
#else
    char battleUI_3760_[0x1af8];
#endif

    SafeAllocator allocator_5258_;
#if defined(jpn)
    char unknown_5328_[0x5778 - 0x5328];
#else
    char unknown_526c_[0x5588 - 0x526c];
#endif

    void* pResultPanel_5588_;
    char unknown_558c_[0x55c4 - 0x558c];
    Struct_ov023_021f3aac_8* pSelectionScript_55c4_;
    void* pAccoladeTable_55c8_;
    Struct_ov023_021f3aac* pAccoladeDisplay_55cc_;
    Struct_ov023_021f3aac_9* pAccoladeEntries_55d0_;
    unsigned char accoladeEntryCount_55d4_;
    unsigned char isFirstAward_55d5_;
    char unknown_55d6_[0x77d1 - 0x55d6];
    unsigned char isDisconnectHeld_77d1_;
};

extern "C" Struct_ov023_021f3aac_3* _ZZ21inline_ov023_021f4c04vE1s;
#if defined(jpn)
extern const char data_ov023_021fd533[];
#endif
extern const char data_ov023_021fe316[];
extern const char data_ov023_021fe2a0[];
extern const char data_ov023_021fe2b7[];

extern "C" char* GetMessageWindow_020421a0();
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void CloseAndRedrawTextWindows_ov023_021d8b6c(void* panel);
extern "C" void ResetSelectionScript_0209fe9c(char* script);
extern "C" void LoadSelectionScript_0209fee4(SelectionScript_0209fee4* script, SafeAllocator* allocator, int scriptData, int scriptSize);
extern "C" void QueueSelectionScriptEntry_0209ff64(SelectionScript_0209ff64* script, int entryId);
extern "C" void UpdateSelectionScript_0209ff6c(SelectionScript_0209ff6c* script);
extern "C" int IsSelectionScriptIdle_ov023_021f21f4(Struct_ov023_021f1868_10* script);
extern "C" void ClearAccoladeTable_020a13c4(Struct_020a13c4* table);
extern "C" void LoadAccoladeTable_020a13e4(void* table, void* allocator, int idFilter, unsigned short idFilterCount, unsigned char categoryMask);
extern "C" void* FindAccolade_020a15bc(AccoladeTable_020a15bc* table, int accoladeId);
extern "C" void InitAccoladeEntry_ov023_021f222c(Struct_ov023_021f1868_11* entry);
extern "C" void SetAccoladeEntryName_ov023_021f2304(void* entry, char* name);
extern "C" void SetAccoladeDisplayFirstAwardFlag_ov023_021f2348(void* display, int isFirstAward);

extern "C" {
void __clear(void* arg0, unsigned long arg1);
void func_ov023_021f1818(void* arg0, int arg1);
void CloseResultPanel_ov023_021d8af8(void* resultPanel);
int AwardAccolades_ov023_021ed724(void* table, short* accoladeIds, int idCount);
void CopyAccoladeEntry_ov023_021f229c(Struct_ov023_021f3aac_9* entry, void* source);
void InitAccoladeDisplay_ov023_021eb138(Struct_ov023_021f3aac* display, int kind);
void AllocateAccoladeDisplayBuffers_ov023_021eb080(Struct_ov023_021f3aac* display, SafeAllocator* allocator);
void SetAccoladeDisplayEntries_ov023_021eb564(Struct_ov023_021f3aac* display, Struct_ov023_021f3aac_9* entries, int entryCount);
void DestroyAccoladeDisplay_ov023_021eb26c(Struct_ov023_021f3aac* display);
}

// USA: UpdateBattleEndAccoladePhase_ov023_021f3aac
extern "C" ARM int UpdateBattleEndAccoladePhase_ov023_021f3aac(Struct_ov023_021f3aac_4* battleScene)
{
    Struct_ov023_021f3aac_3* phaseState = _ZZ21inline_ov023_021f4c04vE1s;
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    int state = phaseState->state_0_;
    if (state == 0)
    {
        ResetMessageWindow_02043204(GetMessageWindow_020421a0());
        if (battleScene->pResultPanel_5588_ != NULL)
        {
            func_ov023_021f1818(battleScene->battleUI_3760_, 1);
            CloseAndRedrawTextWindows_ov023_021d8b6c(battleScene->pResultPanel_5588_);
            CloseResultPanel_ov023_021d8af8(battleScene->pResultPanel_5588_);
            battleScene->pResultPanel_5588_ = NULL;
        }
        battleScene->isDisconnectHeld_77d1_ = 1;
        battleScene->pSelectionScript_55c4_ = NULL;
        phaseState->loadTaskId_4_ = backgroundLoader->QueueLoadFile(data_ov023_021fe316, NULL);
        phaseState->state_0_++;
    }
    else if (state == 1)
    {
        BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
        if (backgroundLoader->GetTaskStatus(phaseState->loadTaskId_4_))
        {
            unsigned int scriptSize;
            void* fileData;
            backgroundLoader->GetLoadedFileByID(phaseState->loadTaskId_4_, &fileData, &scriptSize);
            battleScene->workAllocator_30_.Reset();
            void* scriptData = battleScene->workAllocator_30_.Allocate(scriptSize);
            memcpy(scriptData, fileData, scriptSize);
            battleScene->pSelectionScript_55c4_ = (Struct_ov023_021f3aac_8*)battleScene->workAllocator_30_.Allocate(0xd0);
            ResetSelectionScript_0209fe9c((char*)battleScene->pSelectionScript_55c4_);
            LoadSelectionScript_0209fee4((SelectionScript_0209fee4*)battleScene->pSelectionScript_55c4_, &battleScene->workAllocator_30_, (int)scriptData, scriptSize);
            backgroundLoader->RemoveTask(phaseState->loadTaskId_4_);
            phaseState->loadTaskId_4_ = -1;
            QueueSelectionScriptEntry_0209ff64((SelectionScript_0209ff64*)battleScene->pSelectionScript_55c4_, 100);
            phaseState->state_0_++;
        }
    }
    else if (state == 2)
    {
        UpdateSelectionScript_0209ff6c((SelectionScript_0209ff6c*)battleScene->pSelectionScript_55c4_);
        if (IsSelectionScriptIdle_ov023_021f21f4((Struct_ov023_021f1868_10*)battleScene->pSelectionScript_55c4_))
            phaseState->state_0_++;
    }
    else if (state == 3)
    {
        short* accoladeIds;
#if defined(jpn)
        Struct_ov023_021f3aac_9* entries;
#endif
        int i;
        int idCount = battleScene->pSelectionScript_55c4_->idCount_68_;
        if (idCount > 0)
        {
            SafeAllocator* allocator = &battleScene->allocator_5258_;
            allocator->Reset();
            idCount = battleScene->pSelectionScript_55c4_->idCount_68_;
            accoladeIds = (short*)allocator->Allocate(idCount * 2);
            for (int i = 0; i < idCount; i++)
                accoladeIds[i] = battleScene->pSelectionScript_55c4_->ids_6a_[i];
            battleScene->workAllocator_30_.Reset();
            battleScene->pSelectionScript_55c4_ = NULL;
            battleScene->pAccoladeTable_55c8_ = battleScene->workAllocator_30_.Allocate(0x14);
            ClearAccoladeTable_020a13c4((Struct_020a13c4*)battleScene->pAccoladeTable_55c8_);
            LoadAccoladeTable_020a13e4(battleScene->pAccoladeTable_55c8_, &battleScene->workAllocator_30_, 0, 0, 2);
            battleScene->isFirstAward_55d5_ = AwardAccolades_ov023_021ed724(battleScene->pAccoladeTable_55c8_, accoladeIds, idCount) & 1 ? 1 : 0;
            Struct_ov023_021f3aac_7* protagonist = GameState::GetInstance()->GetProtagonist();
            StringList stringList;
            stringList.Reset();
#if defined(jpn)
            stringList.LoadSubsetFromFile(&battleScene->workAllocator_30_, data_ov023_021fd533, accoladeIds, (unsigned short)idCount, protagonist->pPartyMemberData_150_->unknown_49c_.gender_0_0_, 1);
            entries = (Struct_ov023_021f3aac_9*)allocator->Allocate(idCount * sizeof(void*));
            for (i = 0; i < idCount; i++)
            {
                void* accolade = FindAccolade_020a15bc((AccoladeTable_020a15bc*)battleScene->pAccoladeTable_55c8_, accoladeIds[i]);
                if (accolade == NULL)
                    continue;
                const char* name = stringList.GetString(accoladeIds[i]);
                if (name == NULL)
                    continue;
                InitAccoladeEntry_ov023_021f222c((Struct_ov023_021f1868_11*)&entries[i]);
                CopyAccoladeEntry_ov023_021f229c(&entries[i], accolade);
                SetAccoladeEntryName_ov023_021f2304(&entries[i], (char*)name);
            }
            battleScene->workAllocator_30_.Reset();
            battleScene->pAccoladeTable_55c8_ = NULL;
            battleScene->pAccoladeEntries_55d0_ = (Struct_ov023_021f3aac_9*)battleScene->workAllocator_30_.Allocate(idCount * sizeof(Struct_ov023_021f3aac_9));
            for (i = 0; i < idCount; i++)
            {
                InitAccoladeEntry_ov023_021f222c((Struct_ov023_021f1868_11*)&battleScene->pAccoladeEntries_55d0_[i]);
                CopyAccoladeEntry_ov023_021f229c(&battleScene->pAccoladeEntries_55d0_[i], &entries[i]);
                SetAccoladeEntryName_ov023_021f2304(&battleScene->pAccoladeEntries_55d0_[i], (char*)&entries[i] + 0xc);
            }

#else
            BackgroundLoader::AddLockGlobal();
            unsigned int length = 0;
            char gp2Path[0x40];
            __clear(gp2Path, sizeof(gp2Path));
            char innerFilePath[0x20];
            __clear(innerFilePath, sizeof(innerFilePath));
            sprintf(gp2Path, data_ov023_021fe2a0, protagonist->pPartyMemberData_150_->unknown_49c_.gender_0_0_);
            sprintf(innerFilePath, data_ov023_021fe2b7, protagonist->pPartyMemberData_150_->unknown_49c_.gender_0_0_);
            void* natData = ExtractFileFromGP2((const char*)(gp2Path), (const char*)(innerFilePath), (unsigned int*)(&length));
            if (natData != NULL)
                stringList.LoadSubsetFromMemory((SafeAllocator*)(&battleScene->workAllocator_30_), (void*)(natData), length, (const short*)(accoladeIds), (unsigned short)idCount);
            BackgroundLoader::RemoveLockGlobal();
            battleScene->pAccoladeEntries_55d0_ = (Struct_ov023_021f3aac_9*)battleScene->workAllocator_30_.Allocate(idCount * sizeof(Struct_ov023_021f3aac_9));
            for (i = 0; i < idCount; i++)
            {
                void* accolade = FindAccolade_020a15bc((AccoladeTable_020a15bc*)battleScene->pAccoladeTable_55c8_, accoladeIds[i]);
                if (accolade == NULL)
                    continue;
                const char* name = stringList.GetString(accoladeIds[i]);
                if (name == NULL)
                    continue;
                InitAccoladeEntry_ov023_021f222c((Struct_ov023_021f1868_11*)&battleScene->pAccoladeEntries_55d0_[i]);
                CopyAccoladeEntry_ov023_021f229c(&battleScene->pAccoladeEntries_55d0_[i], accolade);
                SetAccoladeEntryName_ov023_021f2304(&battleScene->pAccoladeEntries_55d0_[i], (char*)name);
            }
            battleScene->pAccoladeTable_55c8_ = NULL;

#endif
            battleScene->accoladeEntryCount_55d4_ = idCount;
            allocator->Reset();
            phaseState->state_0_++;
        }
        else if (idCount == 0)
        {
            battleScene->workAllocator_30_.Reset();
            battleScene->pSelectionScript_55c4_ = NULL;
            battleScene->isDisconnectHeld_77d1_ = 0;
            return 0x10;
        }
    }
    else if (state == 4)
    {
        battleScene->pAccoladeDisplay_55cc_ = (Struct_ov023_021f3aac*)battleScene->workAllocator_30_.Allocate(0x44c);
        InitAccoladeDisplay_ov023_021eb138(battleScene->pAccoladeDisplay_55cc_, 2);
        AllocateAccoladeDisplayBuffers_ov023_021eb080(battleScene->pAccoladeDisplay_55cc_, &battleScene->workAllocator_30_);
        SetAccoladeDisplayEntries_ov023_021eb564(battleScene->pAccoladeDisplay_55cc_, battleScene->pAccoladeEntries_55d0_, battleScene->accoladeEntryCount_55d4_);
        SetAccoladeDisplayFirstAwardFlag_ov023_021f2348(battleScene->pAccoladeDisplay_55cc_, battleScene->isFirstAward_55d5_);
        phaseState->state_0_++;
    }
    else if (state == 5)
    {
        if (battleScene->pAccoladeDisplay_55cc_->flags_438_ & GUIDE_WINDOW_MESSAGE_WINDOW)
            phaseState->state_0_ = state + 1;
    }
    else if (state == 6)
    {
        DestroyAccoladeDisplay_ov023_021eb26c(battleScene->pAccoladeDisplay_55cc_);
        battleScene->workAllocator_30_.Reset();
        battleScene->pAccoladeDisplay_55cc_ = NULL;
        battleScene->pAccoladeEntries_55d0_ = NULL;
        battleScene->accoladeEntryCount_55d4_ = 0;
        battleScene->isFirstAward_55d5_ = 0;
        battleScene->isDisconnectHeld_77d1_ = 0;
        return 0x10;
    }
    return battleScene->step_eac_;
}

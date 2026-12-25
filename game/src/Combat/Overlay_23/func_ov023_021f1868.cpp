#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include <std_library_functions.h>
#include <Filesystem/BackgroundLoader.h>
#include <Memory/SafeAllocator.h>
#include "Filesystem/FileIO.h"
#include "Resource/StringList.h"

struct GameResources;
struct Party_02048150;
struct StringList_02072a68_2 { char unknown_0_[4]; };
struct SkillTable_0200f3a4_8;
struct SkillTable_0209a470;
struct Struct_02013fb4;
struct StringList_020727d8;
struct Struct_02046574_2;
struct MessageWindow_020465c0;
struct SelectionScript_0209fee4;
struct SelectionScript_0209ff64;
struct SelectionScript_0209ff6c;
struct Struct_ov023_021f1868_10;
struct Struct_020a13c4;
struct AccoladeTable_020a15bc;
struct Struct_ov023_021f1868_11;
struct Struct_ov023_021eeaac_2;

struct Struct_ov023_021f1868_12 {
    unsigned char gender_0_0_ : 1;
};

struct Struct_ov023_021f1868_13 {
    char unknown_0_[0x49c];
    Struct_ov023_021f1868_12 unknown_49c_;
};

struct Struct_ov023_021f1868_14 {
#if defined(jpn)
    char unknown_0_[0x144];
#else
    char unknown1_0_[0x150];
#endif
    Struct_ov023_021f1868_13* pPartyMemberData_150_;
};

struct GameState {
    static GameState* GetInstance();
    Struct_ov023_021f1868_14* GetProtagonist();
};

struct Struct_ov023_021f1868 {
    char unknown_0_[0x134];
    char* pBaseStats_134_;
};

struct Struct_ov023_021f1868_2 {
    unsigned short unknown_0_0_ : 11;
    unsigned short effectType_1_3_ : 5;
    short actionId_2_;
    unsigned int skill_4_0_ : 5;
    unsigned int unknown_4_5_ : 7;
    unsigned int bonus_5_4_ : 8;
    unsigned int messageId_6_4_ : 5;
    unsigned int unknown_7_1_ : 7;
};

struct Struct_ov023_021f1868_3 {
#if defined(jpn)
    char unknown_0_[0x868];
    int unknown_868_;
    char unknown_86c_[0x17e2 - 0x86c];
    unsigned char unknown_17e2_;
    char unknown_17e3_[0x17fb - 0x17e3];
    unsigned char unknown_17fb_;
#else
    char* unknown1_0_;
    char unknown_4_[4];
    void* unknown_8_;
    char unknown_c_[0x998 - 0xc];
    int isOpen_998_;
    char unknown_99c_[0x19b2 - 0x99c];
    unsigned char hasTextSound_19b2_;
    char unknown_19b3_[0x19ca - 0x19b3];
    unsigned char hasNextPageMarker_19ca_;
#endif
};

struct Struct_ov023_021f1868_4 {
    char unknown_0_[0x68];
    short idCount_68_;
    short ids_6a_[1];
};

struct Struct_ov023_021f1868_5 {
#if defined(jpn)
    char unknown_0_[0x15c];
#else
    char unknown1_0_[0x244];
#endif
};

struct Struct_ov023_021f1868_6 {
    char unknown_0_[0x438];
    unsigned short flags_438_;
};

struct Struct_ov023_021f1868_8 {
    int state_0_;
    int loadTaskId_4_;
    char unknown_8_[0x18 - 0x8];
    int memberIndex_18_;
    char unknown_1c_[0x74 - 0x1c];
#if defined(jpn)
    short unknown_74_[55];
#else
    unsigned short learnedSkillEntryIds_74_[55];
#endif
    unsigned char learnedSkillEntryCount_e2_;
    unsigned char learnedSkillEntryIndex_e3_;
};

struct Struct_ov023_021f1868_9 {
    char unknown_0_[0x30];
    SafeAllocator workAllocator_30_;
#if defined(jpn)
    char unknown_44_[0xe28 - 0x44];
    int step_eac_;
    char unknown_e2c_[0x371c - 0xe2c];
    char unknown_371c_[0x1bf8];
    SafeAllocator unknown_5314_;
    char unknown_5328_[0x5770 - 0x5328];
    StringList_02072a68_2* unknown_5770_;
    char unknown_5774_[0x57b4 - 0x5774];
    Struct_ov023_021f1868_4* unknown_57b4_;
    void* unknown_57b8_;
    Struct_ov023_021f1868_6* pAccoladeDisplay_55cc_;
    Struct_ov023_021f1868_5* pAccoladeEntries_55d0_;
    unsigned char accoladeEntryCount_55d4_;
    unsigned char isFirstAward_55d5_;
    char unknown_57c6_[0x5af4 - 0x57c6];
    StringList_02072a68_2 unknown_5af4_;
    char unknown_5af8_[0x79c1 - 0x5af8];
    unsigned char isDisconnectHeld_77d1_;
#else
    char unknown1_44_[0xe98 - 0x44];
    char skillTable_e98_[0xeac - 0xe98];
    int step_eac_;
    char unknown_eb0_[0x3760 - 0xeb0];
    char battleUI_3760_[0x1af8];
    SafeAllocator unknown_5258_;
    char unknown_526c_[0x557c - 0x526c];
    StringList_02072a68_2* pSkillStringList_557c_;
    void* pAbilityNounTable_5580_;
    char unknown_5584_[0x55c4 - 0x5584];
    Struct_ov023_021f1868_4* pSelectionScript_55c4_;
    void* pAccoladeTable_55c8_;
    Struct_ov023_021f1868_6* pAccoladeDisplay_55cc_;
    Struct_ov023_021f1868_5* pAccoladeEntries_55d0_;
    unsigned char accoladeEntryCount_55d4_;
    unsigned char isFirstAward_55d5_;
    char unknown_55d6_[0x5904 - 0x55d6];
    StringList_02072a68_2 resultStringList_5904_;
    char unknown_5908_[0x77d1 - 0x5908];
    unsigned char isDisconnectHeld_77d1_;
#endif
};

extern "C" Struct_ov023_021f1868_8* _ZZ21inline_ov023_021f4c04vE1s;
extern const char data_ov023_021fe200[];
extern const char data_ov023_021fe25e[];
extern const char data_ov023_021fe273[];
extern const char data_ov023_021fe284[];
extern const char data_ov023_021fe2a0[];
extern const char data_ov023_021fe2b7[];
extern unsigned char g_fileScratchSpace[0x30000] __attribute__((aligned(4)));
#if defined(jpn)
extern const char data_ov023_021fd517[];
extern const char data_ov023_021fd533[];
extern "C" void func_02073864(StringList_02072a68_2* arg0, SafeAllocator* arg1, const char* arg2, int arg3, int arg4, int arg5);
#endif

extern "C" Struct_ov023_021f1868_3* GetMessageWindow_020421a0();
extern "C" Party_02048150* GetParty_02010828(GameState* gameState);
extern "C" int IsInParty_02086ef0(Party_02048150* party, int objectIndex);
void* LoadFileIntoMemory(const char* path, void* buffer, unsigned int* outLength);
extern "C" void ClearSkillTable_0209a338(SkillTable_0200f3a4_8* table);
extern "C" void BuildSkillTable_0209a470(SkillTable_0209a470* table, SafeAllocator* allocator, Struct_02013fb4* scriptData, int scriptSize);
extern "C" char* FindStringInList_02072a68(StringList_02072a68_2* stringList, int stringId);
extern "C" void ResetStringList_020727d8(StringList_020727d8* stringList);
extern "C" void InitNounTable_020e526c(void* nounTable);
extern "C" void ResetSelectionScript_0209fe9c(char* script);
extern "C" void LoadSelectionScript_0209fee4(SelectionScript_0209fee4* script, SafeAllocator* allocator, int scriptData, int scriptSize);
extern "C" void QueueSelectionScriptEntry_0209ff64(SelectionScript_0209ff64* script, int entryId);
extern "C" void UpdateSelectionScript_0209ff6c(SelectionScript_0209ff6c* script);
extern "C" int IsSelectionScriptIdle_ov023_021f21f4(Struct_ov023_021f1868_10* script);
extern "C" Struct_ov023_021f1868* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
extern "C" int AppendText_02042058(char* buffer, const char* text);
extern "C" void SetMessageString_02046574(Struct_02046574_2* window, int index, char* text);
extern "C" void InitPartyMemberNoun_020e4bf4(void* noun, int partyMemberIndex);
extern "C" void** FindNounInTable_020e5294(void* nounTable, int nounId);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0* window, int index, int number);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void ClearAccoladeTable_020a13c4(Struct_020a13c4* table);
extern "C" void LoadAccoladeTable_020a13e4(void* table, void* allocator, int idFilter, unsigned short idFilterCount, unsigned char categoryMask);
extern "C" void* FindAccolade_020a15bc(AccoladeTable_020a15bc* table, int accoladeId);
extern "C" void InitAccoladeEntry_ov023_021f222c(Struct_ov023_021f1868_11* entry);
extern "C" void SetAccoladeEntryName_ov023_021f2304(void* entry, char* name);
extern "C" void SetAccoladeDisplayFirstAwardFlag_ov023_021f2348(void* display, int isFirstAward);
extern "C" GameResources* GetResources_0200fb8c(int* gameState);
void SetMainBrightness(GameResources* resources, int brightness, int duration);
int IsBrightnessTransitionActive(GameResources* resources);
extern "C" void ResetBattleEndPhaseState_ov023_021eefac(Struct_ov023_021eeaac_2* phaseState);

extern "C" {
void __clear(void* arg0, unsigned long arg1);
void LoadStringList_020728ac(void* stringList, void* allocator, void* scriptData, int scriptSize, int idFilter, int idFilterCount, int skippedStringCount);
void LoadNounTable_020e5604(void* nounTable, SafeAllocator* allocator, void* fileData, int fileSize);
Struct_ov023_021f1868_2* FindSkillEntry_0209a594(void* table, int skillEntryId);
void ClearMessageParams_02046380(Struct_ov023_021f1868_3* window);
void ExpandInflectionTags_020e4864(void* text, char* buffer, int isIndefinite, int arg3, int arg4, int grammaticalCase);
#if defined(jpn)
void StartMessage_0204500c(Struct_ov023_021f1868_3* window, char* text, int arg2);
#else
void StartMessage_0204500c(Struct_ov023_021f1868_3* window, char* text, int arg2, int arg3);
#endif
int IsMessageDismissed_ov023_021f4fc8();
int AwardAccolades_ov023_021ed724(void* table, short* accoladeIds, int idCount);
void CopyAccoladeEntry_ov023_021f229c(Struct_ov023_021f1868_5* entry, void* source);
void InitAccoladeDisplay_ov023_021eb138(Struct_ov023_021f1868_6* display, int kind);
void AllocateAccoladeDisplayBuffers_ov023_021eb080(Struct_ov023_021f1868_6* display, SafeAllocator* allocator);
void SetAccoladeDisplayEntries_ov023_021eb564(Struct_ov023_021f1868_6* display, Struct_ov023_021f1868_5* entries, int entryCount);
void DestroyAccoladeDisplay_ov023_021eb26c(Struct_ov023_021f1868_6* display);
}

static inline int inline_ov023_021f1868(Struct_ov023_021f1868_6* arg0) { return (arg0->flags_438_ & 4) ? 1 : 0; }

// USA: UpdateBattleEndLearnedSkillPhase_ov023_021f1868
extern "C" ARM int UpdateBattleEndLearnedSkillPhase_ov023_021f1868(Struct_ov023_021f1868_9* battleScene)
{
#if defined(jpn)
    GameState* gameState = GameState::GetInstance();
    Struct_ov023_021f1868_8* phaseState = _ZZ21inline_ov023_021f4c04vE1s;
    Struct_ov023_021f1868_3* var0 = GetMessageWindow_020421a0();
    BackgroundLoader* var1 = BackgroundLoader::GetInstance();
    int var2 = phaseState->memberIndex_18_;
    int var3 = IsInParty_02086ef0(GetParty_02010828(gameState), var2);
    if (phaseState->state_0_ == 0)
    {
        battleScene->isDisconnectHeld_77d1_ = 1;
        battleScene->workAllocator_30_.Reset();
        battleScene->unknown_5770_ = (StringList_02072a68_2*)battleScene->workAllocator_30_.Allocate(8);
        ResetStringList_020727d8((StringList_020727d8*)battleScene->unknown_5770_);
        func_02073864(battleScene->unknown_5770_, &battleScene->workAllocator_30_, FindStringInList_02072a68(&battleScene->unknown_5af4_, 0x21), 0, 0, 0);
        battleScene->unknown_57b4_ = NULL;
        phaseState->loadTaskId_4_ = var1->QueueLoadFile(data_ov023_021fd517, NULL);
        phaseState->state_0_++;
    }
    if (phaseState->state_0_ == 1)
    {
        if (var1->GetTaskStatus(phaseState->loadTaskId_4_))
        {
            unsigned int var4;
            void* var5;
            var1->GetLoadedFileByID(phaseState->loadTaskId_4_, &var5, &var4);
            battleScene->unknown_57b4_ = (Struct_ov023_021f1868_4*)battleScene->workAllocator_30_.Allocate(0xd0);
            ResetSelectionScript_0209fe9c((char*)battleScene->unknown_57b4_);
            LoadSelectionScript_0209fee4((SelectionScript_0209fee4*)battleScene->unknown_57b4_, &battleScene->workAllocator_30_, (int)var5, var4);
            QueueSelectionScriptEntry_0209ff64((SelectionScript_0209ff64*)battleScene->unknown_57b4_, 100);
            do
            {
                UpdateSelectionScript_0209ff6c((SelectionScript_0209ff6c*)battleScene->unknown_57b4_);
            } while (!IsSelectionScriptIdle_ov023_021f21f4((Struct_ov023_021f1868_10*)battleScene->unknown_57b4_));
            var1->RemoveTask(phaseState->loadTaskId_4_);
            phaseState->loadTaskId_4_ = -1;
            phaseState->state_0_++;
        }
    }
    else if (phaseState->state_0_ == 2)
    {
        while (phaseState->learnedSkillEntryIndex_e3_ < phaseState->learnedSkillEntryCount_e2_)
        {
            char* var6 = FindStringInList_02072a68(battleScene->unknown_5770_, phaseState->unknown_74_[phaseState->learnedSkillEntryIndex_e3_]);
            if (var6 != NULL)
            {
                Struct_ov023_021f1868* var7 = GetPartyMemberBaseByIndex_0200ff1c(gameState, var2);
                if (var7 != NULL)
                {
                    char var8[0x80];
                    __clear(var8, sizeof(var8));
                    AppendText_02042058(var8, var6);
                    AppendText_02042058(var8, FindStringInList_02072a68(&battleScene->unknown_5af4_, 0x22));
                    ClearMessageParams_02046380(var0);
                    SetMessageString_02046574((Struct_02046574_2*)var0, 0, var7->pBaseStats_134_);
                    if (var3)
                    {
                        StartMessage_0204500c(var0, var8, 1);
                        var0->unknown_17e2_ = 0;
                        var0->unknown_868_ = 1;
                    }
                    phaseState->learnedSkillEntryIndex_e3_++;
                    phaseState->state_0_++;
                    return battleScene->step_eac_;
                }
            }
            phaseState->learnedSkillEntryIndex_e3_++;
        }
        phaseState->state_0_ = 4;
    }
    else if (phaseState->state_0_ == 3)
    {
        if (phaseState->learnedSkillEntryCount_e2_ <= phaseState->learnedSkillEntryIndex_e3_)
        {
            if (battleScene->unknown_57b4_->idCount_68_ > 0)
                var0->unknown_17fb_ = 0;
        }
        if (IsMessageDismissed_ov023_021f4fc8())
        {
            if (phaseState->learnedSkillEntryCount_e2_ <= phaseState->learnedSkillEntryIndex_e3_)
                phaseState->state_0_++;
            else
                phaseState->state_0_ = 2;
        }
    }
    else if (phaseState->state_0_ == 4)
    {
        short* var9;
        int var10;
        int var11 = battleScene->unknown_57b4_->idCount_68_;
        if (var11 > 0)
        {
            ResetMessageWindow_02043204((char*)var0);
            SafeAllocator* var12 = &battleScene->unknown_5314_;
            var12->Reset();
            var11 = battleScene->unknown_57b4_->idCount_68_;
            var9 = (short*)var12->Allocate(var11 * 2);
            for (int var13 = 0; var13 < var11; var13++)
                var9[var13] = battleScene->unknown_57b4_->ids_6a_[var13];
            battleScene->workAllocator_30_.Reset();
            battleScene->unknown_5770_ = NULL;
            battleScene->unknown_57b4_ = NULL;
            battleScene->unknown_57b8_ = battleScene->workAllocator_30_.Allocate(0x14);
            ClearAccoladeTable_020a13c4((Struct_020a13c4*)battleScene->unknown_57b8_);
            LoadAccoladeTable_020a13e4(battleScene->unknown_57b8_, &battleScene->workAllocator_30_, (int)var9, (unsigned short)var11, 4);
            battleScene->isFirstAward_55d5_ = AwardAccolades_ov023_021ed724(battleScene->unknown_57b8_, var9, var11) & 1 ? 1 : 0;
            Struct_ov023_021f1868_14* var14 = gameState->GetProtagonist();
            StringList var15;
            var15.Reset();
            var15.LoadSubsetFromFile(&battleScene->workAllocator_30_, data_ov023_021fd533, var9, (unsigned short)var11, var14->pPartyMemberData_150_->unknown_49c_.gender_0_0_, 1);
            battleScene->pAccoladeEntries_55d0_ = (Struct_ov023_021f1868_5*)battleScene->workAllocator_30_.Allocate(var11 * sizeof(Struct_ov023_021f1868_5));
            for (var10 = 0; var10 < var11; var10++)
            {
                void* var16 = FindAccolade_020a15bc((AccoladeTable_020a15bc*)battleScene->unknown_57b8_, var9[var10]);
                if (var16 == NULL)
                    continue;
                const char* var17 = var15.GetString(var9[var10]);
                if (var17 == NULL)
                    continue;
                InitAccoladeEntry_ov023_021f222c((Struct_ov023_021f1868_11*)&battleScene->pAccoladeEntries_55d0_[var10]);
                CopyAccoladeEntry_ov023_021f229c(&battleScene->pAccoladeEntries_55d0_[var10], var16);
                SetAccoladeEntryName_ov023_021f2304(&battleScene->pAccoladeEntries_55d0_[var10], (char*)var17);
            }
            battleScene->unknown_57b8_ = NULL;
            battleScene->accoladeEntryCount_55d4_ = var11;
            var12->Reset();
            phaseState->state_0_++;
        }
        else if (var11 == 0)
        {
            battleScene->workAllocator_30_.Reset();
            battleScene->unknown_5770_ = NULL;
            battleScene->unknown_57b4_ = NULL;
            battleScene->isDisconnectHeld_77d1_ = 0;
            FontLoader_0208cb08* var18 = GetFontLoader_02094a00();
            ClearLoadedFontSets_02094b40(var18);
            RequestFontLoad_02094b34(var18, 0x65, 500, 0, 0);
            phaseState->state_0_ = 8;
        }
    }
#else
    GameState* gameState = GameState::GetInstance();
    Struct_ov023_021f1868_8* phaseState = _ZZ21inline_ov023_021f4c04vE1s;
    Struct_ov023_021f1868_3* messageWindow = GetMessageWindow_020421a0();
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    int memberIndex = phaseState->memberIndex_18_;
    int isMemberInParty = IsInParty_02086ef0(GetParty_02010828(gameState), memberIndex);
    if (phaseState->state_0_ == 0)
    {
        battleScene->isDisconnectHeld_77d1_ = 1;
        BackgroundLoader::AddLockGlobal();
        BackgroundLoader::FreeAllocationsGlobal();
        battleScene->workAllocator_30_.Reset();
        unsigned int fileSize;
        void* fileData = LoadFileIntoMemory(data_ov023_021fe200, g_fileScratchSpace, &fileSize);
        ClearSkillTable_0209a338((SkillTable_0200f3a4_8*)battleScene->skillTable_e98_);
        if (fileData != NULL)
            BuildSkillTable_0209a470((SkillTable_0209a470*)battleScene->skillTable_e98_, &battleScene->workAllocator_30_, (Struct_02013fb4*)fileData, fileSize);
        fileData = ExtractFileFromGP2((const char*)(FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0x2b)), (const char*)(FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0x21)), (unsigned int*)(&fileSize));
        battleScene->pSkillStringList_557c_ = (StringList_02072a68_2*)battleScene->workAllocator_30_.Allocate(8);
        ResetStringList_020727d8((StringList_020727d8*)battleScene->pSkillStringList_557c_);
        if (fileData != NULL)
            LoadStringList_020728ac(battleScene->pSkillStringList_557c_, &battleScene->workAllocator_30_, fileData, fileSize, 0, 0, 0);
        fileData = ExtractFileFromGP2((const char*)(data_ov023_021fe25e), (const char*)(data_ov023_021fe273), (unsigned int*)(&fileSize));
        battleScene->pAbilityNounTable_5580_ = battleScene->workAllocator_30_.Allocate(0xc);
        InitNounTable_020e526c(battleScene->pAbilityNounTable_5580_);
        if (fileData != NULL)
            LoadNounTable_020e5604(battleScene->pAbilityNounTable_5580_, &battleScene->workAllocator_30_, fileData, fileSize);
        BackgroundLoader::RemoveLockGlobal();
        battleScene->pSelectionScript_55c4_ = NULL;
        phaseState->loadTaskId_4_ = backgroundLoader->QueueLoadFile(data_ov023_021fe284, NULL);
        phaseState->state_0_++;
    }
    if (phaseState->state_0_ == 1)
    {
        if (backgroundLoader->GetTaskStatus(phaseState->loadTaskId_4_))
        {
            unsigned int scriptSize;
            void* scriptData;
            backgroundLoader->GetLoadedFileByID(phaseState->loadTaskId_4_, &scriptData, &scriptSize);
            battleScene->pSelectionScript_55c4_ = (Struct_ov023_021f1868_4*)battleScene->workAllocator_30_.Allocate(0xd0);
            ResetSelectionScript_0209fe9c((char*)battleScene->pSelectionScript_55c4_);
            LoadSelectionScript_0209fee4((SelectionScript_0209fee4*)battleScene->pSelectionScript_55c4_, &battleScene->workAllocator_30_, (int)scriptData, scriptSize);
            QueueSelectionScriptEntry_0209ff64((SelectionScript_0209ff64*)battleScene->pSelectionScript_55c4_, 100);
            do
            {
                UpdateSelectionScript_0209ff6c((SelectionScript_0209ff6c*)battleScene->pSelectionScript_55c4_);
            } while (!IsSelectionScriptIdle_ov023_021f21f4((Struct_ov023_021f1868_10*)battleScene->pSelectionScript_55c4_));
            backgroundLoader->RemoveTask(phaseState->loadTaskId_4_);
            phaseState->loadTaskId_4_ = -1;
            phaseState->state_0_++;
        }
    }
    else if (phaseState->state_0_ == 2)
    {
        while (phaseState->learnedSkillEntryIndex_e3_ < phaseState->learnedSkillEntryCount_e2_)
        {
            Struct_ov023_021f1868_2* skillEntry = FindSkillEntry_0209a594(battleScene->skillTable_e98_, phaseState->learnedSkillEntryIds_74_[phaseState->learnedSkillEntryIndex_e3_]);
            char* messageText = NULL;
            if (skillEntry != NULL)
                messageText = FindStringInList_02072a68(battleScene->pSkillStringList_557c_, skillEntry->messageId_6_4_);
            if (messageText != NULL)
            {
                Struct_ov023_021f1868* member = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), memberIndex);
                if (member != NULL)
                {
                    char text[0x200];
                    char memberNoun[12];
                    char skillNameText[0x80];
                    __clear(text, sizeof(text));
                    AppendText_02042058(text, messageText);
                    AppendText_02042058(text, FindStringInList_02072a68(&battleScene->resultStringList_5904_, 0x22));
                    ClearMessageParams_02046380(messageWindow);
                    SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, member->pBaseStats_134_);
                    InitPartyMemberNoun_020e4bf4(memberNoun, memberIndex);
                    messageWindow->unknown1_0_ = memberNoun;
                    if (skillEntry->messageId_6_4_ == 1)
                    {
                        void** noun = FindNounInTable_020e5294(battleScene->pAbilityNounTable_5580_, skillEntry->actionId_2_);
                        messageWindow->unknown_8_ = noun;
                        __clear(skillNameText, sizeof(skillNameText));
                        ExpandInflectionTags_020e4864(*noun, skillNameText, 1, 0, 0, 0);
                        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, skillNameText);
                    }
                    else
                    {
                        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, FindStringInList_02072a68(battleScene->pSkillStringList_557c_, (short)(skillEntry->skill_4_0_ + 100)));
                    }
                    int stringIndex = 2;
                    if (skillEntry->messageId_6_4_ == 4 || skillEntry->messageId_6_4_ == 0x10)
                        stringIndex = 1;
                    SetMessageString_02046574((Struct_02046574_2*)messageWindow, stringIndex, FindStringInList_02072a68(battleScene->pSkillStringList_557c_, (short)(skillEntry->effectType_1_3_ + 200)));
                    SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 0, skillEntry->bonus_5_4_);
                    if (isMemberInParty)
                    {
                        StartMessage_0204500c(messageWindow, text, 1, 0xe3);
                        messageWindow->hasTextSound_19b2_ = 0;
                        messageWindow->isOpen_998_ = 1;
                    }
                    phaseState->learnedSkillEntryIndex_e3_++;
                    phaseState->state_0_++;
                    return battleScene->step_eac_;
                }
            }
            phaseState->learnedSkillEntryIndex_e3_++;
        }
        phaseState->state_0_ = 4;
    }
    else if (phaseState->state_0_ == 3)
    {
        if (phaseState->learnedSkillEntryCount_e2_ <= phaseState->learnedSkillEntryIndex_e3_)
        {
            if (battleScene->pSelectionScript_55c4_->idCount_68_ > 0)
                messageWindow->hasNextPageMarker_19ca_ = 0;
        }
        if (IsMessageDismissed_ov023_021f4fc8())
        {
            if (phaseState->learnedSkillEntryCount_e2_ <= phaseState->learnedSkillEntryIndex_e3_)
                phaseState->state_0_++;
            else
                phaseState->state_0_ = 2;
        }
    }
    else if (phaseState->state_0_ == 4)
    {
        int idCount = battleScene->pSelectionScript_55c4_->idCount_68_;
        if (idCount > 0)
        {
            ResetMessageWindow_02043204((char*)messageWindow);
            char* battleUI = battleScene->battleUI_3760_; SafeAllocator* allocator = (SafeAllocator*)(battleUI + 0x1af8);
            allocator->Reset();
            idCount = battleScene->pSelectionScript_55c4_->idCount_68_;
            short* accoladeIds = (short*)allocator->Allocate(idCount * 2);
            for (int i = 0; i < idCount; i++)
                accoladeIds[i] = battleScene->pSelectionScript_55c4_->ids_6a_[i];
            battleScene->workAllocator_30_.Reset();
            battleScene->pSkillStringList_557c_ = NULL;
            battleScene->pAbilityNounTable_5580_ = NULL;
            battleScene->pSelectionScript_55c4_ = NULL;
            battleScene->pAccoladeTable_55c8_ = battleScene->workAllocator_30_.Allocate(0x14);
            ClearAccoladeTable_020a13c4((Struct_020a13c4*)battleScene->pAccoladeTable_55c8_);
            LoadAccoladeTable_020a13e4(battleScene->pAccoladeTable_55c8_, &battleScene->workAllocator_30_, (int)accoladeIds, (unsigned short)idCount, 4);
            battleScene->isFirstAward_55d5_ = AwardAccolades_ov023_021ed724(battleScene->pAccoladeTable_55c8_, accoladeIds, idCount) & 1 ? 1 : 0;
            Struct_ov023_021f1868_14* protagonist = gameState->GetProtagonist();
            StringList stringList;
            stringList.Reset();
            BackgroundLoader::AddLockGlobal();
            unsigned int length = 0;
            char gp2Path[0x40];
            __clear(gp2Path, sizeof(gp2Path));
            char innerFilePath[0x20];
            __clear(innerFilePath, sizeof(innerFilePath));
            Struct_ov023_021f1868_13* memberData = protagonist->pPartyMemberData_150_;
            sprintf(gp2Path, data_ov023_021fe2a0, memberData->unknown_49c_.gender_0_0_);
            sprintf(innerFilePath, data_ov023_021fe2b7, protagonist->pPartyMemberData_150_->unknown_49c_.gender_0_0_);
            void* natData = ExtractFileFromGP2((const char*)(gp2Path), (const char*)(innerFilePath), (unsigned int*)(&length));
            if (natData != NULL)
                stringList.LoadSubsetFromMemory((SafeAllocator*)(&battleScene->workAllocator_30_), (void*)(natData), length, (const short*)(accoladeIds), (unsigned short)idCount);
            BackgroundLoader::RemoveLockGlobal();
            battleScene->pAccoladeEntries_55d0_ = (Struct_ov023_021f1868_5*)battleScene->workAllocator_30_.Allocate(idCount * sizeof(Struct_ov023_021f1868_5));
            for (int i = 0; i < idCount; i++)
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
            battleScene->accoladeEntryCount_55d4_ = idCount;
            allocator->Reset();
            phaseState->state_0_++;
        }
        else if (idCount == 0)
        {
            battleScene->workAllocator_30_.Reset();
            battleScene->pSkillStringList_557c_ = NULL;
            battleScene->pAbilityNounTable_5580_ = NULL;
            battleScene->pSelectionScript_55c4_ = NULL;
            battleScene->isDisconnectHeld_77d1_ = 0;
            FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
            ClearLoadedFontSets_02094b40(fontLoader);
            RequestFontLoad_02094b34(fontLoader, 0x65, 500, 0, 0);
            phaseState->state_0_ = 8;
        }
    }
#endif
    else if (phaseState->state_0_ == 5)
    {
        battleScene->pAccoladeDisplay_55cc_ = (Struct_ov023_021f1868_6*)battleScene->workAllocator_30_.Allocate(0x44c);
        InitAccoladeDisplay_ov023_021eb138(battleScene->pAccoladeDisplay_55cc_, 7);
        battleScene->pAccoladeDisplay_55cc_->flags_438_ |= 8;
        AllocateAccoladeDisplayBuffers_ov023_021eb080(battleScene->pAccoladeDisplay_55cc_, &battleScene->workAllocator_30_);
        SetAccoladeDisplayEntries_ov023_021eb564(battleScene->pAccoladeDisplay_55cc_, battleScene->pAccoladeEntries_55d0_, battleScene->accoladeEntryCount_55d4_);
        SetAccoladeDisplayFirstAwardFlag_ov023_021f2348(battleScene->pAccoladeDisplay_55cc_, battleScene->isFirstAward_55d5_);
        phaseState->state_0_++;
    }
    else if (phaseState->state_0_ == 6)
    {
#if defined(jpn)
        if (battleScene->pAccoladeDisplay_55cc_->flags_438_ & 4)
            phaseState->state_0_++;
#else
        if (inline_ov023_021f1868(battleScene->pAccoladeDisplay_55cc_))
            phaseState->state_0_++;
#endif
    }
    else if (phaseState->state_0_ == 7)
    {
        DestroyAccoladeDisplay_ov023_021eb26c(battleScene->pAccoladeDisplay_55cc_);
        battleScene->workAllocator_30_.Reset();
        battleScene->pAccoladeDisplay_55cc_ = NULL;
        battleScene->pAccoladeEntries_55d0_ = NULL;
        battleScene->accoladeEntryCount_55d4_ = 0;
        battleScene->isFirstAward_55d5_ = 0;
        battleScene->isDisconnectHeld_77d1_ = 0;
        SetMainBrightness(GetResources_0200fb8c((int*)gameState), 0, 0xf);
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        ClearLoadedFontSets_02094b40(fontLoader);
        RequestFontLoad_02094b34(fontLoader, 0x65, 500, 0, 0);
        phaseState->state_0_++;
    }
    else if (phaseState->state_0_ == 8)
    {
        if (UpdateFontLoad_02094b4c(GetFontLoader_02094a00()))
            phaseState->state_0_++;
    }
    else if (phaseState->state_0_ == 9)
    {
        if (!IsBrightnessTransitionActive(GetResources_0200fb8c((int*)gameState)))
        {
            ResetBattleEndPhaseState_ov023_021eefac((Struct_ov023_021eeaac_2*)phaseState);
            return 7;
        }
    }
    return battleScene->step_eac_;
}

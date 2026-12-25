#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include <std_library_functions.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "Resource/GameResources.h"
#include "Resource/GameStrings.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif



#if defined(jpn)
enum { Enum_ov017_021ac3b0_2400 = 0x800 };
#else
enum { Enum_ov017_021ac3b0_2400 = 0x960 };
#endif

struct Struct_02018300_3;
struct Struct_02033834_2;
struct SoundEffectManager_02108760;
struct Struct_020d805c;
struct TimedMessageQueue_020d7aa0_2;
struct Struct_02013fb4;
struct Struct_ov017_021ac3b0_6 { unsigned short shelfIndex_0_; char unknown_2_[0x1e]; short facingAngle_20_; };
struct Struct_ov017_021ac3b0_7 { char unknown_0_[5]; signed char areaLetter_5_; };
struct Struct_ov017_021ac3b0_8 { unsigned short currentZoneID_0_; char unknown_2_[6]; Struct_ov017_021ac3b0_7* pMapRecord_8_; };
struct Struct_ov017_021ac3b0_9 {
    const char* pText_0_; const char* pRecipeText_4_; const char* pKnownText_8_;
    void* pRecipeIds_c_; unsigned short zoneId_10_; short shelfIndex_12_; unsigned char isRecipeBook_14_, flagIndex_15_, recipeCount_16_, isFound_17_;
};
struct Struct_ov017_021ac3b0 {
    short recipeId_0_; unsigned short isMade_2_0_:1, isKnown_2_1_:1, unknown_2_2_:14;
};
struct Struct_ov017_021ac3b0_2 {
    unsigned char unknown_0_, isFinished_1_; char unknown_2_[6]; Struct_ov017_021ac3b0_6* pShelf_8_;
    Struct_ov017_021ac3b0_9* pEntry_c_; SafeAllocator allocator_10_; int loadTaskId_24_;
    unsigned char step_28_, hasHandledHostDisconnect_29_;
};
struct Struct_ov017_021ac3b0_3 {
#if defined(jpn)
    char unknown_0_[0x28]; char* pTextBuffer_5c_; char* pWorkBuffer_60_; char unknown_30_[0x868 - 0x30];
    int isOpen_998_; char unknown_86c_[0x17e2 - 0x86c]; unsigned char hasTextSound_19b2_;
#else
    char unknown1_0_[0x5c]; char* pTextBuffer_5c_; char* pWorkBuffer_60_; char unknown_64_[0x998 - 0x64];
    int isOpen_998_; char unknown_99c_[0x19b2 - 0x99c]; unsigned char hasTextSound_19b2_;
#endif
};
struct Struct_ov017_021ac3b0_4 { char unknown_0_[0x8c]; unsigned char flags_8c_[1]; };
struct Struct_ov017_021ac3b0_5 {
    char unknown_0_[0xc]; int zoneId_c_; char unknown_10_[0x14]; int shelfIndex_24_; char unknown_28_[0xc];
};
extern "C" Struct_ov017_021ac3b0_8* GetZone3D_02012fe4();
extern "C" Struct_ov017_021ac3b0_3* GetMessageWindow_020421a0();
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3*, int);
extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4();
extern "C" void ResetMessageWindow_02043204(char*);
extern "C" void EndBookshelfTask_ov017_021ac32c(Struct_ov017_021ac3b0_2*);
extern "C" int GetFollowCamera_020100f8(char*);
extern "C" void SetCameraFlags_020a28a0(unsigned char*, unsigned char);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" void* GetTimedMessageQueue_020d7a50();
extern "C" int func_020d805c(Struct_020d805c*);
extern "C" void ClearTimedMessageQueue_020d7aa0(TimedMessageQueue_020d7aa0_2*);
#if defined(jpn)
extern "C" void StartMessage_0204500c(void*, const char*, int);
#else
extern "C" void StartMessage_0204500c(void*, const char*, int, int);
#endif
extern "C" void ReleaseFileTablesForSpace_020a0cc4(unsigned int);
extern "C" void SetFacing_02033834(Struct_02033834_2*, int);
extern "C" void LoadFileTables_020a0c0c();
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion*, unsigned int);
extern "C" void RunBookshelfScript_ov017_021acc8c(void*, Struct_02013fb4*, int, int);
extern "C" Struct_ov017_021ac3b0_4* func_0205ec34();
extern "C" int func_0206dfb0(int, unsigned char*, int);
extern "C" void AppendText_02042058(char*, const char*);
extern "C" char* GetFacilityTags_0206f504();
extern "C" void ClearFacilityTags_0206f510(char*);
extern "C" void func_0206f550(char*, char*, char*);
extern "C" int GetAlchemyRecipeStates_020ac2d4(int, void*, Struct_ov017_021ac3b0*, int);
extern "C" void SetAlchemyRecipeStates_020ac104(int, Struct_ov017_021ac3b0*, int);
extern "C" void SetFlag_0206df6c(void*, unsigned char*, int, int);
extern "C" void EnablePlayerControl_020397c0(void*);
extern "C" int RunTrigger_020649b0(void*, int, void*);
extern "C" void RunDeferredTriggerActions_0206f81c(Struct_ov017_021ac3b0_5*);
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;
#if defined(jpn)
extern const char data_ov017_021d7e88[], data_ov017_021d7e96[];
extern const char data_ov017_021d7eb0[], data_ov017_021d7ed2[];
#else
extern const char data_ov017_021d7920[], data_ov017_021d792f[], data_ov017_021d7949[];
#endif
extern AllocatorUnion gMainHeap_02114e20;

// USA: UpdateBookshelfTask_ov017_021ac3b0
extern "C" ARM void UpdateBookshelfTask_ov017_021ac3b0(Struct_ov017_021ac3b0_2* task) {
    GameState* gameState = GameState::GetInstance();
    GetGameResources();
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    Struct_ov017_021ac3b0_8* zone = GetZone3D_02012fe4();
    Struct_ov017_021ac3b0_3* messageWindow = GetMessageWindow_020421a0();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
    DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
    if (!task->hasHandledHostDisconnect_29_ && IsLocalWirelessHostDisconnected_ov017_021959b4()) {
        task->hasHandledHostDisconnect_29_ = 1; ResetMessageWindow_02043204((char*)messageWindow);
        EndBookshelfTask_ov017_021ac32c(task); task->isFinished_1_ = 1; return;
    }
    if (task->step_28_ == 0) {
        int camera = GetFollowCamera_020100f8((char*)gameState);
        if (camera) SetCameraFlags_020a28a0((unsigned char*)camera, 3);
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        void* timedMessageQueue = GetTimedMessageQueue_020d7a50();
        if (func_020d805c((Struct_020d805c*)timedMessageQueue)) ClearTimedMessageQueue_020d7aa0((TimedMessageQueue_020d7aa0_2*)timedMessageQueue);
#if defined(jpn)
        StartMessage_0204500c(messageWindow, data_ov017_021d7e88, 0);
#else
        StartMessage_0204500c(messageWindow, data_ov017_021d7920, 0, 0xe3);
#endif
        messageWindow->hasTextSound_19b2_ = 0; messageWindow->isOpen_998_ = 1;
        ClearLoadedFontSetForSize_02094b3c(fontLoader, 10);
        RequestSingleFontLoad_02094b30(fontLoader, 0x1f6, 1);
        task->step_28_++;
    } else if (task->step_28_ == 1) {
        if (UpdateFontLoad_02094b4c(fontLoader)) task->step_28_++;
    } else if (task->step_28_ == 2) {
        ReleaseFileTablesForSpace_020a0cc4(0x2800);
        DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
        SetFacing_02033834((Struct_02033834_2*)currentLeader, fix32ReduceAngle0To2Pi(task->pShelf_8_->facingAngle_20_));
        Struct_ov017_021ac3b0_7* mapRecord = zone->pMapRecord_8_;
        char gp2[0x50];
#if defined(jpn)
        sprintf(gp2, data_ov017_021d7e96, mapRecord->areaLetter_5_);
        task->loadTaskId_24_ = loader->QueueLoadFile(gp2, 0);
#else
        char innerFile[0x40];
        sprintf(gp2, data_ov017_021d792f, mapRecord->areaLetter_5_);
        sprintf(innerFile, data_ov017_021d7949, mapRecord->areaLetter_5_);
        task->loadTaskId_24_ = loader->QueueLoadFileInGP2(gp2, innerFile, 0);
#endif
        task->step_28_++;
    } else if (task->step_28_ == 3) {
        if (!loader->GetTaskStatus(task->loadTaskId_24_)) return;
        if (loader->GetDetailedTaskStatus(task->loadTaskId_24_) != 2) {
            loader->RemoveTask(task->loadTaskId_24_); task->loadTaskId_24_ = -1; task->isFinished_1_ = 1;
            EndBookshelfTask_ov017_021ac32c(task); LoadFileTables_020a0c0c(); return;
        }
        void* fileData; unsigned int fileSize;
        loader->GetLoadedFileByID(task->loadTaskId_24_, &fileData, &fileSize);
        task->allocator_10_.CreateTypeA(AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x2800), 0x2800);
        task->allocator_10_.Reset();
        Struct_ov017_021ac3b0_8* zone = GetZone3D_02012fe4();
        Struct_ov017_021ac3b0_9* entry = (Struct_ov017_021ac3b0_9*)task->allocator_10_.Allocate(0x18);
        task->pEntry_c_ = entry;
        entry->pText_0_ = 0; entry->pRecipeText_4_ = 0; entry->pKnownText_8_ = 0; entry->pRecipeIds_c_ = 0;
        entry->zoneId_10_ = 0; entry->shelfIndex_12_ = -1;
        entry->isRecipeBook_14_ = 0; entry->flagIndex_15_ = 0; entry->recipeCount_16_ = 0; entry->isFound_17_ = 0;
        task->pEntry_c_->zoneId_10_ = zone->currentZoneID_0_; task->pEntry_c_->shelfIndex_12_ = task->pShelf_8_->shelfIndex_0_;
        RunBookshelfScript_ov017_021acc8c(&task->allocator_10_, (Struct_02013fb4*)fileData, fileSize, (int)task->pEntry_c_);
        loader->RemoveTask(task->loadTaskId_24_); task->loadTaskId_24_ = -1; task->step_28_ = 4;
    } else if (task->step_28_ == 4) {
        char* textBuffer = messageWindow->pTextBuffer_5c_;
        char* workBuffer = messageWindow->pWorkBuffer_60_;
        memset(textBuffer, 0, Enum_ov017_021ac3b0_2400); memset(workBuffer, 0, Enum_ov017_021ac3b0_2400);
        if (task->pEntry_c_->isFound_17_) {
            const char* text = task->pEntry_c_->pText_0_;
            if (task->pEntry_c_->isRecipeBook_14_ == 1) {
                Struct_ov017_021ac3b0_4* flagManager = func_0205ec34();
                if (func_0206dfb0((int)flagManager, flagManager->flags_8c_, 0x777)) {
                    text = task->pEntry_c_->pRecipeText_4_;
                    if (func_0206dfb0((int)flagManager, flagManager->flags_8c_, task->pEntry_c_->flagIndex_15_ + 0x114c) && task->pEntry_c_->pKnownText_8_)
                        text = task->pEntry_c_->pKnownText_8_;
                }
            }
            if (text) AppendText_02042058(workBuffer, text);
#if defined(jpn)
            else AppendText_02042058(workBuffer, data_ov017_021d7eb0);
        } else AppendText_02042058(workBuffer, data_ov017_021d7ed2);
#else
            else AppendText_02042058(workBuffer, GetGameString((eGameString)(0x3f2)));
        } else AppendText_02042058(workBuffer, GetGameString((eGameString)(0x53)));
#endif
        if (strlen(workBuffer) >= Enum_ov017_021ac3b0_2400) workBuffer[Enum_ov017_021ac3b0_2400 - 1] = 0;
        char* facilityTags = GetFacilityTags_0206f504();
        ClearFacilityTags_0206f510(facilityTags); func_0206f550(facilityTags, workBuffer, textBuffer);
#if defined(jpn)
        StartMessage_0204500c(messageWindow, textBuffer, 0);
#else
        StartMessage_0204500c(messageWindow, textBuffer, 0, 0xe3);
#endif
        messageWindow->isOpen_998_ = 1; messageWindow->hasTextSound_19b2_ = 0; task->step_28_ = 5;
    } else if (task->step_28_ == 5) {
        if (messageWindow->isOpen_998_) return;
        Struct_ov017_021ac3b0_4* flagManager = func_0205ec34();
        if (func_0206dfb0((int)flagManager, flagManager->flags_8c_, 0x777) && task->pEntry_c_->isRecipeBook_14_ == 1 &&
            !func_0206dfb0((int)flagManager, flagManager->flags_8c_, task->pEntry_c_->flagIndex_15_ + 0x114c)) {
            unsigned char count = task->pEntry_c_->recipeCount_16_;
            if (count) {
                Struct_ov017_021ac3b0* states = (Struct_ov017_021ac3b0*)task->allocator_10_.Allocate(count * 4);
                for (unsigned char i = 0; i < count; i++) {
                    states[i].recipeId_0_ = -1; states[i].isMade_2_0_ = 0; states[i].isKnown_2_1_ = 0; states[i].unknown_2_2_ = 0;
                }
                if (GetAlchemyRecipeStates_020ac2d4(0, task->pEntry_c_->pRecipeIds_c_, states, count)) {
                    for (unsigned char i = 0; i < count; i++) states[i].isKnown_2_1_ = 1;
                    SetAlchemyRecipeStates_020ac104(0, states, count);
                }
            }
            SetFlag_0206df6c(flagManager, flagManager->flags_8c_, task->pEntry_c_->flagIndex_15_ + 0x114c, 1);
        }
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00(); CancelFontLoad_02094ab0(fontLoader);
        RequestFontLoad_02094b34(fontLoader, 0x6f, 0x1388, 1, 1);
        task->step_28_ = 6;
    } else if (task->step_28_ == 6) {
        if (!UpdateFontLoad_02094b4c(GetFontLoader_02094a00())) return;
        EndBookshelfTask_ov017_021ac32c(task); EnablePlayerControl_020397c0(currentLeader); task->isFinished_1_ = 1;
        Struct_ov017_021ac3b0_4* flagManager = func_0205ec34();
        Struct_ov017_021ac3b0_5 triggerResult;
        triggerResult.zoneId_c_ = zone->currentZoneID_0_; triggerResult.shelfIndex_24_ = task->pShelf_8_->shelfIndex_0_;
        if (RunTrigger_020649b0(flagManager, 0x18, &triggerResult)) RunDeferredTriggerActions_0206f81c(&triggerResult);
    }
}

#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "Resource/Brightness.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif



struct StringListEntry_02072a68;
struct StringList_02072a68_2 { StringListEntry_02072a68* unknown_0_; short capacity_4_; short unknown_6_; };
struct Struct_020d80b0_3 {
    unsigned char unknown_0_[4];
    int unknown_4_;
    int step_8_;
    StringList_02072a68_2 stringList_c_;
    SafeAllocator allocator_14_;
    int loadTaskId_28_;
};
struct Struct_02018300_3;
struct SoundEffectManager_02108760;
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern AllocatorUnion gMainHeap_02114e20;
extern char gTreasureMapTutorialStringPath_020f235c[];
extern char gTreasureMapTutorialStringFileName_020f2371[];
extern "C" void func_0202ae18(GameState*);
extern "C" Zone3D* GetZone3D_02012fe4();
extern "C" void* func_0205ec34();
extern "C" int GetMessageWindow_020421a0();
extern "C" int GetFollowCamera_020100f8(char*);
extern "C" void EndTreasureMapTask_020d8484(Struct_020d80b0_3*);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3*, int);
extern "C" void DisableCameraTurning_020a27b8(unsigned char*);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion*, unsigned int);
extern "C" void LoadStringList_020728ac(StringList_02072a68_2*, SafeAllocator*, void*, unsigned int, int, int, int);
extern "C" void ClearMessageParams_02046380(void*);
extern "C" int func_0206dfb0(int, unsigned char*, int);
extern "C" void SetFlag_0206df6c(void*, unsigned char*, int, int);
extern "C" void* FindStringInList_02072a68(StringList_02072a68_2*, int);
#if defined(jpn)
extern "C" void StartMessage_0204500c(void*, char*, int);
#define SHOW_TEXT_020d80b0(d, t) StartMessage_0204500c(d, t, 0)
extern char gTreasureMapTutorialStringPath_jpn_020f24b8[];
#else
extern "C" void StartMessage_0204500c(void*, char*, int, int);
#define SHOW_TEXT_020d80b0(d, t) StartMessage_0204500c(d, t, 0, 0xe3)
#endif
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" void EnablePlayerControl_020397c0(void*);
extern "C" void RestartMapDisplay_020dc2d0(int);
struct Struct_020d80b0 {
#if defined(jpn)
    unsigned char unknown_0_[0x28];
    char* pTextBuffer_5c_;
    unsigned char unknown_2c_[0x868-0x2c];
    int isOpen_998_;
    unsigned char unknown_86c_[0x17e2-0x86c];
#else
    unsigned char unknown1_0_[0x5c];
    char* pTextBuffer_5c_;
    unsigned char unknown_60_[0x998-0x60];
    int isOpen_998_;
    unsigned char unknown_99c_[0x19b2-0x99c];
#endif
    unsigned char hasTextSound_19b2_;
};
struct Struct_020d80b0_2 { unsigned char unknown_0_[0x8c]; unsigned char flags_8c_[1]; };

// USA: UpdateTreasureMapTask_020d80b0
extern "C" ARM void UpdateTreasureMapTask_020d80b0(Struct_020d80b0_3* task) {
    GameState* gameState = GameState::GetInstance();
    func_0202ae18(gameState);
    GameResources* gameResources = GetGameResources();
    Struct_020d80b0* messageWindow = (Struct_020d80b0*)GetMessageWindow_020421a0();
    GameObject* currentLeader;
    Struct_020d80b0_2* flagManager;
    Zone3D_StructPtr_8* currentMap = GetZone3D_02012fe4()->pUnknownStruct_8_;
    GrottoStruct* grotto = gameState->GetGrottoStruct();
    currentLeader = gameState->GetUnknownGameObject();
    flagManager = (Struct_020d80b0_2*)func_0205ec34();
    unsigned char* camera = (unsigned char*)GetFollowCamera_020100f8((char*)gameState);
    if (grotto->activeMapData.GetDiscoveryState() != 1) {
        task->step_8_ = 7;
        EndTreasureMapTask_020d8484(task);
    }
    if (task->step_8_ == 0) {
        DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
        DisableCameraTurning_020a27b8(camera);
        task->allocator_14_.CreateTypeA(AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x300), 0x300);
#if defined(jpn)
        task->loadTaskId_28_ = BackgroundLoader::GetInstance()->QueueLoadFile(gTreasureMapTutorialStringPath_jpn_020f24b8, 0);
#else
        task->loadTaskId_28_ = BackgroundLoader::GetInstance()->QueueLoadFileInGP2(gTreasureMapTutorialStringPath_020f235c, gTreasureMapTutorialStringFileName_020f2371, 0);
#endif
        task->step_8_ = 1;
    } else if (task->step_8_ == 1) {
        if (BackgroundLoader::GetInstance()->GetTaskStatus(task->loadTaskId_28_)) {
            void* fileData;
            unsigned int fileSize;
            BackgroundLoader::GetInstance()->GetLoadedFileByID(task->loadTaskId_28_, &fileData, &fileSize);
            task->allocator_14_.Reset();
            LoadStringList_020728ac(&task->stringList_c_, &task->allocator_14_, fileData, fileSize, 0, 0, 0);
            BackgroundLoader::GetInstance()->RemoveTask(task->loadTaskId_28_);
            task->loadTaskId_28_ = -1;
            ClearMessageParams_02046380(messageWindow);
            RequestSingleFontLoad_02094b30(GetFontLoader_02094a00(), 0x203, 0);
            task->step_8_ = 2;
        }
    } else if (task->step_8_ == 2) {
        if (UpdateFontLoad_02094b4c(GetFontLoader_02094a00())) {
            if (func_0206dfb0((int)flagManager, flagManager->flags_8c_, 0x119e)) task->step_8_ = 5;
            else {
                task->step_8_ = 3;
                SetFlag_0206df6c(flagManager, flagManager->flags_8c_, 0x119e, 1);
            }
        }
    } else if (task->step_8_ == 3) {
        char* tutorialText = messageWindow->pTextBuffer_5c_;
        strcpy(tutorialText, (char*)FindStringInList_02072a68(&task->stringList_c_, 2));
        SHOW_TEXT_020d80b0(messageWindow, tutorialText);
        messageWindow->hasTextSound_19b2_ = 0;
        messageWindow->isOpen_998_ = 1;
        task->step_8_ = 4;
    } else if (task->step_8_ == 4) {
        if (!messageWindow->isOpen_998_) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            task->step_8_ = 5;
        }
    } else if (task->step_8_ == 5) {
        char* goalText = messageWindow->pTextBuffer_5c_;
        strcpy(goalText, (char*)FindStringInList_02072a68(&task->stringList_c_, 1));
        SHOW_TEXT_020d80b0(messageWindow, goalText);
        messageWindow->hasTextSound_19b2_ = 0;
        messageWindow->isOpen_998_ = 1;
        task->step_8_ = 6;
    } else if (task->step_8_ == 6) {
        if (!messageWindow->isOpen_998_) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            task->step_8_ = 7;
        }
    } else if (task->step_8_ == 7) {
        EnablePlayerControl_020397c0(currentLeader);
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        ClearLoadedFontSet_02094b38(fontLoader, 0x203);
        CancelFontLoad_02094ab0(fontLoader);
        if (currentMap && !currentMap->unknown_c_low_) EndTreasureMapTask_020d8484(task);
        else {
            SetSubBrightness(gameResources, -16, 15);
            task->step_8_ = 8;
        }
    } else if (task->step_8_ == 8) {
        if (!IsBrightnessTransitionActive(gameResources)) {
            RestartMapDisplay_020dc2d0(2);
            task->step_8_ = 9;
        }
    } else if (task->step_8_ == 9) EndTreasureMapTask_020d8484(task);
}

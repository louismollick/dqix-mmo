#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Resource/Brightness.h"
#include "Combat/BufferedScriptResult.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define data_ov017_021d7c10 data_ov017_021d832c
#endif
struct Struct_02018300_3 { char unknown_0_[0xb2]; short moveSpeed_b2_; };
struct Struct_02046f84 { char unknown_0_[0xf0]; };
struct Struct_ov017_021b6290 {
    unsigned char unknown_0_, isFinished_1_;
    char unknown_2_[6];
    unsigned char isSavingVisibility_8_;
    char unknown_9_[3];
    Struct_02046f84 transitionEffect_c_;
    unsigned char step_fc_, delayFrames_fd_;
    short scriptedBattleId_fe_, loadTaskId_100_;
};
struct MusicManager_02109bf4_4;
struct Struct_0203e5d8;
struct Queue_02038598_5;
extern "C" void* GetZone3D_02012fe4();
extern "C" unsigned char* GetColorFade_020704fc();
extern "C" void SaveBMDJEntryVisibility_02017c58(void*);
extern "C" int LoadBattleTransitionObject_02046cc8(Struct_02046f84*);
extern "C" int UpdateBattleTransitionEffect_0204700c(Struct_02046f84*);
extern "C" void* func_ov017_021b8478(void*);
extern "C" void StartBattleMusic_0209c480(MusicManager_02109bf4_4*, int);
extern "C" void SetMusicVolume_0209c2e0(MusicManager_02109bf4_4*, int, int);
extern "C" void SetSoundEffectVolume_0205e944(void*, int);
extern "C" void CloseMessageWindow_02043124(void*);
extern "C" int abs(int);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3*, int);
extern "C" void StopMusic_0209c678(MusicManager_02109bf4_4*, int);
extern "C" int IsTypeInQueue_02046b60(Queue_02038598_5*, int);
extern "C" void* GetMessageWindow_020421a0();
extern "C" Struct_0203e5d8* GetNPCManager_0203cf4c();
extern "C" void func_0203e5d8(Struct_0203e5d8*, int);
extern "C" float GetColorFadeLevel_020709ac(unsigned char*);
extern "C" unsigned int* func_020d6c00();
extern "C" void SetGlobalFlags_020466e4(unsigned int*, unsigned int);
extern "C" void func_02047198(Struct_02046f84*);
extern "C" void func_02046f84(Struct_02046f84*);
extern "C" void InitTextureVRAM_ov017_0218d274(void* arg0);
extern "C" void StageAllPartyMemberTextures_ov017_0218f79c(void*);
extern "C" void StageMonsterModelTemplateTextures_ov017_021a2840(GameResources*);
extern char data_ov017_021d7c10[];
extern MusicManager_02109bf4_4 gMusicManager_02109bf4;
extern char gSoundEffectManager_02108760[];
// USA: UpdateBattleTransitionTask_ov017_021b6290
extern "C" ARM void UpdateBattleTransitionTask_ov017_021b6290(Struct_ov017_021b6290* task) {
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    GetZone3D_02012fe4();
    Struct_02018300_3* currentLeader = (Struct_02018300_3*)gameState->GetUnknownGameObject();
    unsigned char* colorFade = GetColorFade_020704fc();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    void* battleManager = gameResources->unknown_ptr_3718;
    if (task->step_fc_ == 0) {
        DisablePlayerControl_020397cc(currentLeader, 1);
        currentLeader->moveSpeed_b2_ = 0;
        if (task->scriptedBattleId_fe_ >= 0) {
            task->loadTaskId_100_ = loader->QueueLoadFile(data_ov017_021d7c10, 0);
            StopMusic_0209c678(&gMusicManager_02109bf4, 10);
        }
        if (task->scriptedBattleId_fe_ <= 0) task->delayFrames_fd_ = 0;
        if (task->isSavingVisibility_8_) SaveBMDJEntryVisibility_02017c58(GetZone3D_02012fe4());
        task->step_fc_ = 1;
    }
    if (task->delayFrames_fd_) --task->delayFrames_fd_;
    if (task->step_fc_ == 1) {
        if (LoadBattleTransitionObject_02046cc8(&task->transitionEffect_c_)) task->step_fc_ = 2;
    } else if (task->step_fc_ == 2) {
        if (task->delayFrames_fd_ == 0) {
            int battleMusicIndex = 23;
            if (task->loadTaskId_100_ > BackgroundLoader::TaskStatus_Invalid) {
                if (!loader->GetTaskStatus(task->loadTaskId_100_)) return;
                void* fileData;
                unsigned int fileSize;
                loader->GetLoadedFileByID(task->loadTaskId_100_, &fileData, &fileSize);
                Struct_02074060 localScriptedBattle;
                Struct_02074060* scriptedBattle = &localScriptedBattle;
                if (IsTypeInQueue_02046b60((Queue_02038598_5*)gameResources->unknown_ptr_array_36fc[0], 10)) {
                    void* battleSetup = func_ov017_021b8478(battleManager);
                    if (battleSetup) scriptedBattle = (Struct_02074060*)((char*)battleSetup + 0x10);
                }
                if (func_0207416c(scriptedBattle, task->scriptedBattleId_fe_, fileData, fileSize)) battleMusicIndex = scriptedBattle->battleMusicIndex_e_;
                loader->RemoveTask(task->loadTaskId_100_);
                task->loadTaskId_100_ = BackgroundLoader::TaskStatus_Invalid;
            }
            StartBattleMusic_0209c480(&gMusicManager_02109bf4, battleMusicIndex);
            SetMusicVolume_0209c2e0(&gMusicManager_02109bf4, 127, 0);
            SetSoundEffectVolume_0205e944(gSoundEffectManager_02108760, 127);
            SetFlags04(gameResources, 0x40);
            CloseMessageWindow_02043124(GetMessageWindow_020421a0());
            func_0203e5d8(GetNPCManager_0203cf4c(), 0);
            if ((int)GetColorFadeLevel_020709ac(colorFade) > 30 || abs(GetBrightness((GameResources*)gameResources, false)) == 16) {
                SetMainBrightness(gameResources, -16, 0);
                if (GetBrightness((GameResources*)gameResources, true) == 0) {
                    SetSubBrightness(gameResources, -16, 15);
                }
                task->step_fc_ = 4;
            } else task->step_fc_ = 3;
        }
    } else if (task->step_fc_ == 3) {
        if (UpdateBattleTransitionEffect_0204700c(&task->transitionEffect_c_)) task->step_fc_ = 4;
    } else if (task->step_fc_ == 4) {
        if (!IsBrightnessTransitionActive(gameResources)) {
            SetFlags04(gameResources, 4);
            SetFlags04(gameResources, 16);
            SetFlags04(gameResources, 2);
            SetFlags00(gameResources, 4);
            SetGlobalFlags_020466e4(func_020d6c00(), 1);
            func_02047198(&task->transitionEffect_c_);
            func_02046f84(&task->transitionEffect_c_);
            InitTextureVRAM_ov017_0218d274(gameResources);
            StageAllPartyMemberTextures_ov017_0218f79c(gameResources);
            StageMonsterModelTemplateTextures_ov017_021a2840(gameResources);
            func_0203e5d8(GetNPCManager_0203cf4c(), 1);
            task->isFinished_1_ = 1;
        }
    }
}

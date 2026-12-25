#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "World/Object3D.h"
#include "Input/Input.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


extern "C" int GetMessageWindow_020421a0(void);
extern "C" unsigned char GetOwnPartyLeaderObjectIndex_020100b0(GameState* gameState);
extern "C" int GetFollowLineIndex_02039874(void* object);
extern "C" int GetCurrentGestureId_02053604(signed char* gameObject);

extern "C" void StopGesture_020531f0(void* gameObject);
struct ObjectArchiveLoadInfo;
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void QueueGestureFileLoads_0205308c(void* gameObject, int gestureId);
extern "C" void* func_0205ec34(void);
extern "C" void RunDeferredTriggerActions_0206f81c(void* triggerResult);

struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);

extern "C" void StopSoundEffect_0205eabc(void* manager, void* handle, int fadeDuration);
extern "C" int func_02064a9c(void* arg0, void* arg1);
extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" void func_ov017_021cc2f0(int);
extern "C" void SetCameraFlags_020a28a0(unsigned char* camera, unsigned char flags);
extern "C" void ClearCameraFlags_020a28b0(unsigned char* camera, int flags);

struct Struct_02053634 {
    int unknown_0_;
    void* pFileData_4_;
    unsigned int fileSize_8_;
    void* pAllocator_c_;
    int isCopiedToAllocator_10_;
    int unknown_14_;
    int unknown_18_;
    int packageID_1c_;
};

struct Struct_020e7c94 { short gestureId_0_; short soundEffectIndex_2_; };
extern struct Struct_020e7c94 data_020e7c94[];

extern char data_020f0477;
extern char gGestureInAnimationName_020f047e;
extern int gSoundEffectManager_02108760;
extern char gGestureLoopAnimationName_020f0481;
extern char data_020f0486;

#if defined(jpn)
#define OBJECT_OFFSET(offset) ((offset) - 0xc)
#define GLOBAL_ACTIVE_OFFSET 0x17e1
#else
#define OBJECT_OFFSET(offset) (offset)
#define GLOBAL_ACTIVE_OFFSET 0x19b1
#endif

// USA: UpdateGesture_02053634
extern "C" ARM void UpdateGesture_02053634(void* gameObject) {
    char* gameObjectBytes = (char*)gameObject;
    GameState* gameState = GameState::GetInstance();

    int isPerformingGesture = gameObjectBytes[OBJECT_OFFSET(0x17c)] > 0 ? 1 : 0;
    if (isPerformingGesture != 0) {
        short objectIndex = *(short*)(gameObjectBytes + 4);
        int ownPartyLeaderObjectIndex = GetOwnPartyLeaderObjectIndex_020100b0(gameState);
        if (ownPartyLeaderObjectIndex == objectIndex
            && ((unsigned char*)GetMessageWindow_020421a0())[GLOBAL_ACTIVE_OFFSET] != 0) {
            StopGesture_020531f0(gameObjectBytes);
            return;
        }
    }

    GameObject* partyMember = gameState->GetPartyMemberByIndex(*(short*)(gameObjectBytes + 4));
    int isStillPerformingGesture = gameObjectBytes[OBJECT_OFFSET(0x17c)] > 0 ? 1 : 0;
    if (isStillPerformingGesture != 0) {
        if (GetFollowLineIndex_02039874(partyMember) > 0) {
            StopGesture_020531f0(gameObjectBytes);
            return;
        }
    }

    signed char gestureStep = gameObjectBytes[OBJECT_OFFSET(0x17e)];
    if (gestureStep == 0) {
        BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
        if (backgroundLoader->GetTaskStatus(*(int*)(gameObjectBytes + OBJECT_OFFSET(0x180))) == 0) {
            return;
        }
        if (*(int*)(gameObjectBytes + OBJECT_OFFSET(0x194)) >= 0) {
            if (backgroundLoader->GetTaskStatus(*(int*)(gameObjectBytes + OBJECT_OFFSET(0x194))) == 0) {
                return;
            }
        }

        int isNextGestureLoadNeeded = 0;
        if (backgroundLoader->GetDetailedTaskStatus(*(int*)(gameObjectBytes + OBJECT_OFFSET(0x180))) != 2) {
            goto detailFail;
        }
        {
        ((Object3D*)gameObjectBytes)->RemoveAnimationPackageByID(2);
        void* fileData;
        unsigned int fileSize;
        backgroundLoader->GetLoadedFileByID(*(int*)(gameObjectBytes + OBJECT_OFFSET(0x180)), &fileData, &fileSize);
        if (fileData != 0) {
            void* modelMemory = *(void**)(gameObjectBytes + OBJECT_OFFSET(0x154));
            void* archiveAllocator = (char*)modelMemory + 0x554;
            ((SafeAllocator*)archiveAllocator)->Reset();

            struct Struct_02053634 loadInfo;
            loadInfo.pFileData_4_ = fileData;
            loadInfo.unknown_0_ = 0;
            loadInfo.unknown_14_ = 0;
            loadInfo.unknown_18_ = 0;
            loadInfo.fileSize_8_ = fileSize;
            loadInfo.pAllocator_c_ = archiveAllocator;
            loadInfo.packageID_1c_ = 2;
            loadInfo.isCopiedToAllocator_10_ = 1;
            if (((Object3D*)gameObjectBytes)->LoadFromCCHROrCMOTArchive((ObjectArchiveLoadInfo*)&loadInfo, (int (*)(BCFG::AnimationRecord*))0) == 0) {
                goto loadFail;
            }
            if (((Object3D*)gameObjectBytes)->MaybeSetRegularAnimation(&data_020f0477, 1) == 0) {
                if (((Object3D*)gameObjectBytes)->MaybeSetRegularAnimation(&gGestureInAnimationName_020f047e, 1) == 0) {
                    StopGesture_020531f0(gameObjectBytes);
                    return;
                }
                gameObjectBytes[OBJECT_OFFSET(0x17f)] = 1;
            } else {
                gameObjectBytes[OBJECT_OFFSET(0x17f)] = 0;
            }

            if (gameObjectBytes[OBJECT_OFFSET(0x17f)] == 0) {
                if (gameObjectBytes[OBJECT_OFFSET(0x17d)] + 1 < gameObjectBytes[OBJECT_OFFSET(0x17c)]) {
                    isNextGestureLoadNeeded = 1;
                }
            }

            struct Struct_020e7c94* gestureSound = data_020e7c94;
            for (; gestureSound->gestureId_0_ > 0; gestureSound++) {
                if (gestureSound->gestureId_0_ != GetCurrentGestureId_02053604((signed char*)gameObjectBytes)) continue;
                void* handle = 0;
                if (gestureSound->soundEffectIndex_2_ == 0x4e) {
                    handle = gameObjectBytes + OBJECT_OFFSET(0x198);
                }
                unsigned short currentZoneID = *(unsigned short*)GetZone3D_02012fe4();
                if (currentZoneID == ((Object3D*)gameObjectBytes)->GetField06()) {
                    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, gestureSound->soundEffectIndex_2_, (int)handle);
                }
                break;
            }
            gameObjectBytes[OBJECT_OFFSET(0x17e)] = 1;
            goto loadOK;
        loadFail:
            StopGesture_020531f0(gameObjectBytes);
            return;
        } else {
            goto loadOK;
        }
    loadOK:
        gameObjectBytes[OBJECT_OFFSET(0x185)] = 1;
        goto detailOK;
    detailFail:
        StopGesture_020531f0(gameObjectBytes);
        return;
        }
    detailOK:
        backgroundLoader->RemoveTask(*(int*)(gameObjectBytes + OBJECT_OFFSET(0x180)));
        *(int*)(gameObjectBytes + OBJECT_OFFSET(0x180)) = -1;
        if (isNextGestureLoadNeeded != 0) {
            if (*(unsigned char*)(gameObjectBytes + OBJECT_OFFSET(0x185)) != 0) {
                gameObjectBytes[OBJECT_OFFSET(0x186)] = 1;
            } else {
                signed char gestureIndex = gameObjectBytes[OBJECT_OFFSET(0x17d)];
                char* nextGestureBytes = gameObjectBytes + (gestureIndex + 1) + 0x100;
                QueueGestureFileLoads_0205308c(gameObjectBytes, nextGestureBytes[OBJECT_OFFSET(0x78)]);
            }
        }
    } else {
        if (gestureStep == 1) {
            if (((Object3D*)gameObjectBytes)->HasAnimationStopped() == 0) {
                return;
            }
            if (gameObjectBytes[OBJECT_OFFSET(0x17f)] == 0) {
                gameObjectBytes[OBJECT_OFFSET(0x17d)] = gameObjectBytes[OBJECT_OFFSET(0x17d)] + 1;
                if (gameObjectBytes[OBJECT_OFFSET(0x17d)] < gameObjectBytes[OBJECT_OFFSET(0x17c)]) {
                    gameObjectBytes[OBJECT_OFFSET(0x17e)] = 0;
                    *(int*)(gameObjectBytes + OBJECT_OFFSET(0x190)) = 0;
                    return;
                }
                short objectIndex = *(short*)(gameObjectBytes + 4);
                if (objectIndex == GetOwnPartyLeaderObjectIndex_020100b0(gameState)) {
                    void* flagManager = func_0205ec34();
                    unsigned char triggerResult[0x34];
                    for (int i = 0; i < 4; i++) {
                        char* gestureBytes = gameObjectBytes + i + 0x100;
                        ((signed char*)(triggerResult + 0x2a))[i] = gestureBytes[OBJECT_OFFSET(0x78)];
                    }
                    if (func_02064a9c(flagManager, triggerResult) != 0) {
                        RunDeferredTriggerActions_0206f81c(triggerResult);
                    }
                }
                StopGesture_020531f0(gameObjectBytes);
                return;
            } else if (gameObjectBytes[OBJECT_OFFSET(0x17f)] == 1) {
                int isPlayedOnce = 0;
                if (gameObjectBytes[OBJECT_OFFSET(0x17c)] > 1) {
                    isPlayedOnce = 1;
                    if (GetCurrentGestureId_02053604((signed char*)gameObjectBytes) == 0x19) {
                        StopSoundEffect_0205eabc((void*)&gSoundEffectManager_02108760, gameObjectBytes + OBJECT_OFFSET(0x198), 0);
                    }
                }
                if (((Object3D*)gameObjectBytes)->MaybeSetRegularAnimation(&gGestureLoopAnimationName_020f0481, isPlayedOnce) != 0) {
                    gameObjectBytes[OBJECT_OFFSET(0x17e)] = 2;
                    return;
                }
                StopGesture_020531f0(gameObjectBytes);
                return;
            } else {
                StopGesture_020531f0(gameObjectBytes);
                return;
            }
        } else if (gestureStep == 2) {
            gameState = GameState::GetInstance();
            int camera = GetFollowCamera_020100f8((char*)gameState);
            int isLoopEnding = 0;
            if (gameObjectBytes[OBJECT_OFFSET(0x17c)] > 1) {
                if (((Object3D*)gameObjectBytes)->HasAnimationStopped() != 0) {
                    isLoopEnding = 1;
                }
            } else {
                short objectIndex = *(short*)(gameObjectBytes + 4);
                if (objectIndex == GetOwnPartyLeaderObjectIndex_020100b0(gameState)
                    && g_keyManager.TestKeysPressed(0xc03) != 0) {
                    isLoopEnding = 1;
                    func_ov017_021cc2f0(*(short*)(gameObjectBytes + 4));
                } else {
                    if (*(unsigned char*)(gameObjectBytes + OBJECT_OFFSET(0x184)) != 0) {
                        gameObjectBytes[OBJECT_OFFSET(0x184)] = *(unsigned char*)(gameObjectBytes + OBJECT_OFFSET(0x184)) - 1;
                        isLoopEnding = 1;
                    } else if (camera != 0) {
                        SetCameraFlags_020a28a0((unsigned char*)camera, 1);
                    }
                }
                if (isLoopEnding != 0 && camera != 0) {
                    ClearCameraFlags_020a28b0((unsigned char*)camera, 1);
                }
            }
            if (isLoopEnding == 0) {
                return;
            }
            if (((Object3D*)gameObjectBytes)->MaybeSetRegularAnimation(&data_020f0486, 1) == 0) {
                StopGesture_020531f0(gameObjectBytes);
                return;
            }
            {
                signed char gestureIndex = gameObjectBytes[OBJECT_OFFSET(0x17d)];
                signed char gestureCount = gameObjectBytes[OBJECT_OFFSET(0x17c)];
                int nextGestureIndex = gestureIndex + 1;
                if (nextGestureIndex < gestureCount) {
                    char* nextGestureBytes = gameObjectBytes + nextGestureIndex + 0x100;
                    QueueGestureFileLoads_0205308c(gameObjectBytes, nextGestureBytes[OBJECT_OFFSET(0x78)]);
                }
            }
            gameObjectBytes[OBJECT_OFFSET(0x17e)] = 3;
            return;
        } else if (gestureStep == 3) {
            if (((Object3D*)gameObjectBytes)->HasAnimationStopped() == 0) {
                return;
            }
            if (GetCurrentGestureId_02053604((signed char*)gameObjectBytes) == 0x19) {
                StopSoundEffect_0205eabc((void*)&gSoundEffectManager_02108760, gameObjectBytes + OBJECT_OFFSET(0x198), 0);
            }
            gameObjectBytes[OBJECT_OFFSET(0x17d)] = gameObjectBytes[OBJECT_OFFSET(0x17d)] + 1;
            if (gameObjectBytes[OBJECT_OFFSET(0x17d)] < gameObjectBytes[OBJECT_OFFSET(0x17c)]) {
                gameObjectBytes[OBJECT_OFFSET(0x17e)] = 0;
                *(int*)(gameObjectBytes + OBJECT_OFFSET(0x190)) = 0;
                return;
            }
            short objectIndex = *(short*)(gameObjectBytes + 4);
            if (objectIndex == GetOwnPartyLeaderObjectIndex_020100b0(gameState)) {
                void* flagManager = func_0205ec34();
                unsigned char triggerResult[0x34];
                for (int i = 0; i < 4; i++) {
                    char* gestureBytes = gameObjectBytes + i + 0x100;
                    ((signed char*)(triggerResult + 0x2a))[i] = gestureBytes[OBJECT_OFFSET(0x78)];
                }
                if (func_02064a9c(flagManager, triggerResult) != 0) {
                    RunDeferredTriggerActions_0206f81c(triggerResult);
                }
            }
            StopGesture_020531f0(gameObjectBytes);
            return;
        }
    }
}

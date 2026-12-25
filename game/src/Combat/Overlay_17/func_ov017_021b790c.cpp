#include <globaldefs.h>

#if defined(jpn)
#define SCENE_NODES_021b790c 0x4ec
#define SCENE_NODE_021b790c 0x93c
#define SCENE_ID_BASE_021b790c 0x4200
#define SCENE_ID_OFFSET_021b790c 0x12
#define SCENE_EVENT_FLAG_021b790c 0xc2
#define SCENE_COMBATANT_FLAGS_021b790c 0x180
#define SCENE_ZONE_LOCKS_021b790c 0x444
#define SCENE_ZONE_FLAG_021b790c 0x125
#define SCENE_COMBATANT_ID_021b790c 0x1a6
extern "C" char data_ov017_021d8358[];
extern "C" char data_ov017_021d8395[];
extern "C" char data_ov017_021d83c0[];
#else
#define SCENE_NODES_021b790c 0x6fc
#define SCENE_NODE_021b790c 0xb5c
#define SCENE_ID_BASE_021b790c 0x4400
#define SCENE_ID_OFFSET_021b790c 0xc2
#define SCENE_EVENT_FLAG_021b790c 0x2e2
#define SCENE_COMBATANT_FLAGS_021b790c 0x18c
#define SCENE_ZONE_LOCKS_021b790c 0x424
#define SCENE_ZONE_FLAG_021b790c 0x105
#define SCENE_COMBATANT_ID_021b790c 0x1b2
#endif
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "Filesystem/BackgroundLoader.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "Graphics/LightingManager.h"
#include "Resource/Brightness.h"
#include "Resource/GameStrings.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_020a1df8 func_020a3b70
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Queue_020469f8;
struct QueueNode_020469f8_2;
struct Queue_02038598_5;
struct Struct_02109bf4_3;
struct MusicManager_02109bf4_4;
struct Struct_02010604;
struct Struct_020a0810;
struct Struct_020a01ec;
struct Struct_0205859c;
struct Struct_020a27cc;
struct Struct_020a2800;
struct Struct_02070900_2;
struct Struct_02070900;
struct Struct_020707c8;

struct Struct_ov017_021b790c {
    char unknown_0_[0x8e14];
    signed char battleOutcome_8e14_;
};

struct Struct_ov017_021b790c_2 {
    void* pActorNoun_0_;
#if defined(jpn)
    char unknown_4_[0x868 - 0x4];
    int unknown_998_;
    char unknown_86c_[0x1789 - 0x86c];
    unsigned char unknown_195b_;
    char unknown_178a_[0x17e1 - 0x178a];
#else
    char unknown1_4_[0x998 - 0x4];
    int unknown_998_;
    char unknown_99c_[0x195b - 0x99c];
    unsigned char unknown_195b_;
    char unknown_195c_[0x19b1 - 0x195c];
#endif
    unsigned char unknown_19b1_;
    unsigned char hasTextSound_19b2_;
};

struct Struct_ov017_021b790c_3 {
    char unknown_0_[0xfc0];
    int unknown_fc0_;
};

struct Struct_ov017_021b790c_4 {
    unsigned char unknown_0_;
    unsigned char isFinished_1_;
    char unknown_2_[0x1c - 0x2];
    unsigned char battleSetup_1c_[0x24 - 0x1c];
    unsigned short battleId_24_;
    char unknown_26_[0x28 - 0x26];
    int scriptedBattleId_28_;
    char unknown_2c_[0x3e - 0x2c];
    unsigned short unknown_3e_;
    char unknown_40_[0x46 - 0x40];
    unsigned char ownerObjectIndex_46_;
    char unknown_47_;
    int unknown_48_;
    char unknown_4c_[0x6ac - 0x4c];
    void* pBattleScene_6ac_;
    Struct_ov017_021b790c* pBattle_6b0_;
    unsigned short state_6b4_;
    unsigned short battleFlags_6b6_;
    unsigned int unknown_6b8_;
    char unknown_6bc_[0x6c6 - 0x6bc];
    unsigned char unknown_6c6_;
    unsigned char unknown_6c7_;
    unsigned short unknown_6c8_;
};

struct Struct_ov017_021b790c_5 {
    char unknown_0_[0x68];
    char unknown_68_[0xb0 - 0x68];
};

struct Struct_ov017_021b790c_6 {
    char unknown_0_[0xf78];
    unsigned char memberObjectIndices_f78_[4];
    unsigned char memberCount_f7c_;
};

struct Struct_ov017_021b790c_7 {
    char unknown_0_[0xc];
    unsigned char unknown_c_0_ : 5;
    unsigned char cameraPreset_c_5_ : 2;
    unsigned char unknown_c_7_ : 1;
};

struct Struct_02064a08 {
    char unknown_0_[0x18];
    int scriptedBattleId_18_;
    char unknown_1c_[0x34 - 0x1c];
};

struct Struct_ov017_021b790c_8 {
    char unknown_0_[0xc];
};

struct Struct_01ff87a4_2 {
#if defined(jpn)
    char unknown_0_[0x97];
#else
    char unknown1_0_[0x9b];
#endif
    unsigned char unknown_9b_;
    void inline_ov017_021b790c(unsigned char arg0) { unknown_9b_ = arg0; }
};

static inline Struct_01ff87a4_2* inline_ov017_021b790c_2(GameResources* arg0) {
    return (Struct_01ff87a4_2*)arg0->unknown_ptr_array_371c[6];
}

extern char gMusicManager_02109bf4[];

extern "C" Struct_ov017_021b790c_3* func_0202ae18(void);
extern "C" Struct_ov017_021b790c_2* GetMessageWindow_020421a0(void);
extern "C" unsigned int* func_020d6c00(void);
extern "C" void func_020a1df8(int arg0);
extern "C" void ClearSubOverlayStack_020a1edc();
extern "C" void func_ov017_021b71d8(Struct_ov017_021b790c_4* arg0);
extern "C" void SetUpBattle_ov017_021b7284(Struct_ov017_021b790c_4* battleManager);
extern "C" int GetMusicState_0209ca68(char* manager);
extern "C" void func_ov017_021b621c(void* arg0, void* arg1, void* arg2);
extern "C" void PrependToQueue_020469f8(Queue_020469f8* queue, QueueNode_020469f8_2* node);
extern "C" void UpdateBattleScene_ov000_02160620(void* battleScene);
extern "C" int IsBattleSceneFinished_ov000_02161264(void* battleScene);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
extern "C" void func_02054248(void* arg0);
extern "C" unsigned char IsPartyWipedOut_02010750(char* gameState);
extern "C" void SetPartyWipedOut_0201075c(char* gameState, unsigned char isWipedOut);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char* battleSetup, unsigned char partyMemberIndex);
extern "C" void func_ov017_021aa4cc(void* arg0, int arg1);
extern "C" int GetBattleRecords_020ac4c0(void* records);
extern "C" void AddPartyWipeCount_020a0810(Struct_020a0810* records, unsigned int count);
extern "C" void func_020a01ec(Struct_020a01ec* arg0, unsigned int arg1);
extern "C" int SetBattleRecords_020ac494(void* records);
extern "C" unsigned char* GetZone3D_02012fe4(void);
extern "C" void SetZoneFlag_0201bf98(unsigned char* zone, int flagIndex, int isSet);
extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(void* battle, short* indices, int maxCount, int filterFlags);
extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4(void);
extern "C" void* func_0205ec34(void);
extern "C" int RunBattleLostTrigger_02064a24(void*, Struct_02064a08*);
extern "C" int func_02064a08(void*, Struct_02064a08*);
extern "C" void RunDeferredTriggerActions_0206f81c(void* triggerResult);
extern "C" int IsScriptedBattle_020a3694(int* battleSetup);
extern "C" void ReviveDeadPartyAtReturnZone_02010604(GameState* gameState, int isFromBattle, int isGoldHalved, int zoneId);
extern "C" void EndBattleMusic_0209c530(void* manager);
extern "C" int IsTypeInQueue_02046b60(Queue_02038598_5* queue, int type);
extern "C" void ResetMusic_0209c20c(Struct_02109bf4_3* manager);
extern "C" void StopMusic_0209c678(MusicManager_02109bf4_4* manager, int fadeDuration);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" void RevivePartyMember_02048150(GameObject* gameObject, int hp, int isPartyOrderRebuildAllowed);
extern "C" int SetMotion_02033b88(Struct_02010604* object, int motion);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void func_ov017_021cedf4(int arg0, int arg1, int arg2);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);
extern "C" void RebuildFieldPartyOrder_ov017_02191108(void* gameResources, int resumeFollowing, int updatePlayerControl, int clearFollowTrails, int recomputeCameraOffset);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" void UpdateZone_02015438(void* zone);
extern "C" Struct_0205859c* GetEffectManager_02057924(void);
extern "C" void func_0205859c(Struct_0205859c* arg0);
extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" void func_020a27cc(Struct_020a27cc* arg0);
extern "C" void SetDefaultFollowCameraView_020a2800(Struct_020a2800* camera);
extern "C" void func_020a2830(void* arg0);
void SetMainBrightness(GameResources* res, int level, int b);
extern "C" void ClearPartyBattleId_ov017_021c98f4(int battleId, int isForced);
extern "C" void TearDownBattle_ov017_021b6f9c(Struct_ov017_021b790c_4* battleManager);
extern "C" void* GetTimedMessageQueue_020d7a50(void);
extern "C" void ClearMessageParams_02046380(void* window);
extern "C" void __clear(void* arg0, int arg1);
extern "C" void InitMemberNoun_020e4c74(void* noun, GameObject* member);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern "C" void func_02046608(void* arg0, int arg1, char* arg2, char* arg3, int arg4, int arg5, unsigned char arg6);
extern "C" int abs(int arg0);
extern "C" void* GetColorFade_020704fc(void);
extern "C" void StartColorFadeToColor_02070900(Struct_02070900_2* colorFade, Struct_02070900* color, unsigned int frames);
extern "C" void UpdateColorFade_020707c8(Struct_020707c8* colorFade);
#if defined(jpn)
extern "C" void StartMessage_0204500c(void* window, char* text, int arg2);
#else
extern "C" void StartMessage_0204500c(void* window, char* text, int arg2, int arg3);
#endif
extern "C" void SetMessageWindowBottomLayout_02042b3c(void* messageWindow);
#if defined(jpn)
extern "C" void func_020d7e10(void* arg0, char* arg1, int arg2, int arg3, int arg4);
#else
extern "C" void func_020d7e10(void* arg0, char* arg1, int arg2, int arg3, int arg4, int arg5);
#endif
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
extern "C" void func_ov017_021cbf18(unsigned char arg0, unsigned short arg1);
extern "C" void CancelBattleJoin_ov017_021b86f8(Struct_ov017_021b790c_4* battleManager, int battleId, int isMessageShown, int isFieldMonsterKept);
extern "C" int RemoveDepartedPlayer_ov017_02195658(void* gameResources);
extern "C" void RemovePartyMemberFromBattle_020a367c(unsigned char* battleSetup, int partyMemberIndex);
extern "C" void func_02039758(void* arg0, int arg1);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void CloseMessageWindow_02043124(void* window);
extern "C" int GetOwnPartyLeaderObjectIndex_020100b0(GameState* gameState);
extern "C" void InitPartyMemberNoun_020e4bf4(void* noun, int partyMemberIndex);
extern "C" int GetPartyLeaderObjectIndex_02039888(void* object);

// USA: UpdateBattleManager_ov017_021b790c
extern "C" ARM void UpdateBattleManager_ov017_021b790c(Struct_ov017_021b790c_4* battleManager, Queue_02038598_5* queue) {
    GameState* gameState = GameState::GetInstance();
    char* gameResources = (char*)GetGameResources();
    GameObject* object = gameState->GetUnknownGameObject();
    Struct_ov017_021b790c_2* messageWindow = GetMessageWindow_020421a0();
    Struct_ov017_021b790c_3* wireless = func_0202ae18();
    unsigned int* globalFlags = func_020d6c00();

    if (!(battleManager->battleFlags_6b6_ & 0x100)) {
        func_020a1df8(0);
        ClearSubOverlayStack_020a1edc();
        battleManager->battleFlags_6b6_ |= 0x800;
        func_ov017_021b71d8(battleManager);
        SetUpBattle_ov017_021b7284(battleManager);
    }

    unsigned short state = battleManager->state_6b4_;
    if (state == 6) {
        if (GetMusicState_0209ca68(gMusicManager_02109bf4) != 2) {
            Queue_020469f8* queue = *(Queue_020469f8**)(gameResources + 0x3000 + SCENE_NODES_021b790c);
            QueueNode_020469f8_2* node = *(QueueNode_020469f8_2**)(gameResources + 0x3000 + SCENE_NODE_021b790c);
            func_ov017_021b621c(node, 0, 0);
            *(unsigned short*)((char*)node + 0xfe) = battleManager->scriptedBattleId_28_;
            PrependToQueue_020469f8(queue, node);
        }
        battleManager->state_6b4_ = 0;
    } else if (state == 0) {
        UpdateBattleScene_ov000_02160620(battleManager->pBattleScene_6ac_);
        if (IsBattleSceneFinished_ov000_02161264(battleManager->pBattleScene_6ac_) == 0) return;
        void* wireless = func_0202ae18();
        battleManager->battleFlags_6b6_ |= 0x1000;
        *(unsigned short*)(gameResources + SCENE_ID_BASE_021b790c + SCENE_ID_OFFSET_021b790c) = battleManager->battleId_24_;
        Struct_ov017_021b790c_6* party = (Struct_ov017_021b790c_6*)GetParty_02010828(gameState);
        GameState* memberBaseGameState = GameState::GetInstance();
        int i;
        for (i = 0; i < 4; i++) {
            GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(memberBaseGameState, i);
            if (partyMemberBase != NULL) {
                func_02054248(partyMemberBase);
            }
        }
        if (battleManager->pBattle_6b0_->battleOutcome_8e14_ == 2) {
            if (IsPartyWipedOut_02010750((char*)gameState) == 0) {
                SetPartyWipedOut_0201075c((char*)gameState, 1);
                for (i = 0; i < 4; i++) {
                    GameObject* partyMember = gameState->GetPartyMemberByIndex(i);
                    if (partyMember != NULL && !(**(int**)((char*)partyMember + 0x130) & 1) &&
                        IsPartyMemberInBattle_020a35e0(battleManager->battleSetup_1c_, i) == 0) {
                        SetPartyWipedOut_0201075c((char*)gameState, 0);
                    }
                }
            }
            if (IsPartyWipedOut_02010750((char*)gameState) == 0) {
                func_ov017_021aa4cc(gameResources, 1);
            }
        }
        int isPartyDead = 1;
        for (int i = 0; i < party->memberCount_f7c_; i++) {
            GameObject* partyMember = gameState->GetPartyMemberByIndex(party->memberObjectIndices_f78_[i]);
            if (partyMember != NULL && !(**(int**)((char*)partyMember + 0x130) & 1)) {
                isPartyDead = 0;
            }
        }
        if (isPartyDead) {
            Struct_ov017_021b790c_5 records;
            GetBattleRecords_020ac4c0(&records);
            AddPartyWipeCount_020a0810((Struct_020a0810*)&records, 1);
            func_020a01ec((Struct_020a01ec*)records.unknown_68_, 1);
            SetBattleRecords_020ac494(&records);
            SetZoneFlag_0201bf98(GetZone3D_02012fe4(), 3, 1);
        }
        short indices[4];
        int count = CollectPartyCombatantIndices_ov000_0215e9fc(battleManager->pBattle_6b0_, indices, 4, 0);
        for (int i = 0; i < count; i++) {
            GameObject* partyMember = gameState->GetPartyMemberByIndex(indices[i]);
            if (partyMember != NULL) {
                *((unsigned char*)partyMember + 0xc3) = 0x96;
            }
        }
        if (battleManager->scriptedBattleId_28_ >= 0 && IsLocalWirelessHostDisconnected_ov017_021959b4() == 0) {
            void* flagManager = func_0205ec34();
            Struct_02064a08 triggerResult;
            memset(&triggerResult, 0, sizeof(triggerResult));
            triggerResult.scriptedBattleId_18_ = battleManager->scriptedBattleId_28_;
            if (battleManager->pBattle_6b0_->battleOutcome_8e14_ == 2) {
                if (RunBattleLostTrigger_02064a24(flagManager, &triggerResult)) {
                    RunDeferredTriggerActions_0206f81c(&triggerResult);
                }
            } else {
                if (func_02064a08(flagManager, &triggerResult)) {
                    RunDeferredTriggerActions_0206f81c(&triggerResult);
                }
            }
        }
        if (IsPartyWipedOut_02010750((char*)gameState) != 0) {
            if (IsScriptedBattle_020a3694((int*)battleManager->battleSetup_1c_)) {
                ReviveDeadPartyAtReturnZone_02010604(gameState, 1, 1, battleManager->unknown_3e_);
                battleManager->battleFlags_6b6_ |= 0x2000;
            } else {
                ReviveDeadPartyAtReturnZone_02010604(gameState, 1, 1, 0);
                battleManager->battleFlags_6b6_ |= 0x2000;
            }
        }
        EndBattleMusic_0209c530(gMusicManager_02109bf4);
        if (battleManager->pBattle_6b0_->battleOutcome_8e14_ == 2 || IsTypeInQueue_02046b60(queue, 4) != 0) {
            ResetMusic_0209c20c((Struct_02109bf4_3*)gMusicManager_02109bf4);
        }
        if (IsTypeInQueue_02046b60(queue, 4) != 0) {
            battleManager->battleFlags_6b6_ &= ~0x1000;
            inline_ov017_021b790c_2((GameResources*)gameResources)->inline_ov017_021b790c(1);
            StopMusic_0209c678((MusicManager_02109bf4_4*)gMusicManager_02109bf4, 0);
            if (isPartyDead && battleManager->scriptedBattleId_28_ >= 0 && IsLocalWirelessGuest_0202c540(wireless) != 0) {
                GameObject* protagonist = gameState->GetProtagonist();
                if (protagonist != NULL && (**(int**)((char*)protagonist + 0x130) & 1)) {
                    RevivePartyMember_02048150(protagonist, 0, 1);
                    *(unsigned short*)(*(char**)((char*)protagonist + 0x130) + 4) = 1;
                    *(unsigned int*)((char*)protagonist + SCENE_COMBATANT_FLAGS_021b790c) &= ~1;
                    SetMotion_02033b88((Struct_02010604*)protagonist, 0);
                }
                unsigned char memberIndex = GetProtagonistObjectIndex_020100a8(gameState);
                func_ov017_021cedf4(memberIndex, 1, 0);
                QueuePartyMemberStatusPacket_ov017_021c9e00(memberIndex, 0, 0, 1);
            }
        }
        RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, 1, 1, 1);
        if (object != NULL) {
            EnablePlayerControl_020397c0(object);
        }
        unsigned char* zone = GetZone3D_02012fe4();
        if (battleManager->battleFlags_6b6_ & 0x400) {
            BackgroundLoader* loader = BackgroundLoader::GetInstance();
            ((Zone3D*)zone)->SwitchZone(*(unsigned short*)zone, 0);
            while (*(int*)(zone + SCENE_ZONE_LOCKS_021b790c) != 0) {
                loader->RemoveAllLocks();
                UpdateZone_02015438(zone);
            }
        }
        func_0205859c(GetEffectManager_02057924());
        zone[SCENE_ZONE_FLAG_021b790c] &= ~1;
        int followCamera = GetFollowCamera_020100f8((char*)gameState);
        switch ((*(Struct_ov017_021b790c_7**)(zone + 8))->cameraPreset_c_5_) {
        case 0:
            func_020a27cc((Struct_020a27cc*)followCamera);
            break;
        case 1:
            SetDefaultFollowCameraView_020a2800((Struct_020a2800*)followCamera);
            break;
        case 2:
            func_020a2830((void*)followCamera);
            break;
        default:
            SetDefaultFollowCameraView_020a2800((Struct_020a2800*)followCamera);
            break;
        }
        char* lightingManager = (char*)LightingManager::GetInstance();
        *(float*)(lightingManager + 0x94) = gameState->GetDayTimer();
        *(int*)(lightingManager + 0x98) = gameState->GetTimeOfDay();
        ((LightingManager*)lightingManager)->RecomputeAdvancedLighting();
        ((LightingManager*)lightingManager)->SubmitToRenderConfig();
        battleManager->state_6b4_ = 5;
    } else if (state == 5) {
        if (battleManager->battleFlags_6b6_ & 0x1000) {
            if (IsTypeInQueue_02046b60(*(Queue_02038598_5**)(gameResources + 0x3000 + SCENE_NODES_021b790c), 3) == 0) {
                SetMainBrightness((GameResources*)gameResources, 0, 0x1e);
            }
        }
        ClearPartyBattleId_ov017_021c98f4(*(unsigned short*)((char*)gameState->GetUnknownGameObject() + SCENE_COMBATANT_ID_021b790c), 0);
        TearDownBattle_ov017_021b6f9c(battleManager);
        battleManager->isFinished_1_ = 1;
    } else if (state == 2) {
        unsigned short var31 = battleManager->unknown_6b8_;
        if (battleManager->unknown_6b8_ < 500) {
            battleManager->unknown_6b8_ += gameState->GetEffectiveDeltaTime();
        }
        if (var31 < 500 && battleManager->unknown_6b8_ >= 500) {
            GameObject* object = gameState->GetUnknownGameObject();
            void* timedMessageQueue = GetTimedMessageQueue_020d7a50();
#if defined(jpn)
            char var34[0x64];
            __clear(var34, sizeof(var34));
            if (object != NULL) {
                sprintf(var34, data_ov017_021d8358, *(char**)((char*)object + 0x134));
            }
#else
            ClearMessageParams_02046380(messageWindow);
            char text[0x64];
            char format[0x64];
            __clear(text, sizeof(text));
            __clear(format, sizeof(format));
            if (object != NULL) {
                Struct_ov017_021b790c_8 noun;
                InitMemberNoun_020e4c74(&noun, gameState->GetUnknownGameObject());
                messageWindow->pActorNoun_0_ = &noun;
                sprintf(format, (const char*)((int)GetGameString((eGameString)(0x20))));
                func_02046608(messageWindow, 0xc, format, text, 0xe3, 0, 1);
            }
#endif
            if (abs(GetBrightness((GameResources*)gameResources, false)) == 0x10) {
                void* colorFade = GetColorFade_020704fc();
                Struct_ov017_021b790c_8 color;
                __clear(&color, sizeof(color));
                SetMainBrightness((GameResources*)gameResources, 0, 1);
                StartColorFadeToColor_02070900((Struct_02070900_2*)colorFade, (Struct_02070900*)&color, 0);
                UpdateColorFade_020707c8((Struct_020707c8*)colorFade);
#if defined(jpn)
                StartMessage_0204500c(messageWindow, var34, 0);
#else
                StartMessage_0204500c(messageWindow, text, 0, 0xe3);
#endif
                messageWindow->unknown_998_ = 1;
                SetMessageWindowBottomLayout_02042b3c(messageWindow);
            } else {
#if defined(jpn)
                func_020d7e10(timedMessageQueue, var34, 0, 0, 1);
#else
                func_020d7e10(timedMessageQueue, text, 0, 0, 1, 1);
#endif
            }
            if (IsScriptedBattle_020a3694((int*)battleManager->battleSetup_1c_)) {
                SetGlobalFlags_020466e4(globalFlags, 0x200);
            }
        }
        if (battleManager->unknown_6c7_ == 0) {
            func_ov017_021cbf18(0, battleManager->battleId_24_);
            battleManager->unknown_6c7_ = 1;
            battleManager->unknown_6c8_ = 0;
        } else if (battleManager->unknown_6c7_ != 0 && wireless->unknown_fc0_ == 0) {
            battleManager->unknown_6c8_ += gameState->GetEffectiveDeltaTime();
            if (battleManager->unknown_6c8_ > 3000) {
                if (battleManager->unknown_6c7_ == 1) {
                    CancelBattleJoin_ov017_021b86f8(battleManager, battleManager->battleId_24_, 1, 0);
                }
                if (battleManager->unknown_6c7_ == 2) {
                    battleManager->unknown_6c7_ = 0;
                }
            }
        }
        int departedPlayerIndex = RemoveDepartedPlayer_ov017_02195658(gameResources);
        if (departedPlayerIndex >= 0) {
            RemovePartyMemberFromBattle_020a367c(battleManager->battleSetup_1c_, (unsigned char)departedPlayerIndex);
        }
        if (*(unsigned char*)(gameResources + 0x4000 + SCENE_EVENT_FLAG_021b790c) != 0) {
            CancelBattleJoin_ov017_021b86f8(battleManager, battleManager->battleId_24_, 0, 0);
            func_02039758(object, 0);
            TearDownBattle_ov017_021b6f9c(battleManager);
            battleManager->isFinished_1_ = 1;
        }
    } else if (state == 3) {
        if (messageWindow->unknown_998_ == 0) return;
        EnablePlayerControl_020397c0(object);
        func_02039758(object, 0);
        TearDownBattle_ov017_021b6f9c(battleManager);
        battleManager->isFinished_1_ = 1;
    } else if (state == 1) {
        if (*(unsigned char*)(gameResources + 0x4000 + SCENE_EVENT_FLAG_021b790c) != 0) {
            TearDownBattle_ov017_021b6f9c(battleManager);
            battleManager->isFinished_1_ = 1;
        }
        int departedPlayerIndex = RemoveDepartedPlayer_ov017_02195658(gameResources);
        if (departedPlayerIndex >= 0) {
            RemovePartyMemberFromBattle_020a367c(battleManager->battleSetup_1c_, (unsigned char)departedPlayerIndex);
        }
    } else if (state == 4) {
        if (battleManager->unknown_6c6_ != 0) {
            Struct_ov017_021b790c_2* messageWindow = GetMessageWindow_020421a0();
            ResetMessageWindow_02043204((char*)messageWindow);
            CloseMessageWindow_02043124(messageWindow);
            unsigned char ownerObjectIndex;
            unsigned char var44;
            var44 = battleManager->unknown_48_;
            ownerObjectIndex = battleManager->ownerObjectIndex_46_;
#if defined(jpn)
            char var45[0x64];
            __clear(var45, sizeof(var45));
            if (var44 != 0) {
                GameObject* var46 = GetPartyMemberBaseByIndex_0200ff1c(gameState, GetOwnPartyLeaderObjectIndex_020100b0(gameState));
                if (var46 != NULL) {
                    sprintf(var45, data_ov017_021d8395, *(char**)((char*)var46 + 0x134));
                }
            } else {
                GameObject* var47 = gameState->GetPartyMemberByIndex(ownerObjectIndex);
                if (var47 != NULL) {
                    GameObject* var48 = gameState->GetPartyMemberByIndex(GetPartyLeaderObjectIndex_02039888(var47));
                    if (var48 != NULL) {
                        sprintf(var45, data_ov017_021d83c0, *(char**)((char*)var48 + 0x134));
                    }
                }
            }
            StartMessage_0204500c(messageWindow, var45, 0);
#else
            char text[0x100];
            Struct_ov017_021b790c_8 noun;
            __clear(text, sizeof(text));
            if (var44 != 0) {
                if (GetPartyMemberBaseByIndex_0200ff1c(gameState, GetOwnPartyLeaderObjectIndex_020100b0(gameState)) != NULL) {
                    InitPartyMemberNoun_020e4bf4(&noun, GetOwnPartyLeaderObjectIndex_020100b0(gameState));
                    messageWindow->pActorNoun_0_ = &noun;
                    sprintf(text, (const char*)((int)GetGameString((eGameString)(0x21))));
                }
            } else {
                GameObject* owner = gameState->GetPartyMemberByIndex(ownerObjectIndex);
                if (owner != NULL) {
                    GameObject* leader = gameState->GetPartyMemberByIndex(GetPartyLeaderObjectIndex_02039888(owner));
                    if (leader != NULL) {
                        InitPartyMemberNoun_020e4bf4(&noun, leader->obj3D_.unknown_4_);
                        messageWindow->pActorNoun_0_ = &noun;
                        sprintf(text, (const char*)((int)GetGameString((eGameString)(0x22))));
                    }
                }
            }
            StartMessage_0204500c(messageWindow, text, 0, 0xe3);
            SetMessageWindowBottomLayout_02042b3c(messageWindow);
#endif
            messageWindow->unknown_998_ = 1;
            messageWindow->hasTextSound_19b2_ = 1;
            messageWindow->unknown_19b1_ = 0;
            messageWindow->unknown_195b_ |= 2;
            battleManager->unknown_6c6_ = 0;
        }
        battleManager->unknown_6b8_ += gameState->GetEffectiveDeltaTime();
        if (battleManager->unknown_6b8_ > 1000) {
            ResetMessageWindow_02043204((char*)messageWindow);
            CloseMessageWindow_02043124(messageWindow);
            battleManager->state_6b4_ = 6;
        }
    }
}

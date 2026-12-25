#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "NitroSDK/Matrix.h"
#include <globaldefs.h>
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_ov003_02154af4_3 {
#if defined(jpn)
    char unknown_0_[0x28c];
    unsigned int flags_464_;
    char unknown_290_[0x2cb - 0x290];
#else
    char unknown1_0_[0x464];
    unsigned int flags_464_;
    char unknown_468_[0x4a3 - 0x468];
#endif
    unsigned char state_4a3_;
    unsigned char step_4a4_;
#if defined(jpn)
    char unknown_2cd_[0x2d8 - 0x2cd];
#else
    char unknown_4a5_[0x4b0 - 0x4a5];
#endif
    int isJoinAccepted_4b0_;
};

struct Struct_ov000_0215b278 {
    char unknown_0_[9];
    unsigned char unknown_9_;
#if defined(jpn)
    char unknown_a_[0xc9 - 0xa];
#else
    char unknown1_a_[0xcd - 0xa];
#endif
    unsigned char objectIndex_cd_;
    unsigned char gender_ce_;
    unsigned char unknown_cf_;
};

struct Struct_0209a678_2 {
    char unknown_0_[0x14];
    unsigned char unknown_14_0_ : 1;
};

struct Struct_020bc1ec {
    char unknown_0_[8];
    int unknown_8_;
};

struct Struct_01ff91ac_30;
extern "C" Struct_020bc1ec *GetZone3D_02012fe4();
extern "C" void SetLoadingIndicator_020daf9c(int, int, int, int);
void SetAndLockBrightness(GameResources*, int, int);
int IsBrightnessTransitionActive(GameResources*);
extern "C" GameObject *GetPartyMemberBaseByIndex_0200ff1c(GameState *, int);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState *);
struct Struct_02033834;
extern "C" void SetFacingInstantly_02033874(Struct_02033834*, int);
extern "C" void ResetPlayerJoinTask_ov017_021af59c(Struct_ov000_0215b278 *);
struct Queue_020469f8;
struct QueueNode_020469f8_2;
extern "C" void PrependToQueue_020469f8(Queue_020469f8*, QueueNode_020469f8_2*);
struct Struct_ov003_021638e4_2;
extern "C" void func_ov017_021b11b0(Struct_ov003_021638e4_2*);
extern "C" int *func_0202ae18();
extern "C" int IsLocalWirelessOn_0202b7d8(int *);
extern "C" void SendNotice_ov017_021d1810(int, int, signed char);
extern "C" void *GetNoticeQueue_020936f8();
extern "C" void QueueNotice_02094030(void *, int, int, int);
extern "C" unsigned int *func_020d6c00();
struct GlobalFlags_02038598_4;
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4*, unsigned int);
extern "C" int GetOwnPartyLeaderObjectIndex_020100b0(GameState *);
struct Struct_02052e2c;
extern "C" Struct_0209a678_2 * GetAppearance_02052e2c(Struct_02052e2c*);
extern "C" void func_ov017_021bbae4(Struct_ov000_0215b278 *, int, int);
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2*, QueueNode_0201bdac*);
struct Queue_02038598_5;
extern "C" int IsTypeInQueue_02046b60(Queue_02038598_5*, int);
struct GameResources;
void SetBrightness(GameResources*, int, int);
extern "C" void QueueZoneReload_ov017_0219bd1c(int, int, int, int);
extern "C" int *GetZoneEntry_0200fd0c(GameState *);
extern "C" char *GetMessageWindow_020421a0();
extern "C" void ResetMessageWindow_02043204(char *);
extern "C" void CloseMessageWindow_02043124(char *);
extern "C" unsigned char *func_02053c6c(unsigned char *);
extern "C" void func_02086380(unsigned char *);
struct Struct_ov003_021638e4;
extern "C" void func_ov017_021b6b8c(Struct_ov003_021638e4*);
extern "C" void __clear(void *, int);

#if defined(jpn)
#define RES_LIST_021638e4 0x4ec
#define RES_NODE_A_021638e4 0x910
#define RES_NODE_B_021638e4 0x914
#define RES_NODE_C_021638e4 0x524
#define RES_STATE_021638e4 0x8e0
#else
#define RES_LIST_021638e4 0x6fc
#define RES_NODE_A_021638e4 0xb30
#define RES_NODE_B_021638e4 0xb34
#define RES_NODE_C_021638e4 0x734
#define RES_STATE_021638e4 0xb00
#endif

// USA: UpdateRapportalTravel_ov003_021638e4
extern "C" ARM void UpdateRapportalTravel_ov003_021638e4(Struct_ov003_02154af4_3 *pattyMenu) {
    char *gameResources;
    GameState *gameState;
    unsigned char *party;
    void *taskQueue;
    BackgroundLoader *backgroundLoader;
    gameResources    = (char *) GetGameResources();
    taskQueue   = *(void **) (gameResources + 0x3000 + RES_LIST_021638e4);
    gameState     = GameState::GetInstance();
    backgroundLoader = BackgroundLoader::GetInstance();
    party     = (unsigned char *)GetParty_02010828(gameState);
    GetZone3D_02012fe4();
    unsigned char step = pattyMenu->step_4a4_;

    if (step == 0) {
        if (!(pattyMenu->flags_464_ & 0x40) || pattyMenu->isJoinAccepted_4b0_ != 0) {
            SetLoadingIndicator_020daf9c(1, 0, 1, 0);
            SetAndLockBrightness((GameResources*)gameResources, 0x10, 0xf);
            pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
        }
    } else if (step == 1) {
        if (IsBrightnessTransitionActive((GameResources*)gameResources) == 0) {
            for (int i = 0; i < party[0xf7c]; i++) {
                GameObject *partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, (party + i)[0xf78]);
                if (partyMember != 0) {
                    partyMember->obj3D_.MakeHidden();
                }
            }
            pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
        }
    } else if (step == 2) {
        if (IsBrightnessTransitionActive((GameResources*)gameResources) == 0 && backgroundLoader->GetNumQueuedTasks() <= 0) {
            if (pattyMenu->flags_464_ & 0x40) {
                GameObject *protagonist = GetPartyMemberBaseByIndex_0200ff1c(gameState, GetProtagonistObjectIndex_020100a8(gameState));
                if (protagonist != 0) {
                    Vector3i *position = &protagonist->obj3D_.position_;
                    position->x        = 0x5800;
                    position->y        = 0x199;
                    position->z        = -0x785;
                    SetFacingInstantly_02033874((Struct_02033834*)protagonist, 0);
                }
                Struct_ov000_0215b278 *joinTask = *(Struct_ov000_0215b278 **) (gameResources + 0x3000 + RES_NODE_A_021638e4);
                ResetPlayerJoinTask_ov017_021af59c(joinTask);
                joinTask->unknown_9_ = 2;
                PrependToQueue_020469f8((Queue_020469f8*)taskQueue, (QueueNode_020469f8_2*)joinTask);
            } else {
                Struct_ov000_0215b278 *leaveTask = *(Struct_ov000_0215b278 **) (gameResources + 0x3000 + RES_NODE_B_021638e4);
                func_ov017_021b11b0((Struct_ov003_021638e4_2*)leaveTask);
                PrependToQueue_020469f8((Queue_020469f8*)taskQueue, (QueueNode_020469f8_2*)leaveTask);
            }
            pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
        }
    } else if (step == 3) {
        if (pattyMenu->flags_464_ & 0x40) {
            Vector3i var12[4];
            for (int i = 0; i < 4; i++) {
                GameObject *partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, (party + i)[0xf78]);
                if (partyMember != 0) {
                    var12[i] = partyMember->obj3D_.position_;
                    partyMember->obj3D_.MakeVisible();
                }
            }
            if (IsLocalWirelessOn_0202b7d8(func_0202ae18()) != 0) {
                SendNotice_ov017_021d1810(0, -1, (signed char) GetProtagonistObjectIndex_020100a8(gameState));
                QueueNotice_02094030(GetNoticeQueue_020936f8(), 1, -1, 0);
            }
        } else {
            if (BackgroundLoader::GetInstance()->GetNumQueuedTasks() > 0) {
                return;
            }
            Vector3i firstMemberPosition;
            __clear(&firstMemberPosition, 12);
            GameObject *firstPartyMember = gameState->GetPartyMemberByIndex(0);
            if (firstPartyMember != 0) {
                firstMemberPosition = *(Vector3i *) ((char *) firstPartyMember + 0x44);
            }
            for (int i = 0; i < 4; i++) {
                GameObject *partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, i);
                if (partyMember != 0) {
                    partyMember->obj3D_.MakeVisible();
                    partyMember->obj3D_.position_ = firstMemberPosition;
                }
            }
        }
        pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
    } else if (step == 4) {
        if (IsBrightnessTransitionActive((GameResources*)gameResources) == 0) {
            ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)func_020d6c00(), 0x80000);
            Struct_020bc1ec *zone   = GetZone3D_02012fe4();
            Struct_ov000_0215b278 *eventTask     = *(Struct_ov000_0215b278 **) (gameResources + 0x3000 + RES_NODE_C_021638e4);
            Struct_0209a678_2 *leaderAppearance = GetAppearance_02052e2c((Struct_02052e2c*)(gameState->GetGameObjectByIndex(GetOwnPartyLeaderObjectIndex_020100b0(gameState))));
            func_ov017_021bbae4(eventTask, zone->unknown_8_, 2);
            eventTask->objectIndex_cd_ = GetOwnPartyLeaderObjectIndex_020100b0(gameState);
            eventTask->gender_ce_ = leaderAppearance->unknown_14_0_;
            if (pattyMenu->flags_464_ & 0x40) {
                pattyMenu->flags_464_ &= ~0x40;
                if (IsLocalWirelessOn_0202b7d8(func_0202ae18()) != 0) {
                    eventTask->unknown_cf_ = 2;
                    AppendToQueue_020469b4((Queue_0201bdac_2*)taskQueue, (QueueNode_0201bdac*)eventTask);
                }
                if (IsTypeInQueue_02046b60((Queue_02038598_5*)taskQueue, 3) == 0) {
                    SetBrightness((GameResources*)gameResources, 0, 8);
                }
            } else {
                eventTask->unknown_cf_ = 3;
                PrependToQueue_020469f8((Queue_020469f8*)taskQueue, (QueueNode_020469f8_2*)eventTask);
                QueueZoneReload_ov017_0219bd1c(1, 0, 0, 1);
                int *zoneEntry                         = GetZoneEntry_0200fd0c(gameState);
                zoneEntry[4]                           = 0x48cc;
                zoneEntry[5]                           = 0x199;
                zoneEntry[6]                           = -0x733;
                *(short *) ((char *) zoneEntry + 0x1c) = 0;
                *((unsigned char *) zoneEntry + 0x6e)  = 0x40;
                *((unsigned char *) zoneEntry + 0xa)   = 0;
            }
            char *messageWindow = GetMessageWindow_020421a0();
            ResetMessageWindow_02043204(messageWindow);
            CloseMessageWindow_02043124(messageWindow);
            pattyMenu->state_4a3_  = 0x10;
            pattyMenu->step_4a4_ = 0;
            for (signed char i = 0; i < 4; i++) {
                GameObject *partyMember = gameState->GetPartyMemberByIndex(i);
                if (partyMember != 0) {
                    unsigned char *appearance = func_02053c6c((unsigned char *) partyMember);
                    if (appearance != 0) {
                        func_02086380(appearance);
                    }
                }
            }
            func_ov017_021b6b8c((Struct_ov003_021638e4*)(*(void **) (gameResources + 0x3000 + RES_STATE_021638e4)));
        }
    }
}

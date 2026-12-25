#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Combat/EntryGetterTypes.h"
#include "Resource/GameResources.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
enum { Enum_ov003_0215d4fc_0 = 0x18, Enum_ov003_0215d4fc_0_2 = -0x130, Enum_ov003_0215d4fc_1808 = 0x500 };
#else
enum { Enum_ov003_0215d4fc_0 = 0, Enum_ov003_0215d4fc_0_2 = 0, Enum_ov003_0215d4fc_1808 = 0x710 };
#endif

struct Struct_ov003_02154af4_3 {
    char unknown_0_[0x64];
    char unknown_64_[0x98 - 0x64 + Enum_ov003_0215d4fc_0];
    char unknown_98_[0x3b8 - 0x98];
    unsigned char step_3b8_;
    char unknown_3b9_[2];
    unsigned char goldMode_3bb_;
    unsigned char state_3bc_;
    char unknown_3bd_[0x3c4 - 0x3bd];
    unsigned char unknown_3c4_[4];
    char unknown_3c8_[4];
    unsigned int totalPrice_3cc_;
    char unknown_3d0_[0x3d8 - 0x3d0];
    float morningToDay_3d8_;
    char unknown_3dc_[4];
    float eveningToNight_3e0_;
    char unknown_3e4_[4];
    int jingleWaitTicks_3e8_;
    unsigned char isFontLoading_3ec_;
    unsigned char fontLoadStep_3ed_;
    char unknown_3ee_[2];
    unsigned char isQuestersRest_3f0_;
    unsigned char isReturningToReception_3f1_;
    char isFree_3f2_;
    unsigned char isUnattended_3f3_;
    unsigned char isHostDisconnected_3f4_;
    unsigned char isSleeping_3f5_;
    char unknown_3f6_[2];
    int angle_3f8_;
};

struct Struct_ov003_0215d150_2 {
    char unknown_0_[0x998 + Enum_ov003_0215d4fc_0_2];
    int isOpen_998_;
};

struct Struct_ov003_0215d4fc {
    char unknown_0_[0x12c];
    int npcId_12c_;
};

extern int gMusicManager_02109bf4;
extern int gSoundEffectManager_02108760;

extern "C" int *func_0202ae18();
extern "C" void * GetResources_0200fb8c(int*);
extern "C" Struct_ov003_0215d150_2 *GetMessageWindow_020421a0();
extern "C" void *GetNPCManager_0203cf4c();
extern "C" unsigned char *GetWirelessLockTable_020e2ff8();
extern "C" int IsNotLocalWirelessGuest_0202c508(int *);
extern "C" void ResetMessageWindow_02043204(char*);
struct Struct_0201099c_3;
extern "C" void StartInnMessage_ov003_0215cab0(Struct_ov003_02154af4_3 *, void *);
extern "C" void *FindNPCById_0203df78(void *, int);
struct TextWindowManager_0205d6a0;
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0*, int);
struct MusicManager_02109bf4_4;
extern "C" void StopMusic_0209c678(MusicManager_02109bf4_4*, int);
struct GameResources;
void SetBrightness(GameResources*, int, int);
extern "C" void SetSoundEffectVolume_0205e944(void *, int);
int IsBrightnessTransitionActive(GameResources*);
struct Struct_02109bf4_3;
extern "C" void ResetMusic_0209c20c(Struct_02109bf4_3*);
extern "C" void PlayJingle_0209c6d8(void*, int);
extern "C" void QueueWirelessLockRequest_020e3368(unsigned char *, unsigned char);
struct WirelessLockTable_0208ab34;
extern "C" int GetWirelessLockStatus_020e34bc(WirelessLockTable_0208ab34*, int);
extern "C" char *GetGameObjectByIndex_0200ff94(GameState *, int);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int, int, int, int);
extern "C" void ReleaseWirelessLock_020e3428(void *, int);
struct WirelessLock_0208ab34_2;
extern "C" void func_020e3468(WirelessLock_0208ab34_2*, int);
extern "C" void ReloadFieldObjects_ov017_021a2fa0(void *);
extern "C" void GetZone3D_02012fe4();
extern "C" void QueueZoneReload_ov017_0219bd1c(int, int, int, int);
extern "C" void func_ov017_021921fc(void *, int, int);
extern "C" int IsJinglePlaying_0209ca2c(void *);
extern "C" void StopJingle_0209c7fc(void *);
struct NPC_0203e2c4_2;
extern "C" void SetNPCFacingInstantly_02040b2c(NPC_0203e2c4_2*, int);
struct Struct_02046574_2;
extern "C" void SetMessageString_02046574(Struct_02046574_2*, int, char*);

// USA: UpdateInnSleep_ov003_0215d4fc
extern "C" ARM void UpdateInnSleep_ov003_0215d4fc(Struct_ov003_02154af4_3 *inn) {
    GameState *gameState    = GameState::GetInstance();
    void *resources        = GetResources_0200fb8c((int*)gameState);
    Struct_ov003_0215d150_2 *messageWindow         = GetMessageWindow_020421a0();
    int *wireless           = func_0202ae18();
    void *npcManager          = GetNPCManager_0203cf4c();
    GameObject *currentLeader    = gameState->GetUnknownGameObject();
    unsigned char *lockTable = GetWirelessLockTable_020e2ff8();
    unsigned char step;
    int i;
    int isHost;
    isHost = 0;
    if (IsNotLocalWirelessGuest_0202c508(wireless) != 0) {
        if (*(short *) ((char *) gameState->GetUnknownGameObject() + 4) == 0) {
            isHost = 1;
        }
    }
    step = inn->step_3b8_;

    if (step == 0) {
        if (inn->isUnattended_3f3_ != 0) {
            ResetMessageWindow_02043204((char*)messageWindow);
            inn->step_3b8_ = inn->step_3b8_ + 1;
            return;
        }
        int stringId = 0x3f2;
        if (inn->totalPrice_3cc_ > *(unsigned int *) ((unsigned char *)GetParty_02010828(gameState) + 0xf6c)) {
            stringId = 0x3fc;
            if (inn->isQuestersRest_3f0_ != 0) {
                if (isHost != 0) {
                    stringId        = 0x6c;
                    inn->isReturningToReception_3f1_ = 1;
                } else {
                    stringId = 0x72;
                }
            }
            StartInnMessage_ov003_0215cab0(inn, ((void*)((StringList*)((Struct_0201099c_3*)inn->unknown_64_))->GetString(stringId)));
            inn->step_3b8_ = 8;
            return;
        }
        if (inn->isQuestersRest_3f0_ != 0) {
            stringId = 0x6a;
        }
        StartInnMessage_ov003_0215cab0(inn, ((void*)((StringList*)((Struct_0201099c_3*)inn->unknown_64_))->GetString(stringId)));
        inn->goldMode_3bb_ = 2;
        void *npc = FindNPCById_0203df78(npcManager, (*(Struct_ov003_0215d4fc **) ((char *) GetGameResources() + 0x3000 + Enum_ov003_0215d4fc_1808))->npcId_12c_);
        if (npc != 0) {
            inn->angle_3f8_ = GetNPCFacing_02040a20((NPC_0203dce4*)npc);
        }
        inn->step_3b8_ = inn->step_3b8_ + 1;
    }
    if (step == 1) {
        if (messageWindow->isOpen_998_ != 0) {
            return;
        }
        CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)inn->unknown_98_, 0);
        StopMusic_0209c678((MusicManager_02109bf4_4*)&gMusicManager_02109bf4, 0x10);
        SetBrightness((GameResources*)resources, -16, 0x3c);
        SetSoundEffectVolume_0205e944(&gSoundEffectManager_02108760, 0);
        inn->isSleeping_3f5_  = 1;
        inn->step_3b8_ = inn->step_3b8_ + 1;
    }
    if (step == 2) {
        if (IsBrightnessTransitionActive((GameResources*)resources) != 0) {
            return;
        }
        ResetMusic_0209c20c((Struct_02109bf4_3*)&gMusicManager_02109bf4);
        PlayJingle_0209c6d8(&gMusicManager_02109bf4, 0x37);
        inn->jingleWaitTicks_3e8_  = 0xb4;
        inn->step_3b8_ = inn->step_3b8_ + 1;
    }
    if (step == 3) {
        QueueWirelessLockRequest_020e3368(lockTable, 1);
        inn->step_3b8_ = inn->step_3b8_ + 1;
    }
    if (step == 4) {
        int lockStatus = GetWirelessLockStatus_020e34bc((WirelessLockTable_0208ab34*)lockTable, 1);
        if (lockStatus == 1 || inn->isHostDisconnected_3f4_ != 0) {
            unsigned char *party              = (unsigned char *)GetParty_02010828(gameState);
            *(unsigned int *) (party + 0xf6c) = *(unsigned int *) (party + 0xf6c) - inn->totalPrice_3cc_;
            for (i = 0; i < 4; i++) {
                if (inn->unknown_3c4_[i] != 0xff) {
                    char *gameObject                                          = GetGameObjectByIndex_0200ff94(gameState, inn->unknown_3c4_[i]);
                    *(unsigned short *) (*(char **) (gameObject + 0x130) + 4) = *(unsigned short *) (*(char **) (gameObject + 0x134) + 0x30);
                    *(unsigned short *) (*(char **) (gameObject + 0x130) + 6) = *(unsigned short *) (*(char **) (gameObject + 0x134) + 0x32);
                    QueuePartyMemberStatusPacket_ov017_021c9e00(inn->unknown_3c4_[i], 0, 0, 1);
                }
            }
            if (IsNotLocalWirelessGuest_0202c508(wireless) != 0) {
                switch (inn->state_3bc_) {
                    case 2: gameState->SetDayTimer(inn->morningToDay_3d8_); break;
                    case 3: gameState->SetDayTimer(inn->eveningToNight_3e0_); break;
                }
            }
            ReleaseWirelessLock_020e3428(lockTable, 1);
            inn->step_3b8_ = inn->step_3b8_ + 1;
        } else if ((unsigned int) (lockStatus - 3) <= 2) {
            func_020e3468((WirelessLock_0208ab34_2*)lockTable, 1);
            inn->step_3b8_ = 3;
        }
    }
    if (step == 5) {
        if (BackgroundLoader::GetInstance()->GetNumQueuedTasks() <= 0) {
            ReloadFieldObjects_ov017_021a2fa0((void *) GetGameResources());
            GetZone3D_02012fe4();
            QueueZoneReload_ov017_0219bd1c(1, 0, 0, 0);
            func_ov017_021921fc((char *) currentLeader + 0x44, *(short *) ((char *) currentLeader + 0xae), 1);
            inn->step_3b8_ = inn->step_3b8_ + 1;
        }
    }
    if (step == 6) {
        if (IsJinglePlaying_0209ca2c(&gMusicManager_02109bf4) != 0) {
            return;
        }
        StopJingle_0209c7fc(&gMusicManager_02109bf4);
        SetBrightness((GameResources*)resources, 0, 0x3c);
        SetSoundEffectVolume_0205e944(&gSoundEffectManager_02108760, 0x7f);
        inn->isFontLoading_3ec_ = 1;
        inn->fontLoadStep_3ed_ = 0;
        void *npc = FindNPCById_0203df78(npcManager, (*(Struct_ov003_0215d4fc **) ((char *) GetGameResources() + 0x3000 + Enum_ov003_0215d4fc_1808))->npcId_12c_);
        if (npc != 0) {
            SetNPCFacingInstantly_02040b2c((NPC_0203e2c4_2*)npc, inn->angle_3f8_);
        }
        inn->step_3b8_ = inn->step_3b8_ + 1;
    } else if (inn->step_3b8_ == 7) {
        if (inn->isFontLoading_3ec_ != 0) {
            return;
        }
        if (IsBrightnessTransitionActive((GameResources*)resources) != 0) {
            return;
        }
        inn->isSleeping_3f5_ = 0;
        if (inn->isHostDisconnected_3f4_ != 0) {
            return;
        }
        if (inn->isUnattended_3f3_ != 0) {
            inn->step_3b8_ = inn->step_3b8_ + 1;
            return;
        }
        messageWindow->isOpen_998_ = 1;
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, (char*)(*(void **) ((char *) gameState->GetUnknownGameObject() + 0x134)));
        int stringId = 0x3f3;
        if (inn->isQuestersRest_3f0_ != 0) {
            if (isHost == 0) {
                stringId = 0x71;
            } else if (inn->state_3bc_ == 2) {
                stringId = 0x6b;
            } else {
                stringId = 0x6d;
            }
        }
        StartInnMessage_ov003_0215cab0(inn, ((void*)((StringList*)((Struct_0201099c_3*)inn->unknown_64_))->GetString(stringId)));
        inn->step_3b8_ = inn->step_3b8_ + 1;
    }
    if (inn->step_3b8_ == 8 && messageWindow->isOpen_998_ == 0) {
        inn->state_3bc_  = 5;
        inn->step_3b8_ = 0;
    }
}

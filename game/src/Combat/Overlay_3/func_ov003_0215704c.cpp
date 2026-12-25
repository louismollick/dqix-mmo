#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" {
int GetMenuLayoutWindowFirstSelectableTextId_02080468(void *, int);
void ResetVocationDisplayLoadStep_ov003_0215385c(void *);
void ShowAbbeyVocationList_ov003_02158480(void *);
void ResetKeyRepeat_0208203c(void *);
void func_ov003_021538f4(void *, int);
int GetSelectedVocation_ov003_02156034(void *);
void *GetResources_0200fb8c(void *);
int _Z31IsSubBrightnessTransitionActiveP13GameResources(void *);
int IsAbbeyConfirmPressed_ov003_021550dc(void *);
void PlaySoundEffect_0205eaa0(void *, int, int);
void CloseMenuLayoutWindows_0207fe44(void *);
int IsSelectedVocationCurrent_ov003_02155f40(void *, int);
int IsAbbeyCancelPressed_ov003_02155208(void *);
void StartClosingVocationDisplay_ov003_02153874(void *);
void func_ov003_02155580(void *, int);
int UpdateAbbeyYesNoChoice_ov003_02155618(void *);
void *func_02053c6c(void *);
void *GetVocationItemIds_ov003_02155e14(void *, int);
void LoadItemTableByIds_020de9a4(void *, void *, void *, unsigned int, void *, int);
void _ZN13SafeAllocator5ResetEv(void *);
void ResetAbbeyEffect_ov003_0215873c(void *);
void *GetMessageWindow_020421a0(void);
void ResetMessageWindow_02043204(void *);
void func_ov003_02158a50(void *);
void QueueJingle_0209c830(void *, int);
void ApplyVocationChange_ov003_0215582c(void *);
int GetQueueHeadType_02046b24(void *);
int _ZNK8Object3D19HasAnimationStoppedEv(void *);
int func_0202ae18(void);
int IsLocalWirelessOn_0202b7d8(int);
void SendPartyMemberEquippedItems_ov017_021c3fb4(int, int);
void SendPartyMemberBodyAppearance_ov017_021c4418(int, int);
void QueuePartyMemberSeedBonusesPacket_ov017_021cf078(int, int, int);
void QueuePartyMemberSkillPointsPackets_ov017_021ccc34(int);
void func_ov017_021cc730(int, int, int, int);
void CalculatePartyMemberStats_02083e28(void *, int);
void func_ov003_02155740(void *);
void *GetQuestManager_02094d6c(void);
int UpdateAbbeyEffectLoad_ov003_02158754(void *);
}

#if defined(jpn)
#define JPN_OFS(j, u) (j)
#else
#define JPN_OFS(j, u) (u)
#endif

extern char gSoundEffectManager_02108760[];
extern char gMusicManager_02109bf4[];
extern const char *gItemDataPath_020f2a38;
extern const char *data_020f2a30;

struct Struct_ov003_0215704c {
    char unknown_0_[0x36];
    short unknown_36_;
    char unknown_38_[0x59 - 0x38];
    signed char memberIndex_59_;
    char unknown_5a_[0x5d - 0x5a];
    unsigned char loadFlags_5d_;
};

struct Struct_ov003_0215704c_2 {
    char unknown_0_[0x130];
    unsigned char *pStatus_130_;
};

struct Struct_ov003_0215704c_3 {
    unsigned int unknown_0_0_ : 17;
    unsigned int isVocationChangeTracked_2_1_ : 1;
    unsigned int hasVocationChanged_2_2_ : 1;
    unsigned int unknown_2_3_ : 13;
    char unknown_4_[0xc];
};

struct Struct_ov003_0215704c_4 {
    unsigned char acceptedQuestCount_0_;
    char unknown_1_[3];
    struct Struct_ov003_0215704c_3 acceptedQuests_4_[1];
};

struct Struct_ov003_0215704c_5 {
    void *pAllocators_0_;
    struct Struct_ov003_0215704c *pVocationDisplay_4_;
    void *pCursorTextId_8_;
    char unknown_c_[0x18 - 0xc];
    void *pMenuLayout_18_;
    char unknown_1c_[0x80 - 0x1c];
#if defined(jpn)
    char keyRepeat_80_[0x174 - 0x80];
#else
    char keyRepeat_80_[0x178 - 0x80];
#endif
    char itemTable_178_[0x1d0 - 0x178];
    int taskID_1d0_;
    int elapsedTicks_1d4_;
    char unknown_1d8_[4];
    int numTicks_1dc_;
    char unknown_1e0_[4];
    short vocationCursorTextId_1e4_;
    short windowId_1e6_;
    short currentTextId_1e8_;
    char unknown_1ea_[2];
    short messageId_1ec_;
    short nextMessageId_1ee_;
    char unknown_1f0_[7];
    signed char memberIndex_1f7_;
    unsigned char state_1f8_;
    unsigned char step_1f9_;
    char unknown_1fa_[2];
    unsigned int menuFlags_1fc_;
    char unknown_200_[0x280 - 0x200];
    char effect_280_[0x32c - 0x280];
    int isEffectVisible_32c_;
    char unknown_330_[8];
    unsigned char isChangeInProgress_338_;
};

// USA: UpdateAbbeyVocationChange_ov003_0215704c
extern "C" ARM void UpdateAbbeyVocationChange_ov003_0215704c(struct Struct_ov003_0215704c_5 *abbey) {
    void *gameState              = GameState::GetInstance();
    int step             = abbey->step_1f9_;
    void *menuLayout               = abbey->pMenuLayout_18_;
    struct Struct_ov003_0215704c *vocationDisplay = abbey->pVocationDisplay_4_;

    if (step == 0) {
        vocationDisplay->memberIndex_59_ = abbey->memberIndex_1f7_;
        ResetVocationDisplayLoadStep_ov003_0215385c(vocationDisplay);
        abbey->windowId_1e6_ = 6;
        if (abbey->vocationCursorTextId_1e4_ < 0) {
            abbey->vocationCursorTextId_1e4_ = GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, abbey->windowId_1e6_);
            abbey->currentTextId_1e8_ = abbey->vocationCursorTextId_1e4_;
        }
#if defined(jpn)
        ((short *) menuLayout)[0x2a / 2] = abbey->vocationCursorTextId_1e4_;
#else
        ((short *) menuLayout)[0x36 / 2] = abbey->vocationCursorTextId_1e4_;
#endif
        ShowAbbeyVocationList_ov003_02158480(abbey);
        ResetKeyRepeat_0208203c(abbey->keyRepeat_80_);
        abbey->pCursorTextId_8_   = 0;
        abbey->step_1f9_ = abbey->step_1f9_ + 1;
    } else if (step == 1) {
        abbey->pCursorTextId_8_ = &abbey->vocationCursorTextId_1e4_;
        int isReady    = 1;
        func_ov003_021538f4(vocationDisplay, GetSelectedVocation_ov003_02156034(abbey));
        if (vocationDisplay->loadFlags_5d_ & 1) {
            isReady = 0;
        }
        void *gameResources = GetResources_0200fb8c(GameState::GetInstance());
        if (IsBrightnessWithinValidRange((GameResources*)gameResources, true) == 0) {
            isReady = 0;
        }
        if (_Z31IsSubBrightnessTransitionActiveP13GameResources(gameResources) != 0) {
            isReady = 0;
        }
        if (IsAbbeyConfirmPressed_ov003_021550dc(abbey) != 0 && isReady != 0) {
            PlaySoundEffect_0205eaa0(gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c(abbey->keyRepeat_80_);
            abbey->pCursorTextId_8_   = 0;
            abbey->messageId_1ec_   = 0xa;
            abbey->step_1f9_ = abbey->step_1f9_ + 1;
            CloseMenuLayoutWindows_0207fe44(menuLayout);
            if (IsSelectedVocationCurrent_ov003_02155f40(abbey, abbey->memberIndex_1f7_)) {
                abbey->menuFlags_1fc_ = abbey->menuFlags_1fc_ | 2;
                abbey->messageId_1ec_   = 0x30;
                abbey->nextMessageId_1ee_  = 9;
                abbey->step_1f9_ = 0;
                return;
            }
        } else if (IsAbbeyCancelPressed_ov003_02155208(abbey) != 0 && isReady != 0) {
            abbey->pCursorTextId_8_  = 0;
            abbey->messageId_1ec_  = 7;
            abbey->state_1f8_ = 7;
            CloseMenuLayoutWindows_0207fe44(menuLayout);
            vocationDisplay->memberIndex_59_ = -1;
            StartClosingVocationDisplay_ov003_02153874(vocationDisplay);
        }
    } else if (step == 2) {
        func_ov003_02155580(abbey, 0);
        abbey->step_1f9_ = abbey->step_1f9_ + 1;
    } else if (step == 3) {
        int answer = UpdateAbbeyYesNoChoice_ov003_02155618(abbey);
        if (answer != -1) {
            if (answer == 1) {
                abbey->messageId_1ec_             = 0xc;
                struct Struct_ov003_0215704c_2 *partyMemberBase = (struct Struct_ov003_0215704c_2 *) GetPartyMemberBaseByIndex_0200ff1c((GameState *)gameState, abbey->memberIndex_1f7_);
                if (partyMemberBase != 0) {
                    partyMemberBase->pStatus_130_[8] = 0;
                }
                abbey->step_1f9_ = abbey->step_1f9_ + 1;
            }
        } else {
            abbey->menuFlags_1fc_ = abbey->menuFlags_1fc_ | 2;
            abbey->messageId_1ec_   = 0xb;
            abbey->step_1f9_ = 0;
        }
    } else if (step == 4) {
#if defined(jpn)
        abbey->taskID_1d0_  = BackgroundLoader::GetInstance()->QueueLoadGP1(gItemDataPath_020f2a38, 0);
#else
        abbey->taskID_1d0_  = BackgroundLoader::GetInstance()->QueueLoadFileInGP2(gItemDataPath_020f2a38, data_020f2a30, 0);
#endif
        abbey->step_1f9_ = abbey->step_1f9_ + 1;
    } else if (step == 5) {
        BackgroundLoader *backgroundLoader = BackgroundLoader::GetInstance();
        if (backgroundLoader->GetTaskStatus(abbey->taskID_1d0_)) {
            void *fileData;
            unsigned int fileSize;
            backgroundLoader->GetLoadedFileByID(abbey->taskID_1d0_, &fileData, &fileSize);
            _ZN13SafeAllocator5ResetEv((char *) abbey->pAllocators_0_ + 0x78);
            void *partyMember = GameState::GetInstance()->GetPartyMemberByIndex(abbey->memberIndex_1f7_);
            if (partyMember != 0) {
                char *partyMemberData = (char *) func_02053c6c(partyMember);
                if (partyMemberData != 0) {
                    void *itemIds =
                        GetVocationItemIds_ov003_02155e14(partyMemberData + 0xa4 + 0x400, GetSelectedVocation_ov003_02156034(abbey));
                    LoadItemTableByIds_020de9a4(abbey->itemTable_178_, (char *) abbey->pAllocators_0_ + 0x78, fileData, fileSize, itemIds, 8);
                }
            }
            backgroundLoader->RemoveTask(abbey->taskID_1d0_);
            abbey->taskID_1d0_ = -1;
            ResetAbbeyEffect_ov003_0215873c(abbey);
            abbey->step_1f9_ = 0x32;
            abbey->isChangeInProgress_338_  = 1;
        }
    } else if (step == 6) {
        abbey->elapsedTicks_1d4_ = 0;
        ResetMessageWindow_02043204(GetMessageWindow_020421a0());
        func_ov003_02158a50(abbey);
        QueueJingle_0209c830(gMusicManager_02109bf4, 0x34);
        abbey->step_1f9_ = abbey->step_1f9_ + 1;
    } else if (step == 7) {
        abbey->elapsedTicks_1d4_ = abbey->elapsedTicks_1d4_ + abbey->numTicks_1dc_;
        if (abbey->elapsedTicks_1d4_ > 0x8c) {
            ApplyVocationChange_ov003_0215582c(abbey);
            abbey->step_1f9_ = abbey->step_1f9_ + 1;
        }
    } else if (step == 8) {
        char *gameResources = (char *) GetGameResources();
        if (GetQueueHeadType_02046b24(*(void **) (gameResources + 0x3000 + JPN_OFS(0x4f0, 0x700))) == 0x13) {
            return;
        }
        abbey->step_1f9_ = abbey->step_1f9_ + 1;
    } else if (step == 9) {
        if (_ZNK8Object3D19HasAnimationStoppedEv(abbey->effect_280_) == 0) {
            return;
        }
        abbey->isEffectVisible_32c_ = 0;
        if (IsLocalWirelessOn_0202b7d8(func_0202ae18()) != 0) {
            SendPartyMemberEquippedItems_ov017_021c3fb4(abbey->memberIndex_1f7_, 0);
            SendPartyMemberBodyAppearance_ov017_021c4418(abbey->memberIndex_1f7_, -1);
            QueuePartyMemberSeedBonusesPacket_ov017_021cf078(abbey->memberIndex_1f7_, (unsigned char) GetSelectedVocation_ov003_02156034(abbey), 0);
            QueuePartyMemberSkillPointsPackets_ov017_021ccc34(abbey->memberIndex_1f7_);
            func_ov017_021cc730(abbey->memberIndex_1f7_, 1, 0, 0);
        }
        void *partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c((GameState *)gameState, abbey->memberIndex_1f7_);
        if (partyMemberBase != 0) {
            CalculatePartyMemberStats_02083e28(*(void **) ((char *) partyMemberBase + JPN_OFS(0x144, 0x150)), 0);
        }
        func_ov003_02155740(abbey);
        struct Struct_ov003_0215704c_4 *questManager = (struct Struct_ov003_0215704c_4 *) GetQuestManager_02094d6c();
        struct Struct_ov003_0215704c_3 *acceptedQuest = questManager->acceptedQuests_4_;
        unsigned char acceptedQuestCount      = questManager->acceptedQuestCount_0_;
        int i;
        for (i = 0; i < acceptedQuestCount; i++, acceptedQuest++) {
            if (acceptedQuest->isVocationChangeTracked_2_1_) {
                acceptedQuest->hasVocationChanged_2_2_ = 1;
            }
        }
        abbey->isChangeInProgress_338_  = 0;
        abbey->messageId_1ec_   = 0xd;
        abbey->step_1f9_ = abbey->step_1f9_ + 1;
    } else if (step == 0xa) {
        abbey->state_1f8_ = 7;
    }
    if (abbey->step_1f9_ == 0x32) {
        if (UpdateAbbeyEffectLoad_ov003_02158754(abbey) != 0) {
            abbey->step_1f9_ = 6;
        }
    }
}

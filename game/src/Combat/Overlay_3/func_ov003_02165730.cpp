#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov003_02165730_969 = 0x139 };
enum { Enum_ov003_02165730_912 = 0x278 };
enum { Enum_ov003_02165730_208 = 0x10 };
#else
enum { Enum_ov003_02165730_969 = 0x3c9 };
enum { Enum_ov003_02165730_912 = 0x390 };
enum { Enum_ov003_02165730_208 = 0xd0 };
#endif
#include "GameState/GameState.h"
#include "Resource/Brightness.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02046708 func_02047528
#endif

struct GlobalFlags_02012de8;
struct YesNoWindow_020e25e8;

struct Struct_ov003_02165278 {
    unsigned char unknown_0_[Enum_ov003_02165730_969];
    unsigned char isRunning_3c9_0_ : 1;
};

extern "C" void* func_020d6c00(void);
extern "C" Struct_ov003_02165278* GetNoticeQueue_020936f8(void);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" int func_02046708(struct GlobalFlags_02012de8* arg0, unsigned int arg1);
extern "C" void CloseYesNoWindow_020e25e8(struct YesNoWindow_020e25e8* yesNoWindow);

struct Struct_ov003_02165730 {
    unsigned char unknown_0_[0xf78];
    unsigned char memberObjectIndices_f78_[4];
    unsigned char memberCount_f7c_;
};

struct Struct_ov003_02165730_2 {
    unsigned char unknown_0_[Enum_ov003_02165730_912];
    struct YesNoWindow_020e25e8* pYesNoWindow_390_;
    unsigned char unknown_394_[Enum_ov003_02165730_208];
    unsigned int flags_464_;
    unsigned char unknown_468_[0x1c];
    short messageId_484_;
    short nextMessageId_486_;
    unsigned char unknown_488_[0x1b];
    unsigned char state_4a3_;
    unsigned char step_4a4_;
    unsigned char messageStep_4a5_;
};

// USA: ClosePattyPavoMenuOnHostDisconnect_ov003_02165730
extern "C" ARM void ClosePattyPavoMenuOnHostDisconnect_ov003_02165730(Struct_ov003_02165730_2* pattyMenu) {
    GameResources* gameResources = GetGameResources();
    void* globalFlags = func_020d6c00();

    if (pattyMenu->step_4a4_ == 0) {
        GetNoticeQueue_020936f8()->isRunning_3c9_0_ = 1;
        ResetMessageWindow_02043204((char*)GetMessageWindow_020421a0());
        pattyMenu->messageId_484_ = pattyMenu->nextMessageId_486_ = -1;
        pattyMenu->messageStep_4a5_ = 0;

        GameState* gameState = GameState::GetInstance();
        Struct_ov003_02165730* party = (Struct_ov003_02165730*)GetParty_02010828(gameState);
        for (int i = 0; i < party->memberCount_f7c_; i++) {
            GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, party->memberObjectIndices_f78_[i]);
            if (partyMember != NULL) {
                partyMember->obj3D_.MakeVisible();
            }
        }

        if (IsBrightnessTransitionActive(gameResources) != 0) return;
        UnlockAndSetBrightness(gameResources, 0, 0xf);
        pattyMenu->step_4a4_ = 1;
        if (pattyMenu->pYesNoWindow_390_ == NULL) return;
        CloseYesNoWindow_020e25e8(pattyMenu->pYesNoWindow_390_);
    } else if (pattyMenu->step_4a4_ == 1) {
        if (IsBrightnessTransitionActive(gameResources) != 0) return;
        if (func_02046708((struct GlobalFlags_02012de8*)globalFlags, 0x41) != 0) {
            pattyMenu->flags_464_ |= 0x800;
        }
        pattyMenu->step_4a4_ = 2;
    } else if (pattyMenu->step_4a4_ == 2) {
        ResetMessageWindow_02043204((char*)GetMessageWindow_020421a0());
        pattyMenu->messageId_484_ = pattyMenu->nextMessageId_486_ = -1;
        pattyMenu->messageStep_4a5_ = 0;
        pattyMenu->state_4a3_ = 0x10;
        pattyMenu->step_4a4_ = 0;
    }
}

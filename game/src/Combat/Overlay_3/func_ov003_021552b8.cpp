#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Resource/StringList.h"
#if defined(jpn)
#define LOW_REGION(j,u) (j)
#else
#define LOW_REGION(j,u) (u)
#endif

struct Struct_0201099c_3;
struct Struct_02046574_2;

struct Struct_ov003_021552b8_2 {
    void *pActorNoun_0_;
    char unknown_4_[0xc];
    void *pTargetNoun_10_;
    char unknown_14_[0x28 - 0x14];
    void *pVocationNoun_28_;
    char unknown_2c_[LOW_REGION(0x868,0x998) - 0x2c];
    int isOpen_998_;
    int textSoundType_99c_;
    int messageState_9a0_;
};

struct Struct_ov003_021552b8_3 {
    char unknown_0_[LOW_REGION(0x8b8,0x950)];
    int vocation_950_;
};

struct Struct_ov003_021552b8_4 {
#if defined(jpn)
    char unknown_0_[0x134];
    void* pBaseStats_134_;
    char unknown_138_[0x144 - 0x138];
#else
    char unknown1_0_[0x150];
#endif
    Struct_ov003_021552b8_3 *pPartyMemberData_150_;
};

struct Struct_ov003_021552b8_5 {
    char unknown_0_[4];
    void *pVocationDisplay_4_;
    char unknown_8_[0xe4 - 8];
    char messages_e4_[LOW_REGION(0x1e8,0x1ec) - 0xe4];
    short messageId_1ec_;
    short nextMessageId_1ee_;
    char unknown_1f0_[0x1f7 - 0x1f0];
    signed char memberIndex_1f7_;
    unsigned char state_1f8_;
    unsigned char step_1f9_;
    unsigned char messageStep_1fa_;
    char unknown_1fb_;
    unsigned int menuFlags_1fc_;
};

struct Struct_ov003_021552b8 {
    char unknown_0_[0xc];
};

extern "C" Struct_ov003_021552b8_2 *GetMessageWindow_020421a0();
extern "C" void ClearMessageParams_02046380(Struct_ov003_021552b8_2 *);
extern "C" int GetSelectedVocation_ov003_02156034(void *);
extern "C" void InitPartyMemberNoun_020e4bf4(void *, int);
extern "C" void SetNoun_020e4b34(void *, void *, int, int, int, int, int, int, int, int, int, int);
extern "C" void SetMessageString_02046574(Struct_02046574_2*, int, char*);
#if defined(jpn)
extern "C" void StartMessage_0204500c(Struct_ov003_021552b8_2*, void*, int);
#endif
#if !defined(jpn)
extern "C" void StartMessage_0204500c(Struct_ov003_021552b8_2 *, void *, int, int);
#endif
extern "C" int func_ov003_021538e0(void *);
extern "C" void ResetMessageWindow_02043204(char *);
extern "C" void CloseMessageWindow_02043124(Struct_ov003_021552b8_2 *);

// USA: UpdateAbbeyMessage_ov003_021552b8
extern "C" ARM void UpdateAbbeyMessage_ov003_021552b8(Struct_ov003_021552b8_5 *abbey) {
    Struct_ov003_021552b8_2 *messageWindow = GetMessageWindow_020421a0();
    if (abbey->messageStep_1fa_ == 0) {
#if !defined(jpn)
        int messageId = abbey->messageId_1ec_;
#endif
        if (abbey->menuFlags_1fc_ & 1) {
#if defined(jpn)
            int messageId = abbey->messageId_1ec_;
#endif
            switch (messageId) {
                case 6: messageId = 0x1b; break;
                case 7: messageId = 0x1c; break;
                case 8: messageId = 0x1d; break;
                case 9: messageId = 0x1e; break;
                case 10: messageId = 0x1f; break;
                case 11: messageId = 0x20; break;
                case 12: messageId = 0x21; break;
                case 13: messageId = 0x22; break;
                case 0x30: messageId = 0x32; break;
                case 0x31: messageId = 0x33; break;
            }
            abbey->messageId_1ec_ = messageId;
        }
        ClearMessageParams_02046380(messageWindow);
        GameState *gameState           = GameState::GetInstance();
        Struct_ov003_021552b8_4 *partyMember = (Struct_ov003_021552b8_4 *) gameState->GetPartyMemberByIndex(abbey->memberIndex_1f7_);
#if defined(jpn)
        void* memberName = 0;
        int vocation = 0;
        if (partyMember) {
            vocation = partyMember->pPartyMemberData_150_->vocation_950_;
            memberName = partyMember->pBaseStats_134_;
        }
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, (char*)memberName);
        short selectedVocationStringId = GetSelectedVocation_ov003_02156034(abbey) + 0x23;
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, (char*)(((void*)((StringList*)((Struct_0201099c_3*)abbey->messages_e4_))->GetString(selectedVocationStringId))));
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 2, (char*)(((void*)((StringList*)((Struct_0201099c_3*)abbey->messages_e4_))->GetString((short)(vocation + 0x23)))));
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 3, (char*)(((void*)((StringList*)((Struct_0201099c_3*)abbey->messages_e4_))->GetString((short)(vocation + 0x34)))));
        StartMessage_0204500c(messageWindow, ((void*)((StringList*)((Struct_0201099c_3*)abbey->messages_e4_))->GetString(abbey->messageId_1ec_)), 0);
#else
        int vocation            = 0;
        if (partyMember) {
            vocation = partyMember->pPartyMemberData_150_->vocation_950_;
        }
        short selectedVocationStringId = GetSelectedVocation_ov003_02156034(abbey) + 0x23;
        void *selectedVocationName   = ((void*)((StringList*)((Struct_0201099c_3*)abbey->messages_e4_))->GetString(selectedVocationStringId));
        void *vocationName   = ((void*)((StringList*)((Struct_0201099c_3*)abbey->messages_e4_))->GetString((short) (vocation + 0x23)));
        Struct_ov003_021552b8 memberNoun;
        InitPartyMemberNoun_020e4bf4(&memberNoun, abbey->memberIndex_1f7_);
        messageWindow->pActorNoun_0_  = &memberNoun;
        messageWindow->pTargetNoun_10_ = &memberNoun;
        Struct_ov003_021552b8 vocationNoun;
        void *singularText = selectedVocationName;
        if (messageId == 0x10 || messageId == 0x13 || messageId == 0x16) {
            singularText = vocationName;
        }
        SetNoun_020e4b34(&vocationNoun, singularText, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        messageWindow->pVocationNoun_28_ = &vocationNoun;
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, (char*)selectedVocationName);
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 2, (char*)vocationName);
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 3, (char*)(((void*)((StringList*)((Struct_0201099c_3*)abbey->messages_e4_))->GetString((short) (vocation + 0x34)))));
        StartMessage_0204500c(messageWindow, ((void*)((StringList*)((Struct_0201099c_3*)abbey->messages_e4_))->GetString(messageId)), 0, 0xe3);
#endif
        messageWindow->isOpen_998_  = 1;
        messageWindow->textSoundType_99c_ = 1;
        abbey->messageStep_1fa_++;
    } else if (abbey->messageStep_1fa_ == 1) {
        if (messageWindow->isOpen_998_ == 0) {
            abbey->messageId_1ec_  = abbey->nextMessageId_1ee_;
            abbey->nextMessageId_1ee_ = -1;
            abbey->state_1f8_   = 7;
            abbey->messageStep_1fa_   = 0;
            if (func_ov003_021538e0(abbey->pVocationDisplay_4_) == 0) {
                abbey->state_1f8_ = 5;
                abbey->step_1f9_  = 0;
            }
        } else if (messageWindow->messageState_9a0_ == 3) {
            abbey->messageId_1ec_  = abbey->nextMessageId_1ee_;
            abbey->nextMessageId_1ee_ = -1;
            if (abbey->messageId_1ec_ < 0 && (abbey->menuFlags_1fc_ & 2)) {
                ResetMessageWindow_02043204((char *) messageWindow);
                CloseMessageWindow_02043124(messageWindow);
                abbey->menuFlags_1fc_ &= ~2;
            }
            abbey->messageStep_1fa_ = 0;
        }
    }
}

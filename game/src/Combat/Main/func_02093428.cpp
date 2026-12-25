#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_02011b24;
struct Struct_02093428_5;

extern "C" void GetZone3D_02012fe4();
extern "C" int GetMessageChoice_020457e0(char* window);
extern "C" void StopGesture_020531f0(GameObject* gameObject);
extern "C" void CloseMessageWindow_02043124(char* window);
extern "C" void func_020945ac(struct Struct_02093428_5* arg0);
extern "C" void ClearCallToArmsState_0200fb40(void* gameState);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void MarkInRealmOfTheMighty_02011b24(struct Struct_02011b24* gameState);
extern "C" void func_02011af0(void* arg0);
extern "C" void QueueTeleportTask_ov017_021acd30(char* gameResources, unsigned char arg1, unsigned char arg2, unsigned char isCeilingHit);
extern "C" void func_ov017_021cf4b0(int arg0, int arg1);
extern "C" void SendNotice_ov017_021d1810(int, int, signed char);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" int GetResources_0200fb8c(int* gameState);
extern "C" int* GetNoticeQueue_020936f8(void);
extern "C" char* GetMessageWindow_020421a0(void);
extern "C" int IsPerformingGesture_020535c8(signed char* gameObject);

struct Struct_02093428_6 {
    char unknown_0_[0x30];
    short messageIndex_30_;
    char unknown_32_[0x34 - 0x32];
    unsigned char step_34_;
    unsigned char subStep_35_;
};

struct Struct_02093428 {
    char unknown_0_[0xf78];
    unsigned char memberObjectIndices_f78_[4];
    unsigned char memberCount_f7c_;
};

struct Struct_02093428_2 {
#if defined(jpn)
    char unknown_0_[0x868];
#else
    char unknown1_0_[0x998];
#endif
    int isOpen_998_;
    char unknown_99c_[0x9a0 - 0x99c];
    int messageState_9a0_;
};

struct Struct_02093428_3 {
#if defined(jpn)
    char unknown_0_[0x7ca0];
#else
    char unknown1_0_[0x7f74];
#endif
    unsigned char isCallToArmsActive_7f74_;
    unsigned char isCallerInRealmOfTheMighty_7f75_;
};

struct Struct_02093428_4 {
    char unknown_0_[0xbe];
    unsigned char motion_be_;
#if defined(jpn)
    char unknown_bf_[0x1a6 - 0xbf];
#else
    char unknown1_bf_[0x1b2 - 0xbf];
#endif
    unsigned short battleId_1b2_;
};

// USA: UpdateCallToArmsReply_02093428
extern "C" ARM void UpdateCallToArmsReply_02093428(struct Struct_02093428_6* callToArms) {
    GameState* gameState = GameState::GetInstance();
    char* messageWindow = GetMessageWindow_020421a0();
    GetZone3D_02012fe4();
    unsigned char protagonistObjectIndex = GetProtagonistObjectIndex_020100a8(gameState);
    unsigned char subStep = callToArms->subStep_35_;

    if (subStep == 0) {
        struct Struct_02093428* party = (struct Struct_02093428*)GetParty_02010828(gameState);
        unsigned char memberCount = party->memberCount_f7c_;
        for (unsigned char i = 0; i < memberCount; i++) {
            GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(gameState, party->memberObjectIndices_f78_[i]);
            if (member != 0 && IsPerformingGesture_020535c8((signed char*)member) != 0) {
                StopGesture_020531f0(member);
            }
        }
        callToArms->messageIndex_30_ = 10;
        callToArms->subStep_35_++;
        return;
    }

    if (subStep == 1) {
        if (((struct Struct_02093428_3*)gameState)->isCallToArmsActive_7f74_ == 0) {
            callToArms->subStep_35_ = 3;
            return;
        }
        if (((struct Struct_02093428_2*)messageWindow)->messageState_9a0_ != 0) return;
        int choice = GetMessageChoice_020457e0(messageWindow);
        if (choice == 0) {
            callToArms->subStep_35_++;
            return;
        }
        if (choice != 1) return;
        callToArms->messageIndex_30_ = 3;
        callToArms->subStep_35_ = 4;
        func_ov017_021cf4b0(protagonistObjectIndex, 3);
        SendNotice_ov017_021d1810(10000, -1, (signed char)GetProtagonistObjectIndex_020100a8(gameState));
        return;
    }

    if (subStep == 2) {
        if (((struct Struct_02093428_3*)gameState)->isCallToArmsActive_7f74_ == 0) {
            callToArms->messageIndex_30_ = 11;
            callToArms->subStep_35_ = 4;
            return;
        }
        func_ov017_021cf4b0(protagonistObjectIndex, 2);
        unsigned char isHostInBattle = 0;
        GameObject* host = GetPartyMemberBaseByIndex_0200ff1c(gameState, 0);
        if (host != 0) {
            if (((struct Struct_02093428_4*)host)->motion_be_ == 2 || host->obj3D_.GetField06() == 0x170c) {
                unsigned short battleId = ((struct Struct_02093428_4*)host)->battleId_1b2_;
                if (battleId != 0) {
                    if (battleId >= 1 && battleId <= 0x7fff) {
                        isHostInBattle = 1;
                    } else if (battleId >= 0x8005 && battleId <= 0x83ed) {
                        isHostInBattle = 1;
                    }
                }
            }
        }
        QueueTeleportTask_ov017_021acd30((char*)GetResources_0200fb8c((int*)gameState), 1, isHostInBattle, 0);
        func_02011af0(gameState);
        if (((struct Struct_02093428_3*)gameState)->isCallerInRealmOfTheMighty_7f75_ != 0) {
            MarkInRealmOfTheMighty_02011b24((struct Struct_02011b24*)gameState);
        }
        func_020945ac((struct Struct_02093428_5*)GetNoticeQueue_020936f8());
        callToArms->step_34_ = 4;
        callToArms->subStep_35_ = 0;
        return;
    }

    if (subStep == 3) {
        ResetMessageWindow_02043204(messageWindow);
        CloseMessageWindow_02043124(messageWindow);
        func_020945ac((struct Struct_02093428_5*)GetNoticeQueue_020936f8());
        callToArms->step_34_ = 4;
        callToArms->subStep_35_ = 0;
        ClearCallToArmsState_0200fb40(gameState);
        return;
    }

    if (subStep == 4) {
        if (((struct Struct_02093428_2*)messageWindow)->isOpen_998_ == 0) {
            callToArms->subStep_35_ = 3;
        }
    }
}

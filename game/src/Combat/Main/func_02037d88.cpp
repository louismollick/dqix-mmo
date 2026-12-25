#include <globaldefs.h>
#include "GameState/Field3b0.h"
#include "GameState/GameState.h"
#include "Input/Input.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

extern "C" void func_0202ae18(void);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void FollowPartyMember_020391ac(void* partyMember);
extern "C" void UpdateMovementFromInput_02038138(void* partyMember);
extern "C" void UpdateLadderAction_02038598(void* object);

struct Vector3i;

struct Struct_02037d88_8;

struct Struct_02037d88_9;

struct Struct_02037d88_10;
extern "C" void func_02039df4(struct Struct_02037d88_10* arg0);

struct Struct_02037d88_11;
extern "C" void UpdatePartyMemberBase_02052ae8(struct Struct_02037d88_11* partyMember);

extern "C" int IsPerformingGesture_020535c8(signed char* gameObject);
extern "C" int func_ov017_0219a370(unsigned char* arg0);
extern "C" int IsQueueEmpty_02046b08(void** queue);

struct Struct_0203402c;
extern "C" int IsInPitfall_0203402c(struct Struct_0203402c* gameObject);

extern "C" int GetMessageWindow_020421a0();

extern "C" unsigned char GetOwnPartyLeaderObjectIndex_020100b0(GameState* gameState);
extern "C" int GetFollowCamera_020100f8(char* gameState);

struct FollowCamera_02037d88_12;
extern "C" int StartFollowCameraZoomIn_020a2c70(struct FollowCamera_02037d88_12* camera);

struct Struct_02037d88;
extern "C" int func_02052e44(Struct_02037d88*, signed char);

struct Struct_02037d88_2;
extern "C" int func_02052f44(struct Struct_02037d88_2* arg0, signed char* arg1, int arg2);

extern "C" int GetBattleRecords_020ac4c0(void* records);

struct Struct_02037d88_3;
extern "C" void func_020a06b0(struct Struct_02037d88_3* arg0, unsigned int arg1);

struct Struct_02037d88_4;
extern "C" void func_020a0140(struct Struct_02037d88_4* arg0, unsigned int arg1);

extern "C" int SetBattleRecords_020ac494(void* records);

extern "C" void StartFollowCameraZoomOut_020a2c8c(unsigned char* camera);

#if defined(jpn)
enum { Enum_02037d88_0 = 12, Enum_02037d88_0_2 = 0x2d4, Enum_02037d88_0_3 = 0x1d0,
       Enum_02037d88_1060 = 0x444, Enum_02037d88_16384 = 0x3000, Enum_02037d88_128 = 0xe60,
       Enum_02037d88_1788 = 0x4ec };
#else
enum { Enum_02037d88_0 = 0, Enum_02037d88_0_2 = 0, Enum_02037d88_0_3 = 0,
       Enum_02037d88_1060 = 0x424, Enum_02037d88_16384 = 0x4000, Enum_02037d88_128 = 0x80,
       Enum_02037d88_1788 = 0x6fc };
#endif

struct Struct_02037d88_5 {
    char unknown_0_[0x9b1 - Enum_02037d88_0_3];
    unsigned char isFrameVisible_9b1_;
};
struct Struct_02037d88_6 {
    char unknown_0_[0x1000];
    struct Struct_02037d88_5 unknown_1000_;
};

struct Struct_02037d88_7 {
    char unknown_0_[4];
    short objectIndex_4_;
    char unknown_6_[0x44 - 6];
    int position_44_[3];
    char unknown_50_[0x54 - 0x50];
    int rotationY_54_;
    char unknown_58_[0xb2 - 0x58];
    short moveSpeed_b2_;
    short maxMoveSpeed_b4_;
    char unknown_b6_[0xc2 - 0xb6];
    unsigned char unknown_c2_0_ : 5;
    unsigned char isInBattle_c2_5_ : 1;
    unsigned char unknown_c2_6_ : 2;
    char unknown_c3_[0x130 - 0xc3];
    void* pStatus_130_;
    char unknown_134_[0x1ce - Enum_02037d88_0 - 0x134];
    unsigned char flags_1ce_;
    char unknown_1cf_[0x260 - 0x1cf];
    int gestureDirection_260_;
};

// USA: UpdateFieldPartyMember_02037d88
extern "C" ARM void UpdateFieldPartyMember_02037d88(struct Struct_02037d88_7* partyMember) {
    void* gameState = GameState::GetInstance();
    func_0202ae18();
    unsigned char* gameResources = (unsigned char*)((int)GetGameResources());

    int isFadeInOnMove = (partyMember->flags_1ce_ & 4) != 0;
    if (isFadeInOnMove) {
        if (partyMember->moveSpeed_b2_ > 0) {
            partyMember->flags_1ce_ &= ~4;
            ((Object3D*)((struct Struct_02037d88_8*)partyMember))->SetInheritedAlpha(0);
            ((Object3D*)((struct Struct_02037d88_9*)partyMember))->TransitionInheritedAlpha(0x1f, 0x64);
        }
    }
    func_02039df4((struct Struct_02037d88_10*)partyMember);

    if (partyMember->objectIndex_4_ == 0xce) {
        *(int*)((char*)gameState + 0x7f5c - Enum_02037d88_0_2) = partyMember->rotationY_54_;
        *(Vector3i*)((int*)((char*)gameState + 0x7f60 - Enum_02037d88_0_2)) = *(Vector3i const*)partyMember->position_44_;
    }

    {
        char* partyMemberBytes = (char*)partyMember + 0x100;
        signed char followLineIndex = ((signed char*)partyMemberBytes)[0xc9 - Enum_02037d88_0];
        if (followLineIndex != 0) {
            UpdatePartyMemberBase_02052ae8((struct Struct_02037d88_11*)partyMember);
            FollowPartyMember_020391ac(partyMember);
            return;
        }
    }

    {
        void* gameState = GameState::GetInstance();
        void* camera = func_020100bc((GameState*)gameState);
        void* zone = GetZone3D_02012fe4();
        int* status = (int*)partyMember->pStatus_130_;

        if ((*status & 1) != 0
            || IsPerformingGesture_020535c8((signed char*)partyMember) != 0
            || *(int*)((char*)zone + Enum_02037d88_1060) != 0
            || camera == 0
            || partyMember->isInBattle_c2_5_) {
            UpdatePartyMemberBase_02052ae8((struct Struct_02037d88_11*)partyMember);
            return;
        }

        {
            short maxMoveSpeed = partyMember->maxMoveSpeed_b4_;
            UpdatePartyMemberBase_02052ae8((struct Struct_02037d88_11*)partyMember);
            partyMember->maxMoveSpeed_b4_ = maxMoveSpeed;
        }

        unsigned int* gestureMenuResourceWords = (unsigned int*)(gameResources + Enum_02037d88_16384);
        int isGestureMenuActive = *(int*)((char*)gestureMenuResourceWords + Enum_02037d88_128);
        unsigned int* queueResourceWords = (unsigned int*)(gameResources + 0x3000);
        void* queue = *(void**)((char*)queueResourceWords + Enum_02037d88_1788);

        if (isGestureMenuActive != 0
            && func_ov017_0219a370(gameResources) != 0
            && IsQueueEmpty_02046b08((void**)queue) != 0
            && g_keyManager.TestKeysHeld(2) != 0
            && IsInPitfall_0203402c((struct Struct_0203402c*)partyMember) == 0
            && ((struct Struct_02037d88_6*)GetMessageWindow_020421a0())->unknown_1000_.isFrameVisible_9b1_ == 0) {

            unsigned char* party = (unsigned char*)GetParty_02010828((GameState*)gameState);

            void* gameState = GameState::GetInstance();
            short objectIndex = partyMember->objectIndex_4_;
            unsigned char ownPartyLeaderObjectIndex = GetOwnPartyLeaderObjectIndex_020100b0((GameState*)gameState);
            if (ownPartyLeaderObjectIndex == objectIndex) {
                int camera = GetFollowCamera_020100f8((char*)gameState);
                if (camera != 0) {
                    if (func_ov017_0219a370(gameResources) != 0) {
                        if (StartFollowCameraZoomIn_020a2c70((struct FollowCamera_02037d88_12*)camera) != 0) {
                            SetFlags04((GameResources*)gameResources, 0x80);
                        }
                    }
                }
            }

            int isGestureStarted = 0;
            if (g_keyManager.TestKeysPressed(0x40)) {
                signed char gestureId = party[0x2c8d];
                isGestureStarted = func_02052e44((struct Struct_02037d88*)partyMember, gestureId);
                partyMember->gestureDirection_260_ = 0;
            } else if (g_keyManager.TestKeysPressed(0x10)) {
                signed char gestureId = party[0x2c8f];
                isGestureStarted = func_02052e44((struct Struct_02037d88*)partyMember, gestureId);
                partyMember->gestureDirection_260_ = 2;
            } else if (g_keyManager.TestKeysPressed(0x20)) {
                signed char gestureId = party[0x2c8e];
                isGestureStarted = func_02052e44((struct Struct_02037d88*)partyMember, gestureId);
                partyMember->gestureDirection_260_ = 1;
            } else if (g_keyManager.TestKeysPressed(0x80)) {
                isGestureStarted = func_02052f44((struct Struct_02037d88_2*)partyMember, (signed char*)(party + 0x2c90), 4);
                partyMember->gestureDirection_260_ = 3;
            }

            if (isGestureStarted != 0) {
                char records[0xb0];
                GetBattleRecords_020ac4c0(records);
                func_020a06b0((struct Struct_02037d88_3*)records, 1);
                func_020a0140((struct Struct_02037d88_4*)(records + 0x68), 1);
                SetBattleRecords_020ac494(records);
                return;
            }
        } else {
            void* gameState = GameState::GetInstance();
            short objectIndex = partyMember->objectIndex_4_;
            unsigned char ownPartyLeaderObjectIndex = GetOwnPartyLeaderObjectIndex_020100b0((GameState*)gameState);
            if (ownPartyLeaderObjectIndex == objectIndex) {
                int camera = GetFollowCamera_020100f8((char*)gameState);
                if (camera != 0) {
                    unsigned char* zoom = (unsigned char*)camera + 0x2c4;
                    if (zoom != 0) {
                        unsigned char zoomState = zoom[0];
                        if (zoomState == 1) {
                            StartFollowCameraZoomOut_020a2c8c((unsigned char*)camera);
                        } else if (zoomState == 2) {
                            short zoomAmount = *(short*)(zoom + 2);
                            if (zoomAmount < 0x199) {
                                ClearFlags04((GameResources*)gameResources, 0x80);
                            }
                        }
                    }
                }
            }
        }

        partyMember->gestureDirection_260_ = -1;
        if (((Object3D*)partyMember)->GetFlag(0x1000000) == 0) {
            UpdateMovementFromInput_02038138(partyMember);
        }
        UpdateLadderAction_02038598(partyMember);
    }
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}

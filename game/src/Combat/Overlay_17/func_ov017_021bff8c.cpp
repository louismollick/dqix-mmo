#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

struct Party_02048150;
extern "C" int IsInParty_02086ef0(Party_02048150* party, int objectIndex);
extern "C" void* GetMessageWindow_020421a0(void);
extern "C" void* func_ov017_021b8478(void* arg0);
struct Queue_02038598_5;
extern "C" int IsTypeInQueue_02046b60(Queue_02038598_5* queue, int type);
extern "C" int IsQueueEmpty_02046b08(void** queue);
extern "C" int IsPerformingGesture_020535c8(signed char* gameObject);
extern "C" int IsControllable_02039820(void* object);
extern "C" int IsOnLadder_02039d7c(char* object);
extern "C" void func_ov017_021cf4b0(int arg0, int arg1);
extern "C" void ClearCallToArmsState_0200fb40(void* gameState);
extern "C" int* GetNoticeQueue_020936f8(void);
extern "C" void QueueNotice_02094030(int*, short, short, int);
struct Struct_ov017_021c0124;
extern "C" void func_ov017_021c0124(Struct_ov017_021c0124* arg0, unsigned char arg1);
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2* queue, QueueNode_0201bdac* node);

struct Struct_ov017_021bff8c {
#if defined(jpn)
    char unknown_0_[0x34ec];
#else
    char unknown1_0_[0x36fc];
#endif
    Queue_0201bdac_2* pTaskQueue_36fc_;
    char unknown_3700_[0x3718 - 0x3700];
    void* pBattleManager_3718_;
#if defined(jpn)
    char unknown_350c_[0x38fc - 0x350c];
#else
    char unknown_371c_[0x3b1c - 0x371c];
#endif
    Struct_ov017_021c0124* pCallToArmsTask_3b1c_;
};

// USA: StartCallToArms_ov017_021bff8c
extern "C" ARM void StartCallToArms_ov017_021bff8c(Struct_ov017_021bff8c* gameResources, unsigned char callerIndex) {
#if defined(jpn)
 enum {Enum_ov017_021bff8c_434=0x1a6,Enum_ov017_021bff8c_2456=0x868};
#else
 enum {Enum_ov017_021bff8c_434=0x1b2,Enum_ov017_021bff8c_2456=0x998};
#endif
    if (IsInParty_02086ef0((Party_02048150*)GetParty_02010828(GameState::GetInstance()), 0) == 0) {
        int isInSameBattle = 0;
        int isBusy = 0;
        GameState* gameState = GameState::GetInstance();
        GameObject* host = gameState->GetPartyMemberByIndex(0);
        GameObject* protagonist = gameState->GetProtagonist();
        char* messageWindow = (char*)GetMessageWindow_020421a0();
        Struct_ov017_021bff8c* resources = (Struct_ov017_021bff8c*)GetGameResources();
        void* battleManager = NULL;
        if (resources != NULL) {
            battleManager = resources->pBattleManager_3718_;
        }
        if (battleManager != NULL) {
            func_ov017_021b8478(battleManager);
        }
        unsigned short battleId = *(unsigned short*)((char*)protagonist + Enum_ov017_021bff8c_434);
        if (battleId != 0) {
            if (*(unsigned short*)((char*)host + Enum_ov017_021bff8c_434) == battleId) {
                isInSameBattle = 1;
            } else {
                isBusy = 1;
            }
        } else if (IsTypeInQueue_02046b60((Queue_02038598_5*)gameResources->pTaskQueue_36fc_, 3)) {
            isBusy = 1;
        }
        if (IsQueueEmpty_02046b08((void**)gameResources->pTaskQueue_36fc_) == 0) {
            isBusy = 1;
        } else if (IsPerformingGesture_020535c8((signed char*)protagonist) != 0) {
            isBusy = 1;
        } else if (IsControllable_02039820(protagonist) == 0) {
            isBusy = 1;
        } else if (*(int*)(messageWindow + Enum_ov017_021bff8c_2456) != 0) {
            isBusy = 1;
        } else if (IsOnLadder_02039d7c((char*)protagonist) != 0) {
            isBusy = 1;
        }
        unsigned char protagonistObjectIndex = protagonist->obj3D_.unknown_4_;
        if (isInSameBattle) {
            func_ov017_021cf4b0(protagonistObjectIndex, 5);
            ClearCallToArmsState_0200fb40(gameState);
            return;
        }
        if (isBusy) {
            func_ov017_021cf4b0(protagonistObjectIndex, 4);
            ClearCallToArmsState_0200fb40(gameState);
            return;
        }
        func_ov017_021cf4b0(protagonistObjectIndex, 1);
        QueueNotice_02094030(GetNoticeQueue_020936f8(), 0x2712, -1, callerIndex);
    }
    func_ov017_021c0124(gameResources->pCallToArmsTask_3b1c_, callerIndex);
    AppendToQueue_020469b4(gameResources->pTaskQueue_36fc_, (QueueNode_0201bdac*)gameResources->pCallToArmsTask_3b1c_);
}

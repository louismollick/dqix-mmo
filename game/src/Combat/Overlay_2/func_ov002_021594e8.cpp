#include "Resource/ActionDataTables.h"
#include "GameState/GameState.h"
#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define RG(u, j) (j)
#else
#define RG(u, j) (u)
#endif

struct SoundEffectManager_02108760;
struct PartyMember_02048350_2;
extern "C" void *FindActionData_02079e2c(char *actionTables, int actionId);
extern "C" GameObject *GetGameObjectByIndex_0200ff94(GameState *gameState, int index);
extern "C" int *func_0202ae18(void);
extern "C" void *__clear(void *arg0, int arg1);
extern "C" int GetPartyOrder_020114ec(char *gameState, void *outPartyOrder);
extern "C" void SpendMP_02048350(struct PartyMember_02048350_2 *member, int mpCost);
extern "C" int IsLocalWirelessOn_0202b7d8(int *wireless);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760 *manager, int soundEffectIndex, int handle);
extern "C" void InitFieldActionRequest_ov002_02157ce0(char *request);
extern "C" void ResetActionContext_ov002_021536e0(void *actionContext);
extern "C" int ApplyFieldActionEffects_ov002_021536ec(void *actionContext, void *request, int arg2);
extern "C" void func_ov016_0218b5c0(int arg0, int arg1);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(signed char memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);
extern "C" int gSoundEffectManager_02108760;

struct Struct_ov002_021594e8_3 {
    char *unknown_0_;
    int unknown_4_;
    unsigned int unknown_8_0_ : 8;
    unsigned int unknown_9_0_ : 2;
    unsigned int usableContexts_9_2_ : 2;
    unsigned int unknown_9_4_ : 20;
};
struct Struct_01ff91ac_26 {
    unsigned char unknown_0_[4];
    unsigned char unknown_4_;
    unsigned char unknown_5_;
};
struct Struct_ov002_021594e8 {
    short actionId_0_;
    signed char casterIndex_2_;
    unsigned char targetCount_3_;
    signed char unknown_4_[4];
    struct Struct_01ff91ac_26 unknown_8_[4];
    struct Struct_01ff91ac_26 unknown_20_[4];
    int unknown_38_;
};
struct Struct_ov002_021594e8_2 {
#if defined(jpn)
    char unknown_0_[0x1a80];
    int unknown_1bb8_;
    int unknown_1bbc_;
    char unknown_1a88_[0x1aee - 0x1a88];
#else
    char unknown1_0_[0x1bb8];
    int unknown_1bb8_;
    int unknown_1bbc_;
    char unknown_1bc0_[0x1c26 - 0x1bc0];
#endif
    short unknown_1c26_;
    short unknown_1c28_;
    short unknown_1c2a_;
};

// USA: CastHealAllSpell_ov002_021594e8
extern "C" ARM void CastHealAllSpell_ov002_021594e8(struct Struct_ov002_021594e8_2 *menu, short actionId, signed char casterIndex, int targetIndex) {
    struct Struct_ov002_021594e8 partyRequest;
    struct Struct_ov002_021594e8 targetRequest;
    unsigned char partyOrder[4];
    void *partyActionContext;
    void *targetActionContext;

    menu->unknown_1c26_                        = actionId;
    GameState *gameState                     = GameState::GetInstance();
    ActionTables_02108e10* actionTables                         = GetActionTables_020797dc();
    struct Struct_ov002_021594e8_3 *actionData = (struct Struct_ov002_021594e8_3 *) FindActionData_02079e2c((char*)actionTables, menu->unknown_1c26_);
    GameObject *caster                  = GetGameObjectByIndex_0200ff94(gameState, casterIndex);
    int *wireless                     = func_0202ae18();
    int isCastDone                         = 0;
    if (menu->unknown_1bb8_ == RG(0x17, 0x18)) {
        menu->unknown_1c28_  = 0x232d;
        menu->unknown_1c2a_ = 0x232b;
        int castResult   = 0;
        if (menu->unknown_1c26_ == 0x22) {
            InitFieldActionRequest_ov002_02157ce0((char *) &partyRequest);
            InitFieldActionRequest_ov002_02157ce0((char *) &partyRequest);
            struct Struct_ov002_021594e8_3 *partyActionData = (struct Struct_ov002_021594e8_3 *) FindActionData_02079e2c((char*)actionTables, menu->unknown_1c26_);
            if (partyActionData != NULL) {
                __clear(partyOrder, 4);
                int memberCount = GetPartyOrder_020114ec((char *) gameState, partyOrder);
                if (partyActionData->usableContexts_9_2_ & 1) {
                    partyRequest.actionId_0_    = menu->unknown_1c26_;
                    partyRequest.casterIndex_2_ = casterIndex;
                    partyRequest.targetCount_3_ = memberCount;
                    for (int i = 0; i < memberCount; i++) {
                        partyRequest.unknown_4_[i] = partyOrder[i];
                    }
                    ResetActionContext_ov002_021536e0(&partyActionContext);
                    partyActionContext = actionTables;
                    castResult = ApplyFieldActionEffects_ov002_021536ec(&partyActionContext, &partyRequest, 0);
                }
            }
        } else {
            struct Struct_ov002_021594e8_3 *targetActionData = (struct Struct_ov002_021594e8_3 *) FindActionData_02079e2c((char*)actionTables, menu->unknown_1c26_);
            if (targetActionData != NULL && (targetActionData->usableContexts_9_2_ & 1)) {
                func_ov016_0218b5c0(castResult, -1);
                InitFieldActionRequest_ov002_02157ce0((char *) &targetRequest);
                InitFieldActionRequest_ov002_02157ce0((char *) &targetRequest);
                targetRequest.actionId_0_     = menu->unknown_1c26_;
                targetRequest.casterIndex_2_  = casterIndex;
                targetRequest.targetCount_3_  = 1;
                targetRequest.unknown_4_[0] = targetIndex;
                ResetActionContext_ov002_021536e0(&targetActionContext);
                targetActionContext = actionTables;
                castResult  = ApplyFieldActionEffects_ov002_021536ec(&targetActionContext, &targetRequest, castResult);
            }
        }
        if (castResult != 0) {
            if (menu->unknown_1c26_ == 0x1f || menu->unknown_1c26_ == 0x1e || menu->unknown_1c26_ == 0x20 || menu->unknown_1c26_ == 0x21) {
                menu->unknown_1c2a_ = 0x2339;
                isCastDone     = 1;
            } else if (menu->unknown_1c26_ == 0x23) {
                menu->unknown_1c2a_ = 0x794c;
                isCastDone     = 1;
            } else if (menu->unknown_1c26_ == 0x22) {
                menu->unknown_1c2a_ = 0x2339;
                isCastDone     = 1;
            }
        }
        PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 0x64, 0);
        menu->unknown_1bb8_     = RG(0x26, 0x29);
        menu->unknown_1bbc_ = RG(0x17, 0x18);
    }
    if (isCastDone != 0) {
        SpendMP_02048350((struct PartyMember_02048350_2 *) caster, actionData->unknown_8_0_);
        if (IsLocalWirelessOn_0202b7d8(wireless) != 0) {
            QueuePartyMemberStatusPacket_ov017_021c9e00(casterIndex, 0, 0, 1);
        }
    }
}

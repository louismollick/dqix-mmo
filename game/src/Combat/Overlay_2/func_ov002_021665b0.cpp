#include "Resource/ActionDataTables.h"
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Input/Input.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_ov002_021665b0_3 {
    int statusFlags_0_;
    unsigned short currHP_4_;
    short currMP_6_;
};

struct Struct_ov002_021665b0_5 {
    char unknown_0_[0x30];
    unsigned short maxHP_30_;
};

struct Struct_ov002_021665b0_7 {
#if defined(jpn)
    char unknown_0_[0x8b8];
#else
    char unknown1_0_[0x950];
#endif
    int vocation_950_;
};

struct Struct_ov002_021665b0_8 {
    char unknown_0_[0x130];
    Struct_ov002_021665b0_3* pStatus_130_;
    Struct_ov002_021665b0_5* pBaseStats_134_;
#if defined(jpn)
    char unknown_138_[0x144 - 0x138];
#else
    char unknown1_138_[0x150 - 0x138];
#endif
    Struct_ov002_021665b0_7* pPartyMemberData_150_;
};

struct Struct_ov002_021665b0_9 {
    char unknown_0_[0x78];
    unsigned int : 30;
    unsigned int unknown_7b_6_ : 1;
    unsigned int : 1;
};

struct Struct_ov002_021665b0_10 {
    int unknown_0_;
    int unknown_4_;
    unsigned int mpCost_8_0_ : 8;
    unsigned int : 6;
    unsigned int damageId_9_6_ : 8;
    unsigned int : 10;
};

struct Struct_ov002_021665b0_11 {
    short amount_0_;
    short actionId_2_;
};

struct Struct_ov002_021665b0 {
    signed char memberIndex_0_;
    signed char healSpellCount_1_;
};

struct Struct_ov002_021665b0_2 {
#if defined(jpn)
    char unknown_0_[0x1a80];
    int activeWindowId_1bb8_;
    int nextWindowId_1bbc_;
    int step_1bc0_;
    char unknown_1a8c_[0x1ae8 - 0x1a8c];
    signed char holderIndex_1c20_;
    signed char targetIndex_1c21_;
    char unknown_1aea_[0x1aee - 0x1aea];
    short actionId_1c26_;
    short messageId_1c28_;
    short secondMessageId_1c2a_;
    char unknown_1af4_[0x1b14 - 0x1af4];
#else
    char unknown1_0_[0x1bb8];
    int activeWindowId_1bb8_;
    int nextWindowId_1bbc_;
    int step_1bc0_;
    char unknown_1bc4_[0x1c20 - 0x1bc4];
    signed char holderIndex_1c20_;
    signed char targetIndex_1c21_;
    char unknown_1c22_[0x1c26 - 0x1c22];
    short actionId_1c26_;
    short messageId_1c28_;
    short secondMessageId_1c2a_;
    char unknown_1c2c_[0x1c50 - 0x1c2c];
#endif
    int memberListCount_1c50_;
    int memberList_1c54_[12];
    char unknown_1c84_[2];
    short maxHPs_1c86_[4];
    short currHPs_1c8e_[4];
    Struct_ov002_021665b0_11 spellHeals_1c96_[5];
    short chosenActionId_1caa_;
    signed char casterRank_1cac_;
    signed char cureCasterRank_1cad_;
    signed char healAllStep_1cae_;
    signed char messageState_1caf_;
    signed char targetListIndex_1cb0_;
    unsigned char hasCastOnTarget_1cb1_;
    Struct_ov002_021665b0 rankedCasters_1cb2_[4];
    signed char healSpellCounts_1cba_[4];
    unsigned char isPoisoned_1cbe_[4];
};

struct Struct_ov002_021665b0_4 {
    unsigned short actionId_0_;
    signed char casterIndex_2_;
    signed char unknown_3_;
    signed char targetIndex_4_;
    char unknown_5_[0x3c - 5];
};

struct Struct_ov002_021665b0_6 {
    unsigned short score_0_;
    unsigned short memberIndex_2_;
};

extern "C" void InitFieldActionRequest_ov002_02157ce0(char*);
extern "C" void func_ov002_0215b814(Struct_ov002_021665b0_2* arg0);
extern "C" Struct_ov002_021665b0_8* GetGameObjectByIndex_0200ff94(GameState* gameState, int index);
extern "C" Struct_ov002_021665b0_9* func_02053c6c(unsigned char*);
extern "C" int func_02083bc0(unsigned char*, int);
extern "C" int IsSpellAvailableInVocation_0209ac28(char* table, Struct_ov002_021665b0_8* partyMemberBase, int spellId);
extern "C" Struct_ov002_021665b0_10* FindActionData_02079e2c(char*, int);
struct Struct_02048448_2;
extern "C" int func_02048448(Struct_02048448_2*, int);
extern "C" void __clear(void* arg0, int arg1);
extern "C" void ResetActionContext_ov002_021536e0(char** actionContext);
extern "C" void* FindActionDamageData_02079ee0(void*, int);
extern "C" short RollFieldRestoreAmount_ov002_021538e4(char** actionContext, Struct_ov002_021665b0_10* actionData, void* damageData, int casterIndex);
extern "C" void CastHealAllSpell_ov002_021594e8(Struct_ov002_021665b0_2* menu, int actionId, int casterIndex, int targetIndex);
extern "C" char* GetMessageWindow_020421a0(void);
struct TextWindowManager_0205da38;
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);
extern "C" int HitTestCursorWindowTouch_0205d97c(char* windowManager);
extern "C" int IsCancelPressed_ov002_02161b48(char*, int);
extern "C" void ResetMessageWindow_02043204(char* window);
struct TextWindowManager_0205def8;
extern "C" void SetTextWindowVisible_0205def8(TextWindowManager_0205def8*, int, int);
extern "C" void func_ov016_0218b5c0(int arg0, int arg1);
extern "C" void RequestPartyMemberPanelRedraw_ov017_0218b5f8(int memberIndex);

#if defined(jpn)
#define SPELLS_021665b0 0x227c
#define LIST_021665b0 0xe20
#define CTL_FLAG_021665b0 0x17fb
#define NEXT_IDLE_021665b0 0x18
#define NEXT_BACK_021665b0 0x16
#define NEXT_MENU_021665b0 0x2e
#define FLAG_KEY_021665b0 0x2c
#define NEXT_NONE_021665b0 0x29
#else
#define SPELLS_021665b0 0x2444
#define LIST_021665b0 0xec8
#define CTL_FLAG_021665b0 0x19ca
#define NEXT_IDLE_021665b0 0x17
#define NEXT_BACK_021665b0 0x15
#define NEXT_MENU_021665b0 0x2b
#define FLAG_KEY_021665b0 0x29
#define NEXT_NONE_021665b0 0x26
#endif

// USA: UpdateHealAll_ov002_021665b0
extern "C" ARM void UpdateHealAll_ov002_021665b0(Struct_ov002_021665b0_2* menu) {
    GameState* gameState = GameState::GetInstance();
    Struct_ov002_021665b0_4 request;
    Struct_ov002_021665b0_9* memberData;
    Struct_ov002_021665b0_8* member;
    InitFieldActionRequest_ov002_02157ce0((char*)&request);
    ActionTables_02108e10* actionTables = GetActionTables_020797dc();
    signed char memberCount = menu->memberListCount_1c50_ - 1;
    short* maxHPs = menu->maxHPs_1c86_;
    short* currHPs = menu->currHPs_1c8e_;
    signed char* healSpellCounts = menu->healSpellCounts_1cba_;
    unsigned char* isPoisoned = menu->isPoisoned_1cbe_;
    signed char healAllStep = menu->healAllStep_1cae_;
    Struct_ov002_021665b0_8* memberBase;

    if (healAllStep == 0) {
        unsigned short missingHPs[4];
        int memberIndex;
        func_ov002_0215b814(menu);
        menu->hasCastOnTarget_1cb1_ = 0;
        menu->healAllStep_1cae_ = 1;
        menu->messageId_1c28_ = -1;
        menu->secondMessageId_1c2a_ = -1;
        for (int i = 0; i < 4; i++) {
            maxHPs[i] = 0;
            currHPs[i] = 0;
            isPoisoned[i] = 0;
            healSpellCounts[i] = 0;
            menu->rankedCasters_1cb2_[i].memberIndex_0_ = -1;
            missingHPs[i] = 0;
            menu->rankedCasters_1cb2_[i].healSpellCount_1_ = -1;
        }
        memset(menu->spellHeals_1c96_, -1, sizeof(menu->spellHeals_1c96_));
        int isHealPossible = 0;
        for (int i = 0; i < memberCount; i++) {
            memberIndex = menu->memberList_1c54_[i];
            member = GetGameObjectByIndex_0200ff94(gameState, memberIndex);
            if (member == NULL) {
                continue;
            }
            memberBase = (Struct_ov002_021665b0_8*)GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
            if (memberBase == NULL) {
                continue;
            }
            memberData = func_02053c6c((unsigned char*)memberBase);
            if (memberData == NULL) {
                continue;
            }
            maxHPs[memberIndex] = memberBase->pBaseStats_134_->maxHP_30_;
            currHPs[memberIndex] = memberBase->pStatus_130_->currHP_4_;
            missingHPs[memberIndex] = maxHPs[memberIndex] - currHPs[memberIndex];
            if (member->pStatus_130_->statusFlags_0_ & 2) {
                isPoisoned[memberIndex] = 1;
            }
            if (member->pStatus_130_->statusFlags_0_ & 1) {
                continue;
            }
            for (int spellId = 0x1a; spellId < 0x1f; spellId++) {
                if (func_02083bc0((unsigned char*)memberData, spellId) && IsSpellAvailableInVocation_0209ac28((char*)menu + SPELLS_021665b0, memberBase, spellId)) {
                    if (memberBase->pStatus_130_->currMP_6_ >= 2) {
                        healSpellCounts[memberIndex]++;
                    }
                }
            }
        }
        int hasTreatableMember = 0;
        for (int i = 0; i < memberCount; i++) {
            memberIndex = menu->memberList_1c54_[i];
            if ((Struct_ov002_021665b0_8*)GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex) == NULL) {
                continue;
            }
            member = GetGameObjectByIndex_0200ff94(gameState, memberIndex);
            if (member == NULL) {
                continue;
            }
            if (member->pStatus_130_->statusFlags_0_ & 1) {
                continue;
            }
            if (missingHPs[memberIndex] != 0) {
                for (int j = 0; j < memberCount; j++) {
                    int healerIndex = menu->memberList_1c54_[j];
                    if ((Struct_ov002_021665b0_8*)GetPartyMemberBaseByIndex_0200ff1c(gameState, healerIndex) != NULL && currHPs[healerIndex] > 0 && healSpellCounts[healerIndex] > 0) {
                        hasTreatableMember = 1;
                        break;
                    }
                }
            }
            if (isPoisoned[memberIndex] != 0) {
                for (int j = 0; j < memberCount; j++) {
                    int curerIndex = menu->memberList_1c54_[j];
                    Struct_ov002_021665b0_8* curerBase = (Struct_ov002_021665b0_8*)GetPartyMemberBaseByIndex_0200ff1c(gameState, curerIndex);
                    if (curerBase == NULL) {
                        continue;
                    }
                    Struct_ov002_021665b0_9* curerData = func_02053c6c((unsigned char*)curerBase);
                    if (curerData == NULL) {
                        continue;
                    }
                    if (currHPs[curerIndex] <= 0) {
                        continue;
                    }
                    if (!func_02083bc0((unsigned char*)curerData, 0x20)) {
                        continue;
                    }
                    Struct_ov002_021665b0_8* curer = GetGameObjectByIndex_0200ff94(gameState, curerIndex);
                    if (func_02048448((Struct_02048448_2*)curer, (unsigned short)FindActionData_02079e2c((char*)actionTables, (short)0x23)->mpCost_8_0_)) {
                        hasTreatableMember = 1;
                        break;
                    }
                }
            }
            if (hasTreatableMember) {
                break;
            }
        }
        if (hasTreatableMember) {
            isHealPossible = 1;
        }
        if (!isHealPossible) {
            menu->healAllStep_1cae_ = 5;
            menu->messageState_1caf_ = 2;
        }
    } else if (healAllStep == 1) {
        Struct_ov002_021665b0_6 casterScores[4];
        Struct_ov002_021665b0_6 var28[4];
        menu->healAllStep_1cae_ = 2;
        __clear(casterScores, sizeof(casterScores));
        __clear(var28, sizeof(var28));
        Struct_ov002_021665b0_6* casterScore;
        for (int i = 0; i < memberCount; i++) {
            int candidateIndex = menu->memberList_1c54_[i];
            casterScore = &casterScores[i];
            casterScore->memberIndex_2_ = candidateIndex;
            Struct_ov002_021665b0_8* candidate = GetGameObjectByIndex_0200ff94(gameState, candidateIndex);
            if (candidate == NULL) {
                continue;
            }
            memberBase = (Struct_ov002_021665b0_8*)GetPartyMemberBaseByIndex_0200ff1c(gameState, candidateIndex);
            if (memberBase == NULL) {
                continue;
            }
            memberData = func_02053c6c((unsigned char*)memberBase);
            if (memberData == NULL) {
                continue;
            }
            unsigned char vocation = memberBase->pPartyMemberData_150_->vocation_950_;
            if (candidate->pStatus_130_->statusFlags_0_ & 1) {
                continue;
            }
            int isNotHealer = 0;
            switch (vocation) {
            case 2:
                casterScore->score_0_ += 10;
                break;
            case 10:
                casterScore->score_0_ += 8;
                break;
            case 6:
            case 9:
            case 11:
                casterScore->score_0_ += 5;
                break;
            case 5:
            case 12:
                casterScore->score_0_ += 3;
                break;
            default:
                isNotHealer = 1;
                break;
            }
            if (isNotHealer) {
                continue;
            }
            if ((unsigned short)memberData->unknown_7b_6_) {
                casterScore->score_0_ += 5;
            }
            casterScore->score_0_ = casterScore->score_0_ + healSpellCounts[candidateIndex] * 4;
            if (func_02083bc0((unsigned char*)memberData, 0x1f)) {
                if (IsSpellAvailableInVocation_0209ac28((char*)menu + SPELLS_021665b0, memberBase, 0x1f)) {
                    casterScore->score_0_ += 200;
                }
            } else if (func_02083bc0((unsigned char*)memberData, 0x1e)) {
                if (IsSpellAvailableInVocation_0209ac28((char*)menu + SPELLS_021665b0, memberBase, 0x1e)) {
                    casterScore->score_0_ += 100;
                }
            }
        }
        for (int i = 0; i < 4; i++) {
            for (int j = 3; j > i; j--) {
                unsigned short upperScore = casterScores[j - 1].score_0_;
                unsigned short lowerScore = casterScores[j].score_0_;
                if (lowerScore > upperScore) {
                    unsigned char movedMemberIndex = casterScores[j].memberIndex_2_;
                    casterScores[j].score_0_ = upperScore;
                    casterScores[j].memberIndex_2_ = casterScores[j - 1].memberIndex_2_;
                    casterScores[j - 1].score_0_ = lowerScore;
                    casterScores[j - 1].memberIndex_2_ = movedMemberIndex;
                }
            }
        }
        for (int i = 0; i < 4; i++) {
            if (casterScores[i].score_0_ == 0) {
                break;
            }
            unsigned char rankedMemberIndex = casterScores[i].memberIndex_2_;
            menu->rankedCasters_1cb2_[i].memberIndex_0_ = rankedMemberIndex;
            menu->rankedCasters_1cb2_[i].healSpellCount_1_ = healSpellCounts[rankedMemberIndex];
        }
    } else if (healAllStep == 2) {
        menu->healAllStep_1cae_ = 3;
        for (int i = 0; i < 5; i++) {
            menu->spellHeals_1c96_[i].amount_0_ = -1;
            menu->spellHeals_1c96_[i].actionId_2_ = -1;
        }
        InitFieldActionRequest_ov002_02157ce0((char*)&request);
        request.targetIndex_4_ = menu->memberList_1c54_[menu->targetListIndex_1cb0_];
        request.casterIndex_2_ = menu->rankedCasters_1cb2_[menu->casterRank_1cac_].memberIndex_0_;
        menu->holderIndex_1c20_ = menu->rankedCasters_1cb2_[menu->casterRank_1cac_].memberIndex_0_;
        int isCasterValid = 0;
        if (request.casterIndex_2_ >= 0 && request.casterIndex_2_ <= 3) {
            isCasterValid = 1;
        }
        if (!isCasterValid) {
            menu->healAllStep_1cae_ = 2;
            menu->casterRank_1cac_ = menu->casterRank_1cac_ + 1;
            if (memberCount <= menu->casterRank_1cac_) {
                menu->healAllStep_1cae_ = 5;
                menu->messageState_1caf_ = 1;
                menu->messageId_1c28_ = -1;
            }
            return;
        }
        Struct_ov002_021665b0_8* casterBase = (Struct_ov002_021665b0_8*)GetPartyMemberBaseByIndex_0200ff1c(gameState, request.casterIndex_2_);
        if (casterBase->pStatus_130_->statusFlags_0_ & 1) {
            menu->healAllStep_1cae_ = 2;
            menu->casterRank_1cac_ = menu->casterRank_1cac_ + 1;
            if (memberCount <= menu->casterRank_1cac_) {
                menu->healAllStep_1cae_ = 5;
                menu->messageState_1caf_ = 2;
                menu->messageId_1c28_ = -1;
            }
            return;
        }
        char* actionContext;
        ResetActionContext_ov002_021536e0(&actionContext);
        actionContext = (char*)actionTables;
        int healSpellId;
        int healSpellIndex;
        for (healSpellIndex = 0, healSpellId = 0x1a; healSpellIndex < 5; healSpellIndex++, healSpellId++) {
            menu->spellHeals_1c96_[healSpellIndex].amount_0_ = 0;
            menu->spellHeals_1c96_[healSpellIndex].actionId_2_ = 0;
            if (!func_02083bc0((unsigned char*)(func_02053c6c((unsigned char*)casterBase)), healSpellId)) {
                continue;
            }
            if (!IsSpellAvailableInVocation_0209ac28((char*)menu + SPELLS_021665b0, casterBase, healSpellId)) {
                continue;
            }
            if (casterBase->pStatus_130_->currMP_6_ < 2) {
                continue;
            }
            request.actionId_0_ = healSpellIndex + 0x1e;
            Struct_ov002_021665b0_10* healActionData = FindActionData_02079e2c((char*)actionTables, (short)request.actionId_0_);
            void* damageData = FindActionDamageData_02079ee0((char*)actionTables, healActionData->damageId_9_6_);
            menu->spellHeals_1c96_[healSpellIndex].amount_0_ = RollFieldRestoreAmount_ov002_021538e4(&actionContext, healActionData, damageData, request.casterIndex_2_);
            menu->spellHeals_1c96_[healSpellIndex].actionId_2_ = request.actionId_0_;
        }
    } else if (healAllStep == 3) {
        menu->healAllStep_1cae_ = 4;
        menu->messageId_1c28_ = -1;
        menu->secondMessageId_1c2a_ = -1;
        menu->chosenActionId_1caa_ = 0x1e;
        short healAmount;
        short morehealAmount;
        unsigned char isSpellSettled;
        int casterIndex;
        int missingHP;
        int targetIndex = menu->memberList_1c54_[menu->targetListIndex_1cb0_];
        menu->targetIndex_1c21_ = targetIndex;
        for (int i = 0; i < memberCount; i++) {
            signed char refreshedIndex = menu->memberList_1c54_[i];
            Struct_ov002_021665b0_8* refreshedMember = (Struct_ov002_021665b0_8*)GetPartyMemberBaseByIndex_0200ff1c(gameState, refreshedIndex);
            if (refreshedMember != NULL) {
                currHPs[refreshedIndex] = refreshedMember->pStatus_130_->currHP_4_;
            }
        }
        missingHP = (unsigned short)(maxHPs[targetIndex] - currHPs[targetIndex]);
        int isSpellChosen = 0;
        unsigned char cureCasterRank = 0;
        if (isPoisoned[targetIndex] == 1) {
            while (cureCasterRank < memberCount) {
                Struct_ov002_021665b0_8* cureCasterBase = (Struct_ov002_021665b0_8*)GetPartyMemberBaseByIndex_0200ff1c(gameState, menu->rankedCasters_1cb2_[cureCasterRank].memberIndex_0_);
                if (cureCasterBase == NULL) {
                    cureCasterRank++;
                    continue;
                }
                Struct_ov002_021665b0_9* cureCasterData = func_02053c6c((unsigned char*)cureCasterBase);
                if (cureCasterData == NULL) {
                    cureCasterRank++;
                    continue;
                }
                if (GetGameObjectByIndex_0200ff94(gameState, menu->rankedCasters_1cb2_[cureCasterRank].memberIndex_0_)->pStatus_130_->statusFlags_0_ & 1) {
                    cureCasterRank++;
                    continue;
                }
                if (func_02083bc0((unsigned char*)cureCasterData, 0x20)) {
                    if (!IsSpellAvailableInVocation_0209ac28((char*)menu + SPELLS_021665b0, cureCasterBase, 0x20)) {
                        cureCasterRank++;
                        continue;
                    }
                    request.actionId_0_ = 0x23;
                    Struct_ov002_021665b0_10* cureActionData = FindActionData_02079e2c((char*)actionTables, (short)request.actionId_0_);
                    Struct_ov002_021665b0_8* cureCaster = GetGameObjectByIndex_0200ff94(gameState, menu->rankedCasters_1cb2_[cureCasterRank].memberIndex_0_);
                    if (!func_02048448((Struct_02048448_2*)cureCaster, (unsigned short)cureActionData->mpCost_8_0_)) {
                        cureCasterRank++;
                        continue;
                    }
                    menu->chosenActionId_1caa_ = request.actionId_0_;
                    isSpellChosen = 1;
                    menu->hasCastOnTarget_1cb1_ = 1;
                    break;
                }
                cureCasterRank++;
            }
        }
        if (isSpellChosen) {
            menu->cureCasterRank_1cad_ = cureCasterRank;
            CastHealAllSpell_ov002_021594e8(menu, menu->chosenActionId_1caa_, menu->rankedCasters_1cb2_[cureCasterRank].memberIndex_0_, targetIndex);
            Struct_ov002_021665b0_8* curedMemberBase = (Struct_ov002_021665b0_8*)GetPartyMemberBaseByIndex_0200ff1c(gameState, targetIndex);
            Struct_ov002_021665b0_8* curedMember = GetGameObjectByIndex_0200ff94(gameState, targetIndex);
            currHPs[targetIndex] = curedMemberBase->pStatus_130_->currHP_4_;
            if (!(curedMember->pStatus_130_->statusFlags_0_ & 2)) {
                isPoisoned[targetIndex] = 0;
            }
            menu->healAllStep_1cae_ = 6;
            return;
        }
        casterIndex = menu->rankedCasters_1cb2_[menu->casterRank_1cac_].memberIndex_0_;
        signed char casterSpellCount = menu->rankedCasters_1cb2_[menu->casterRank_1cac_].healSpellCount_1_;
        menu->holderIndex_1c20_ = casterIndex;
        Struct_ov002_021665b0_8* target = GetGameObjectByIndex_0200ff94(gameState, targetIndex);
        if (casterSpellCount == 0) {
            menu->casterRank_1cac_ = menu->casterRank_1cac_ + 1;
            menu->healAllStep_1cae_ = 2;
            if (memberCount <= menu->casterRank_1cac_) {
                menu->healAllStep_1cae_ = 5;
                if (menu->hasCastOnTarget_1cb1_ == 0) {
                    menu->messageState_1caf_ = 2;
                }
            }
            return;
        }
        if (target->pStatus_130_->statusFlags_0_ & 1) {
            menu->healAllStep_1cae_ = 2;
            menu->targetListIndex_1cb0_ = menu->targetListIndex_1cb0_ + 1;
            if (memberCount <= menu->targetListIndex_1cb0_) {
                menu->healAllStep_1cae_ = 5;
                if (menu->hasCastOnTarget_1cb1_ == 0) {
                    menu->messageState_1caf_ = 2;
                }
            }
            return;
        }
        if (isPoisoned[targetIndex] == 1 && memberCount <= menu->targetListIndex_1cb0_) {
            menu->healAllStep_1cae_ = 5;
            if (menu->hasCastOnTarget_1cb1_ == 0) {
                menu->messageState_1caf_ = 2;
            }
            return;
        }
        if (missingHP == 0) {
            menu->healAllStep_1cae_ = 2;
            menu->targetListIndex_1cb0_ = menu->targetListIndex_1cb0_ + 1;
            if (memberCount <= menu->targetListIndex_1cb0_) {
                menu->healAllStep_1cae_ = 5;
                if (menu->hasCastOnTarget_1cb1_ == 0) {
                    menu->messageState_1caf_ = 2;
                }
            }
            return;
        }
        Struct_ov002_021665b0_8* activeCasterBase = (Struct_ov002_021665b0_8*)GetPartyMemberBaseByIndex_0200ff1c(gameState, casterIndex);
        if (func_02083bc0((unsigned char*)(func_02053c6c((unsigned char*)activeCasterBase)), 0x1e) && menu->spellHeals_1c96_[4].actionId_2_ > 0) {
            request.actionId_0_ = 0x22;
            if (func_02048448((Struct_02048448_2*)activeCasterBase, (unsigned short)FindActionData_02079e2c((char*)actionTables, (short)0x22)->mpCost_8_0_)) {
                healAmount = menu->spellHeals_1c96_[0].amount_0_;
                short midhealAmount = menu->spellHeals_1c96_[1].amount_0_;
                morehealAmount = menu->spellHeals_1c96_[2].amount_0_;
                short multihealAmount = menu->spellHeals_1c96_[4].amount_0_;
                int fullhealActionId = menu->spellHeals_1c96_[3].actionId_2_;
                signed char aboveHealCount = 0;
                signed char aboveMidhealCount = 0;
                signed char belowMultihealCount = 0;
                for (unsigned char i = 0; i < memberCount; i++) {
                    signed char woundedIndex = menu->memberList_1c54_[i];
                    short woundedCurrHP = currHPs[woundedIndex];
                    if (woundedCurrHP <= 0) {
                        continue;
                    }
                    unsigned short woundedMissingHP = maxHPs[woundedIndex] - woundedCurrHP;
                    if (woundedMissingHP == 0) {
                        continue;
                    }
                    if (woundedMissingHP < midhealAmount) {
                        continue;
                    }
                    if (midhealAmount >= multihealAmount) {
                        continue;
                    }
                    if (healAmount < woundedMissingHP) {
                        aboveHealCount++;
                    }
                    if (midhealAmount < woundedMissingHP) {
                        aboveMidhealCount++;
                    }
                    if (morehealAmount <= 0) {
                        continue;
                    }
                    if (woundedMissingHP < multihealAmount * 2) {
                        belowMultihealCount++;
                    }
                }
                if (fullhealActionId > 0) {
                    for (unsigned char i = 0; i < memberCount; i++) {
                        signed char checkedIndex = menu->memberList_1c54_[i];
                        short checkedCurrHP = currHPs[checkedIndex];
                        if (checkedCurrHP <= 0) {
                            continue;
                        }
                        unsigned short checkedMissingHP = maxHPs[checkedIndex] - checkedCurrHP;
                        if (checkedMissingHP == 0) {
                            continue;
                        }
                        if (multihealAmount * 6 >= checkedMissingHP) {
                            continue;
                        }
                        aboveHealCount--;
                        aboveMidhealCount--;
                        belowMultihealCount--;
                    }
                }
                if (aboveHealCount == 4 || aboveMidhealCount >= 4 || belowMultihealCount >= 4) {
                    menu->chosenActionId_1caa_ = 0x22;
                    isSpellChosen = 1;
                }
            }
        }
        if (isSpellChosen) {
            CastHealAllSpell_ov002_021594e8(menu, menu->chosenActionId_1caa_ = 0x22, casterIndex, 0);
            for (int i = 0; i < memberCount; i++) {
                unsigned char healedIndex = menu->memberList_1c54_[i];
                Struct_ov002_021665b0_8* healedMember = (Struct_ov002_021665b0_8*)GetPartyMemberBaseByIndex_0200ff1c(gameState, healedIndex);
                if (healedMember != NULL) {
                    currHPs[healedIndex] = healedMember->pStatus_130_->currHP_4_;
                }
            }
            menu->healAllStep_1cae_ = 6;
            return;
        }
        if (missingHP <= menu->spellHeals_1c96_[0].amount_0_) {
            if (!isSpellChosen) {
                isSpellChosen = 1;
                menu->chosenActionId_1caa_ = menu->spellHeals_1c96_[0].actionId_2_;
            }
        }
        if (!isSpellChosen) {
            if (missingHP < menu->spellHeals_1c96_[1].amount_0_) {
                isSpellChosen = 1;
                menu->chosenActionId_1caa_ = menu->spellHeals_1c96_[1].actionId_2_;
            }
        }
        if (!isSpellChosen) {
            if (missingHP < menu->spellHeals_1c96_[1].amount_0_ * 2) {
                isSpellChosen = 1;
                menu->chosenActionId_1caa_ = menu->spellHeals_1c96_[1].actionId_2_;
            } else if (missingHP < menu->spellHeals_1c96_[2].amount_0_) {
                isSpellChosen = 1;
                menu->chosenActionId_1caa_ = menu->spellHeals_1c96_[2].actionId_2_;
            }
        }
        if (!isSpellChosen) {
            if (missingHP < menu->spellHeals_1c96_[2].amount_0_ * 3) {
                isSpellChosen = 1;
                menu->chosenActionId_1caa_ = menu->spellHeals_1c96_[2].actionId_2_;
            } else if (menu->spellHeals_1c96_[3].actionId_2_ != 0) {
                menu->chosenActionId_1caa_ = menu->spellHeals_1c96_[3].actionId_2_;
                isSpellChosen = 1;
            }
        }
        if (!isSpellChosen && menu->spellHeals_1c96_[0].actionId_2_ != 0) {
            for (int i = 3; i >= 0; i--) {
                if (menu->spellHeals_1c96_[i].amount_0_ != 0) {
                    menu->chosenActionId_1caa_ = menu->spellHeals_1c96_[i].actionId_2_;
                    break;
                }
            }
        }
        isSpellSettled = 0;
        while (!isSpellSettled) {
            Struct_ov002_021665b0_10* chosenActionData = FindActionData_02079e2c((char*)actionTables, (short)menu->chosenActionId_1caa_);
            Struct_ov002_021665b0_8* caster = GetGameObjectByIndex_0200ff94(gameState, casterIndex);
            if (caster == NULL || chosenActionData == NULL) {
                continue;
            }
            if (func_02048448((Struct_02048448_2*)caster, (unsigned short)chosenActionData->mpCost_8_0_) == 0) {
                menu->chosenActionId_1caa_--;
                if (menu->chosenActionId_1caa_ < 0x1e) {
                    menu->casterRank_1cac_++;
                    menu->healAllStep_1cae_ = 2;
                    if (memberCount <= menu->casterRank_1cac_) {
                        menu->healAllStep_1cae_ = 5;
                        menu->messageState_1caf_ = 1;
                        menu->messageId_1c28_ = -1;
                    }
                    isSpellSettled = 1;
                }
            } else {
                isSpellSettled = 1;
            }
        }
    } else if (healAllStep == 4) {
        int castTargetIndex = menu->memberList_1c54_[menu->targetListIndex_1cb0_];
        CastHealAllSpell_ov002_021594e8(menu, menu->chosenActionId_1caa_, menu->rankedCasters_1cb2_[menu->casterRank_1cac_].memberIndex_0_, castTargetIndex);
        Struct_ov002_021665b0_8* castTargetBase = (Struct_ov002_021665b0_8*)GetPartyMemberBaseByIndex_0200ff1c(gameState, castTargetIndex);
        Struct_ov002_021665b0_8* castTarget = GetGameObjectByIndex_0200ff94(gameState, castTargetIndex);
        currHPs[castTargetIndex] = castTargetBase->pStatus_130_->currHP_4_;
        if (!(castTarget->pStatus_130_->statusFlags_0_ & 2)) {
            isPoisoned[castTargetIndex] = 0;
        }
        menu->hasCastOnTarget_1cb1_ = 1;
        menu->healAllStep_1cae_ = 6;
    } else if (healAllStep == 5) {
        int isWindowChanged = 0;
        menu->casterRank_1cac_ = 0;
        menu->targetListIndex_1cb0_ = 0;
        menu->actionId_1c26_ = -1;
        menu->activeWindowId_1bb8_ = NEXT_IDLE_021665b0;
        menu->nextWindowId_1bbc_ = NEXT_IDLE_021665b0;
        menu->step_1bc0_ = isWindowChanged;
        char* messageWindow = GetMessageWindow_020421a0();
        if (menu->hasCastOnTarget_1cb1_ == 0 && menu->messageState_1caf_ == 1) {
            menu->messageState_1caf_ = 2;
        }
        signed char messageState = menu->messageState_1caf_;
        if (!(messageState != 0 && messageState != 1)) {
            messageWindow[CTL_FLAG_021665b0] = 0;
            int isConfirmKeyPressed = g_keyManager.TestKeysPressed(0x601);
            int isConfirmed = (isConfirmKeyPressed | IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)((char*)menu + LIST_021665b0), 0x14)) ? 1 : 0;
            int isCursorWindowTouched = HitTestCursorWindowTouch_0205d97c((char*)menu + LIST_021665b0) == 1 ? 1 : 0;
            int isCancelPressed = IsCancelPressed_ov002_02161b48((char*)menu, 1);
            int isDirectionKeyPressed = g_keyManager.TestKeysPressed(0xf0);
            if (isCursorWindowTouched | (isCancelPressed | (isConfirmed | (isDirectionKeyPressed | g_keyManager.TestKeysPressed(0x100))))) {
                ResetMessageWindow_02043204(messageWindow);
                menu->activeWindowId_1bb8_ = NEXT_BACK_021665b0;
                menu->nextWindowId_1bbc_ = NEXT_MENU_021665b0;
                SetTextWindowVisible_0205def8((TextWindowManager_0205def8*)((char*)menu + LIST_021665b0), 1, FLAG_KEY_021665b0);
                menu->messageState_1caf_ = 0;
                menu->messageId_1c28_ = -1;
                menu->secondMessageId_1c2a_ = -1;
                menu->healAllStep_1cae_ = 0;
                menu->hasCastOnTarget_1cb1_ = 0;
                isWindowChanged = 1;
            } else if (g_keyManager.TestKeysPressed(0x800)) {
                ResetMessageWindow_02043204(messageWindow);
                menu->activeWindowId_1bb8_ = NEXT_MENU_021665b0;
                menu->nextWindowId_1bbc_ = NEXT_MENU_021665b0;
                menu->messageState_1caf_ = 0;
                menu->messageId_1c28_ = -1;
                menu->secondMessageId_1c2a_ = -1;
                menu->healAllStep_1cae_ = 0;
                menu->hasCastOnTarget_1cb1_ = 0;
                isWindowChanged = 1;
            }
        } else if (messageState == 2) {
            menu->messageId_1c28_ = 0x232b;
            menu->activeWindowId_1bb8_ = NEXT_NONE_021665b0;
            menu->nextWindowId_1bbc_ = NEXT_IDLE_021665b0;
            menu->messageState_1caf_ = 4;
            isWindowChanged = 1;
        }
        if (isWindowChanged) {
            func_ov016_0218b5c0(1, -1);
            RequestPartyMemberPanelRedraw_ov017_0218b5f8(-1);
        }
    } else if (healAllStep == 6) {
        menu->healAllStep_1cae_ = 3;
        signed char targetListIndex = menu->targetListIndex_1cb0_;
        int checkedTargetIndex = menu->memberList_1c54_[targetListIndex];
        if (currHPs[checkedTargetIndex] == maxHPs[checkedTargetIndex] && isPoisoned[checkedTargetIndex] == 0) {
            menu->targetListIndex_1cb0_ = targetListIndex + 1;
            menu->casterRank_1cac_ = 0;
            menu->healAllStep_1cae_ = 2;
            if (memberCount <= menu->targetListIndex_1cb0_) {
                menu->healAllStep_1cae_ = 5;
            }
        }
    }
}

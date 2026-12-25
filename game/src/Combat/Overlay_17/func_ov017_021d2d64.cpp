#include <globaldefs.h>
#include "Combat/CombatantRecovery.h"
#include "GameState/GameState.h"
#include "Resource/StringList.h"

struct Party_02048150;
struct Queue_02038598_5;
struct Struct_020d805c;
struct MessageWindow_020465c0;
struct Struct_02000c9c_62;
struct Struct_ov017_021d2d64_2 { unsigned char outcome_0_; unsigned short amount_2_; unsigned char unknown_4_; };

struct Struct_ov017_021d2d64_3 {
    short amount_0_0_ : 11;
    short secondAmount_1_3_ : 5;
};

struct Struct_ov017_021d2d64_4 {
    unsigned char kind_0_;
    unsigned char effectKind_1_;
    unsigned char secondEffectKind_2_;
    signed char unknown_3_;
    signed char memberIndices_4_[3];
    signed char memberCount_7_;
    Struct_ov017_021d2d64_3 results_8_[3];
    signed char protagonistIndex_e_;
};

struct Struct_ov017_021d2d64_5 {
    char unknown_0_[4];
    Struct_ov017_021d2d64_4 body_4_;
};

struct Struct_ov017_021d2d64_6 {
    Object3D obj3D_0_;
    short fallSpeed_ac_;
};

struct Struct_ov017_021d2d64_7 {
#if defined(jpn)
    char unknown_0_[0xf0];
#else
    char unknown_0_[0x150];
#endif
    unsigned char messageCount_150_0_ : 6;
};

struct Struct_ov017_021d2d64_8 {
    char unknown_0_[0x59f];
    unsigned char flags_59f_;
};

struct Struct_ov017_021d2d64_9 {
    char unknown_0_[0x1c];
    Struct_ov017_021d2d64_8* pChurch_1c_;
};

struct Struct_ov017_021d2d64_10 {
    char unknown_0_[0x64];
    int isReturningToChurch_64_;
};

struct Struct_ov017_021d2d64 {
    short messageIds_0_[2];
};

struct Struct_ov017_021d6ce8_2 {
    char unknown_0_[0x18];
    Struct_ov017_021d2d64 emptyMessageIds_18_;
};

extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" void func_ov017_021d2d00(void* arg0, void* arg1);
extern "C" void func_ov017_021d35f8(Struct_ov017_021d2d64_2* arg0);
extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);
extern "C" int IsInParty_02086ef0(Party_02048150* party, int objectIndex);
extern "C" int IsTypeInQueue_02046b60(Queue_02038598_5* queue, int type);
extern "C" void* GetTimedMessageQueue_020d7a50(void);
extern "C" int IsQueueEmpty_02046b08(void** queue);
extern "C" int IsPerformingGesture_020535c8(signed char* gameObject);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" int func_020d805c(Struct_020d805c* arg0);
extern "C" int func_ov017_0218b628(signed char);
extern "C" void func_ov017_0218b5c0(int arg0, signed char arg1);
extern "C" void func_ov017_02191ba0(char*, int, int);
extern "C" void DisableInputForDuration_020e1154(void* durationMs);
extern "C" int ClearStatusFlags_02048418(unsigned char* gameObject, unsigned short statusFlags);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);
extern "C" void __clear(void* arg0, unsigned int arg1);
extern "C" void ClearMessageParams_02046380(void* window);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char* window, int index, unsigned char width);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0* window, int index, int number);
#if defined(jpn)
extern "C" void SetMessageString_02046574(void* window, int index, char* text);
extern "C" void func_020474a8(void* arg0, int arg1, char* arg2, char* arg3);
extern "C" void func_020d7e10(void* arg0, void* arg1, int arg2, int arg3, int arg4);
extern char gFieldMenuStringPath_ov017_jpn_021d8b4c[];
static inline char* inline_ov017_021d2d64(GameObject* arg0) { SDK_NULL_ASSERT(arg0); return arg0->baseStats_->unk; }
#else
extern "C" void InitNoun_020e46c4(void* noun);
extern "C" void InitPartyMemberNoun_020e4bf4(void* noun, int partyMemberIndex);
extern "C" void func_02046608(void* arg0, int arg1, char* arg2, char* arg3, int arg4, int arg5, unsigned char arg6);
extern "C" void func_020d7e10(void* arg0, void* arg1, int arg2, int arg3, int arg4, int arg5);
#endif
extern "C" void func_ov017_021d2cc0(void* arg0);
extern "C" void func_ov017_021a5a88(int arg0, int arg1, int arg2, int arg3, unsigned char arg4);

extern const Struct_ov017_021d6ce8_2 data_ov017_021d6ce8;
extern char gFieldMenuStringPath_ov017_021d8298[];
extern char gFieldMenuStringFileName_ov017_021d8288[];

// USA: HandleMemberRecoveryPacket_ov017_021d2d64
extern "C" ARM void HandleMemberRecoveryPacket_ov017_021d2d64(void* senderIndex, Struct_ov017_021d2d64_5* packet, GameState* gameState, GameResources* gameResources) {
    void* messageWindow;
    int protagonistIndex;
    Party_02048150* party;
    Struct_ov017_021d2d64_7* timedMessageQueue;
    int wasPanelUpdateEnabled;
    Queue_02038598_5* queue;
    short messageId;
    Struct_ov017_021d2d64_4* body = &packet->body_4_;
    protagonistIndex = GetProtagonistObjectIndex_020100a8(gameState);
    party = (Party_02048150*)GetParty_02010828(gameState);
    Struct_ov017_021d2d64_4 reply;
    Struct_ov017_021d2d64_2 effectResults[4];
    Struct_ov017_021d2d64_2 secondEffectResults[4];
    func_ov017_021d2d00(&reply, body);
    unsigned char memberCount = reply.memberCount_7_;
    signed char* memberIndices = reply.memberIndices_4_;
    for (int i = 0; i < 4; i++) {
        func_ov017_021d35f8(&effectResults[i]);
        func_ov017_021d35f8(&secondEffectResults[i]);
    }
    int fieldMenuTask = (int)gameResources->unknown_ptr_array_371c[0];

    switch (body->kind_0_) {
    case 1: {
        reply.memberCount_7_ = 0;
        memset(reply.memberIndices_4_, 0, 3);
        memset(reply.results_8_, 0, 6);
        signed char ownMemberCount = 0;
        for (int i = 0; i < body->memberCount_7_; i++) {
            int memberIndex = body->memberIndices_4_[i];
            if (IsInParty_02086ef0(party, memberIndex) != 0) {
                reply.memberIndices_4_[ownMemberCount] = memberIndex;
                Struct_ov017_021d2d64_3* result = &reply.results_8_[ownMemberCount];
                result->amount_0_0_ = body->results_8_[i].amount_0_0_;
                result->secondAmount_1_3_ = body->results_8_[i].secondAmount_1_3_;
                ownMemberCount++;
            }
        }
        reply.memberCount_7_ = ownMemberCount;
        if (reply.memberCount_7_ == 0) {
            return;
        }

        queue = (Queue_02038598_5*)gameResources->unknown_ptr_array_36fc[0];
        int isAllowed = 1;
        if (IsTypeInQueue_02046b60(queue, 10)) isAllowed = 0;
        if (IsTypeInQueue_02046b60(queue, 3)) isAllowed = 0;
        if (IsTypeInQueue_02046b60(queue, 0x27)) isAllowed = 0;
        if (IsTypeInQueue_02046b60(queue, 0x10) && ((Struct_ov017_021d2d64_9*)gameResources->unknown_ptr_array_371c[4])->pChurch_1c_ != 0 &&
            (((Struct_ov017_021d2d64_9*)gameResources->unknown_ptr_array_371c[4])->pChurch_1c_->flags_59f_ & 4)) {
            isAllowed = 0;
        }

        if (isAllowed) {
            timedMessageQueue = (Struct_ov017_021d2d64_7*)GetTimedMessageQueue_020d7a50();
            isAllowed = 1;
            if (IsQueueEmpty_02046b08((void**)queue) == 0) isAllowed = 0;
            if (IsTypeInQueue_02046b60(queue, 0x1a)) isAllowed = 1;
            GameObject* currentLeader = gameState->GetUnknownGameObject();
            if (currentLeader != 0 && IsPerformingGesture_020535c8((signed char*)currentLeader)) isAllowed = 0;
#if defined(jpn)
            if (*(int*)(GetMessageWindow_020421a0() + 0x868) != 0 && func_020d805c((Struct_020d805c*)timedMessageQueue) == 0) isAllowed = 0;
#else
            if (*(int*)(GetMessageWindow_020421a0() + 0x998) != 0 && func_020d805c((Struct_020d805c*)timedMessageQueue) == 0) isAllowed = 0;
#endif

            for (int i = 0; i < reply.memberCount_7_; i++) {
                if (timedMessageQueue->messageCount_150_0_ >= 3) isAllowed = 0;
                int memberIndex = reply.memberIndices_4_[i];
                Struct_ov017_021d2d64 messageIds = data_ov017_021d6ce8.emptyMessageIds_18_;
                GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
                if (partyMemberBase == 0) continue;
                wasPanelUpdateEnabled = func_ov017_0218b628(memberIndex);
                if (isAllowed) func_ov017_0218b5c0(0, memberIndex);
                Struct_ov017_021d2d64_3* result = &reply.results_8_[i];
                int hasEffect = 0;
                if (reply.effectKind_1_ == 1) {
                    int maxHP = partyMemberBase->baseStats_->primaryStats.maxHP;
                    int currHP = partyMemberBase->unknown_ac_.unknown_84_->unknown_4_;
                    int healedHP = currHP + result->amount_0_0_;
                    int gainedHP;
                    if (healedHP >= maxHP) {
                        gainedHP = maxHP - currHP;
                    } else {
                        gainedHP = healedHP - currHP;
                    }
                    partyMemberBase->unknown_ac_.unknown_84_->unknown_4_ = currHP + gainedHP;
                    result->amount_0_0_ = gainedHP;
                    if (gainedHP > 0) {
                        messageIds.messageIds_0_[0] = 0x232c;
                        hasEffect = 1;
                    }
                } else if (reply.effectKind_1_ == 2) {
                    int maxMP = partyMemberBase->baseStats_->primaryStats.maxMP;
                    int currMP = partyMemberBase->unknown_ac_.unknown_84_->unknown_6_;
                    int restoredMP = currMP + result->amount_0_0_;
                    int gainedMP;
                    if (restoredMP >= maxMP) {
                        gainedMP = maxMP - currMP;
                    } else {
                        gainedMP = restoredMP - currMP;
                    }
                    partyMemberBase->unknown_ac_.unknown_84_->unknown_6_ = currMP + gainedMP;
                    result->amount_0_0_ = gainedMP;
                    if (gainedMP > 0) {
                        messageIds.messageIds_0_[0] = 0x795f;
                        hasEffect = 1;
                    }
                } else if (reply.effectKind_1_ == 4) {
                    int isReviveAllowed = 1;
                    if (IsTypeInQueue_02046b60(queue, 0x1a) && ((Struct_ov017_021d2d64_10*)gameResources->unknown_ptr_array_3afc[4])->isReturningToChurch_64_ != 0) {
                        isReviveAllowed = 0;
                    }
                    if ((int)partyMemberBase->unknown_ac_.unknown_84_->unknown_4_ > 0 || result->amount_0_0_ == 0 || isReviveAllowed == 0) {
                        result->amount_0_0_ = 0;
                    } else {
                        Struct_ov017_021d2d64_6* currentLeader = (Struct_ov017_021d2d64_6*)gameState->GetUnknownGameObject();
                        if (currentLeader != 0 && (currentLeader->fallSpeed_ac_ != 0 || currentLeader->obj3D_0_.GetFlag(0x8000000) != 0)) {
                            func_ov017_02191ba0((char*)gameResources, memberIndex, result->amount_0_0_);
                            hasEffect = 0;
                        } else {
                            RevivePartyMemberFromCoffin_02053fe4(partyMemberBase, result->amount_0_0_, 1);
                            if (partyMemberBase->baseStats_->primaryStats.maxHP < result->amount_0_0_) {
                                result->amount_0_0_ = partyMemberBase->baseStats_->primaryStats.maxHP;
                            }
                            hasEffect = 1;
                            if (IsTypeInQueue_02046b60(queue, 0x1a)) {
                                DisableInputForDuration_020e1154((void*)0x1f4);
                            }
                            messageIds.messageIds_0_[0] = 0x7955;
                        }
                    }
                } else if (reply.effectKind_1_ == 3) {
                    if (ClearStatusFlags_02048418((unsigned char*)partyMemberBase, 2) == 0) {
                        result->amount_0_0_ = 0;
                    } else {
                        result->amount_0_0_ = 1;
                        messageIds.messageIds_0_[0] = 0x794b;
                        hasEffect = 1;
                    }
                }
                if (reply.secondEffectKind_2_ == 3) {
                    if (ClearStatusFlags_02048418((unsigned char*)partyMemberBase, 2) == 0) {
                        result->secondAmount_1_3_ = 0;
                    } else {
                        result->secondAmount_1_3_ = 1;
                        messageIds.messageIds_0_[1] = 0x794b;
                        hasEffect = 1;
                    }
                }
                if (hasEffect) {
                    QueuePartyMemberStatusPacket_ov017_021c9e00(memberIndex, 0, 0, 1);
                }
                if (isAllowed) {
                    for (int j = 0; j < 2; j++) {
                        if (timedMessageQueue->messageCount_150_0_ >= 3) continue;
                        messageWindow = (void*)GetMessageWindow_020421a0();
                        messageId = messageIds.messageIds_0_[j];
                        if (messageId < 0) continue;
#if defined(jpn)
                        char format[0x80];
                        __clear(format, 0x80);
                        GetStringFromNAT(format, gFieldMenuStringPath_ov017_jpn_021d8b4c, messageId, 0, true);
                        ClearMessageParams_02046380(messageWindow);
                        SetMessageString_02046574(messageWindow, 2, inline_ov017_021d2d64(partyMemberBase));
#else
                        char format[0x100];
                        __clear(format, 0x100);
                        GetStringFromNAT((char*)((int)format), (const char*)(gFieldMenuStringFileName_ov017_021d8288), messageId, 0, 1, (const char*)((int)gFieldMenuStringPath_ov017_021d8298));
                        ClearMessageParams_02046380(messageWindow);
                        char noun[0xc];
                        InitNoun_020e46c4(noun);
                        InitPartyMemberNoun_020e4bf4(noun, partyMemberBase->obj3D_.unknown_4_);
                        *(char**)((char*)messageWindow + 0x10) = noun;
#endif
                        SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 0, 0);
                        SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 0, result->amount_0_0_);
                        SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 9, 0);
                        SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 9, partyMemberBase->obj3D_.unknown_4_);
                        char text[0x80];
                        __clear(text, 0x80);
#if defined(jpn)
                        func_020474a8(messageWindow, 0xc, format, text);
                        func_020d7e10(timedMessageQueue, text, 0, 0, 1);
#else
                        func_02046608(messageWindow, 0xc, format, text, 0xe3, 0, 1);
                        func_020d7e10(timedMessageQueue, text, 0, 0, 1, 1);
#endif
                    }
                }
                if (!isAllowed || !hasEffect) {
                    func_ov017_0218b5c0(wasPanelUpdateEnabled, memberIndex);
                }
            }
            reply.kind_0_ = 2;
        } else {
            reply.kind_0_ = 4;
            Struct_ov017_021d2d64_3* results;
            for (int i = 0; i < 3; i++) {
                results = reply.results_8_;
                results[i].amount_0_0_ = 0;
                results[i].secondAmount_1_3_ = 0;
            }
        }
        reply.protagonistIndex_e_ = protagonistIndex;
        func_ov017_021d2cc0(&reply);
        break;
    }
    case 2:
    case 3:
        for (int i = 0; i < memberCount; i++) {
            Struct_ov017_021d2d64_3* result = &reply.results_8_[i];
            int byteOffset = i * sizeof(Struct_ov017_021d2d64_2);
            int amount = result->amount_0_0_;
            *(unsigned short*)((char*)effectResults + 2 + byteOffset) = amount;
            if (amount > 0) {
                *((unsigned char*)effectResults + byteOffset) = 3;
            } else {
                *((unsigned char*)effectResults + byteOffset) = 0;
            }
            int secondAmount = result->secondAmount_1_3_;
            *(unsigned short*)((char*)secondEffectResults + 2 + byteOffset) = secondAmount;
            if (secondAmount > 0) {
                *((unsigned char*)secondEffectResults + byteOffset) = 3;
            } else {
                *((unsigned char*)secondEffectResults + byteOffset) = 0;
            }
        }
        func_ov017_021a5a88(fieldMenuTask, (int)memberIndices, (int)effectResults, (int)secondEffectResults, memberCount);
        break;
    case 4:
        for (int i = 0; i < memberCount; i++) {
            effectResults[i].amount_2_ = 0;
            effectResults[i].outcome_0_ = 2;
            secondEffectResults[i].amount_2_ = 0;
            secondEffectResults[i].outcome_0_ = 2;
        }
        func_ov017_021a5a88(fieldMenuTask, (int)memberIndices, (int)effectResults, (int)secondEffectResults, memberCount);
        break;
    }
}

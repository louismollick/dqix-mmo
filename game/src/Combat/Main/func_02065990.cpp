#include <globaldefs.h>
#include "Resource/MessageUpdate.h"
#include "Resource/MessageSystem.h"

#if defined(jpn)
#define REGION_VALUE(jpnValue, usaValue) jpnValue
#define REGION_FLAG(jpnField, usaField) (window->unknown_17ff_.jpnField)
extern "C" void func_020665bc(char*, int, const char*, const char*);
extern const char data_020f07b4[], data_020f07b9[], data_020f07c0[], data_020f07c7[];
#else
#define REGION_VALUE(jpnValue, usaValue) usaValue
#define REGION_FLAG(jpnField, usaField) (window->usaField)
#endif
#include "GameState/GameState.h"
#include "Input/Input.h"
#include "Resource/GameResources.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/GameStrings.h"

struct Struct_0203de84 {
    int unknown_0_[3];
};

struct Struct_02065990_4 {
    int year_0_;
    int month_4_;
    int day_8_;
    int unknown_c_;
};

struct Struct_02065990_5 {
    int hour_0_;
    int minute_4_;
    int unknown_8_;
};

struct Struct_02065990_6 {
    unsigned char hasRevival_0_;
    unsigned char hasAilmentCure_1_;
    unsigned short recoveryAmount_2_;
    unsigned char isWholeParty_4_;
    unsigned char unknown_5_;
};

union Struct_02065990_7 {
    unsigned int packedTimestamp_0_;
    struct {
        unsigned int unknown_0_0_ : 7;
        unsigned int unknown_0_7_ : 4;
        unsigned int unknown_1_3_ : 5;
        unsigned int unknown_2_0_ : 5;
        unsigned int unknown_2_5_ : 6;
    } timestampFields_0_;
};

struct SpriteAnimationList_0205a254;
struct SpriteAnimationList_0205a330;
extern "C" void ReleaseMessageTextGlyphs_0206b104(void* window);
extern "C" void ResetMessageWindow_02043204(char*);
struct Struct_02065758;
extern "C" int func_02065758(Struct_02065758*, int);
extern "C" void UpdateWindowFrame_0202f380(void* frame, int ticks);
struct Struct_0205ce28_2;
extern "C" int func_0205ce28(Struct_0205ce28_2*);
struct Struct_0202f6a4;
extern "C" void OpenWindowFrame_0202f6a4(Struct_0202f6a4*);
struct Struct_02065990;
extern "C" void func_0206b61c(Struct_02065990*);
extern "C" int func_020657c8(void* arg0, int arg1);
extern "C" void func_020658ac(unsigned char*, unsigned int);
extern "C" int IsJinglePlaying_0209ca2c(void* manager);
struct Struct_020456d0;
extern "C" void func_020456d0(Struct_020456d0*);
extern "C" void func_02065920(unsigned char*, unsigned int);
extern "C" void UpdateMessageWindowChoice_020676e0(void* window, int numTicks);
extern "C" void CloseMessageWindow_02043124(void* window);
extern "C" void func_ov017_0218d7b0(unsigned char* arg0, char* arg1);
struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" void func_ov016_0218b5c0(int arg0, signed char arg1);
extern "C" void RequestPartyMemberPanelRedraw_ov017_0218b5f8(signed char memberIndex);
struct Queue_02038598_5;
extern "C" int IsTypeInQueue_02046b60(Queue_02038598_5*, int);
extern "C" void RebuildFieldMenuMemberListWindows_ov017_021a5ab0(void* arg0);
extern "C" void* GetNPCManager_0203cf4c();
struct NPCManager_0203dce4_2;
extern "C" void* GetNPCByIndex_0203dce4(NPCManager_0203dce4_2*, int);
struct NPC_0203de84_2;
extern "C" void GetNPCPosition_020406f8(Struct_0203de84*, NPC_0203de84_2*);
extern "C" int fix32_Atan2(int arg0, int arg1);
int fix32ReduceAngle0To2Pi(int angle);
extern "C" void func_02065418(int arg0);
extern "C" void OpenMessageWindowChoiceList_020652d0(char* choiceList, int defaultCursorIndex, int firstEntryText, int secondEntryText);
extern "C" unsigned char* GetResources_0200fb8c(int*);
struct QuestDisplay_02065990_2;
extern "C" void ReloadQuestDisplay_0208bf28(QuestDisplay_02065990_2*, int, unsigned char);
extern "C" unsigned char* GetQuestManager_02094d6c();
struct QuestManager_02065990_3;
extern "C" int GetQuestIdByNumber_020965ac(QuestManager_02065990_3*, unsigned char);
extern "C" void GetCurrentDate_020cf0fc(int);
extern "C" void GetCurrentTime_020cf1a8(int);
struct MusicManager_02109bf4_2;
extern "C" void QueueJingle_0209c830(MusicManager_02109bf4_2*, int);
extern "C" void func_0208be94(unsigned char*);
extern "C" void func_0208beb4(unsigned char*);
extern "C" void SetSoundEffectVolume_0205e944(void* manager, int volume);

extern unsigned char gMusicManager_02109bf4;
extern unsigned char gSoundEffectManager_02108760;

// USA: UpdateMessageWindow_02065990
extern "C" ARM void UpdateMessageWindow_02065990(MessageWindow_02021b84* window, int tickCount) {
    unsigned char* windowView = (unsigned char*)window;
    unsigned short glyphCode;
    struct Struct_02065990_6 var2;
    union Struct_02065990_7 timestamp;
    struct Struct_0203de84 leaderPosition;
    struct Struct_0203de84 npcPosition;
    struct Struct_02065990_4 currentDate;
    struct Struct_02065990_5 currentTime;
    struct Struct_0203de84 outPosition;
    int numTicks = tickCount;
    if (numTicks == 0) numTicks = 1;

    if (*(void**)(windowView + REGION_VALUE(0x230, 0x2e0)) != 0 && windowView[REGION_VALUE(0x236, 0x2e6)] != 0 && window->messageState_9a0_ == 6) {
        if ((*(unsigned short*)0x4000304 & 0x8000) >> 15 == 1) {
            ((OBJSpriteSet::List*)((SpriteAnimationList_0205a254*)(*(void**)(windowView + REGION_VALUE(0x230, 0x2e0)))))->SetSpriteOBJIndex(0, 0x1e);
        }
        ((OBJSpriteSet::List*)((SpriteAnimationList_0205a330*)(*(void**)(windowView + REGION_VALUE(0x230, 0x2e0)))))->UpdateAll(numTicks);
    }

    if (window->isOpen_998_ == 0) return;

    if (REGION_FLAG(unknown_0_3_, isDismissed_19d1_) != 0) {
        window->closeTicksLeft_1958_ = *(signed char*)(windowView + REGION_VALUE(0x1786, 0x1958)) - numTicks;
        if (*(signed char*)(windowView + REGION_VALUE(0x1786, 0x1958)) >= 0) return;
        ReleaseMessageTextGlyphs_0206b104(windowView);
        ResetMessageWindow_02043204((char*)windowView);
        return;
    }

    window->func_020656e4(numTicks);
    if (func_02065758((Struct_02065758*)windowView, numTicks) != 0) return;

    if (window->isFrameVisible_19b1_ != 0) {
        UpdateWindowFrame_0202f380(windowView + REGION_VALUE(0x1804, 0x19e0), numTicks);
        if (func_0205ce28((Struct_0205ce28_2*)(windowView + REGION_VALUE(0x1804, 0x19e0))) != 0) {
            OpenWindowFrame_0202f6a4((Struct_0202f6a4*)(windowView + REGION_VALUE(0x1804, 0x19e0)));
        }
        unsigned char* frameRect = *(unsigned char**)(windowView + REGION_VALUE(0x1c44, 0x1e20));
        int isFrameOpen;
        if (frameRect != 0) {
            isFrameOpen = *(int*)(frameRect + 8) == 2;
        } else {
            isFrameOpen = 0;
        }
        if (isFrameOpen == 0) return;
    }

    if (REGION_FLAG(unknown_0_0_, unknown_19ce_) != 0) window->unknown_44_ = *(int*)(windowView + REGION_VALUE(0x44, 0x78));

    if (window->isScrolling_19b4_ != 0) {
        window->scrollOffset_1868_ = window->scrollOffset_1868_ + numTicks;
        if (window->scrollOffset_1868_ < window->lineHeight_1864_) return;
        window->scrollOffset_1868_ = 0;
        func_0206b61c((Struct_02065990*)windowView);
        window->isScrolling_19b4_ = 0;
        window->messageState_9a0_ = 5;
        window->unknown_19b5_ = 0;
        return;
    }

    if (func_020657c8(windowView, numTicks) != 0) return;
    func_020658ac((unsigned char*)windowView, numTicks);

    if ((window->messageFlags_195b_ & 1) != 0) {
        if (IsJinglePlaying_0209ca2c(&gMusicManager_02109bf4) == 0) {
            window->messageFlags_195b_ = window->messageFlags_195b_ & ~1;
        }
    } else {
        if (window->pQuestDisplay_8c_ != 0 && (window->pQuestDisplay_8c_)[0xd4] == 2) return;

        if (window->isWaitingForJingle_19c9_ != 0) {
            if (IsJinglePlaying_0209ca2c(&gMusicManager_02109bf4) != 0) return;
            *(int*)(windowView + REGION_VALUE(0x44, 0x78)) = *(int*)(windowView + REGION_VALUE(0x44, 0x78)) + 1;
            window->isWaitingForJingle_19c9_ = 0;
            return;
        }

        func_020456d0((Struct_020456d0*)windowView);
        if (window->func_020440cc() != 0) {
            REGION_FLAG(unknown_0_3_, isDismissed_19d1_) = 1;
            window->closeTicksLeft_1958_ = 5;
            return;
        }

        if (window->messageState_9a0_ != 5) {
            func_02065920((unsigned char*)windowView, numTicks);
            if (window->unknown_19bc_ != 0) {
                window->func_02045740();
            }
            UpdateMessageWindowChoice_020676e0(windowView, numTicks);
            window->func_02045688();
            return;
        }
    }

    if (*(short*)(windowView + REGION_VALUE(0x1774, 0x1946)) < 0 && window->hasSpeakerlessTextSound_19c8_ == 0) {
        *(signed char*)(windowView + REGION_VALUE(0x7e2, 0x912)) = 0;
        window->func_02045688();
    }
#if defined(jpn)
    else {
#else
    else if (*(unsigned int*)(windowView + 0x88) < window->typingPosition_78_) {
#endif
        if (*(signed char*)(windowView + REGION_VALUE(0x7e2, 0x912)) >= 4) {
            *(signed char*)(windowView + REGION_VALUE(0x7e2, 0x912)) = *(signed char*)(windowView + REGION_VALUE(0x7e2, 0x912)) - 4;
            window->func_02045688();
            window->func_020455f8();
        }
        *(signed char*)(windowView + REGION_VALUE(0x7e2, 0x912)) =
            *(signed char*)(windowView + REGION_VALUE(0x7e2, 0x912)) + GameState::GetInstance()->GetTickCount();
    }

    if (window->isFastText_19c5_ != 0) numTicks = 0x10;
#if defined(jpn)
    int numGlyphs = numTicks;
    bool var12 = false;
#else
    if ((window->messageFlags_195b_ & 4) != 0 && window->messageState_9a0_ != 0) numTicks = 0x18;

    int previousGlyphCount = *(int*)(windowView + 0x80) >> 4;
    *(int*)(windowView + 0x80) += numTicks * 16;
    int numGlyphs = (*(int*)(windowView + 0x80) >> 4) - previousGlyphCount;
    if (*(int*)(windowView + 0x80) >= 0xffffff) *(int*)(windowView + 0x80) = 0;

#endif

    while (numGlyphs != 0) {
        if (window->glyphCodeCount_6c_ <= window->typingPosition_78_) return;
        glyphCode = ((unsigned short*)window->pGlyphCodes_4c_)[window->typingPosition_78_];
#if defined(jpn)
        if (func_02069430(windowView, glyphCode) != 0) {
            int paramCount = func_02069444(windowView, glyphCode);
#else
        if (IsControlCode_02044494(windowView, &glyphCode) != 0) {
            int paramCount = GetControlCodeParamCount_02044420(windowView, &glyphCode);
#endif
            if (paramCount != 0) {
                *(int*)(windowView + REGION_VALUE(0x44, 0x78)) = *(int*)(windowView + REGION_VALUE(0x44, 0x78)) + paramCount + 1;
                continue;
            }
            if (glyphCode == 0xff01) {
                if ((window->messageFlags_195b_ & 4) != 0) {
                    window->messageFlags_195b_ = window->messageFlags_195b_ | 8;
                }
                window->messageState_9a0_ = 0;
                window->func_02045688();
                return;
            } else if (glyphCode == 0xff02) {
                window->messageState_9a0_ = 0;
                window->func_02045688();
                return;
            } else if (glyphCode == 0xff03) {
                window->messageState_9a0_ = 0;
                window->func_02045688();
                ResetMessageWindow_02043204((char*)windowView);
                CloseMessageWindow_02043124(windowView);
                return;
            } else if (glyphCode == 0xff0b) {
                window->messageState_9a0_ = 4;
                window->func_02045688();
                (windowView + 0x1000)[REGION_VALUE(0x78d, 0x95f)] = (windowView + 0x1000)[REGION_VALUE(0x78c, 0x95e)];
                *(signed char*)(windowView + REGION_VALUE(0x7e2, 0x912)) = 0;
                if (*(short*)(windowView + REGION_VALUE(0x1800, 0x19da)) >= 0) {
                    (windowView + 0x1000)[REGION_VALUE(0x78d, 0x95f)] = (unsigned char)*(short*)(windowView + REGION_VALUE(0x1800, 0x19da));
                    *(short*)(windowView + REGION_VALUE(0x1800, 0x19da)) = -1;
                }
                return;
            } else if (glyphCode == 0xff0c) {
                window->pauseTicksLeft_1961_ = window->pauseTicks_1960_;
                window->messageState_9a0_ = 1;
                window->func_02045688();
                return;
            } else if (glyphCode == 0xff0d) {
                window->messageState_9a0_ = 1;
                window->func_02045688();
                return;
            } else if (glyphCode == 0xff0a) {
                window->messageState_9a0_ = 3;
                window->func_02045688();
                return;
            } else if (glyphCode == REGION_VALUE(0xff1d, 0xff1b)) {
                var2.hasRevival_0_ = 0;
                var2.hasAilmentCure_1_ = 0;
                var2.recoveryAmount_2_ = 0;
                var2.isWholeParty_4_ = 0;
                var2.unknown_5_ = 0;
                var2.hasRevival_0_ = window->isRevivalSkipped_19c6_ == 0;
                var2.hasAilmentCure_1_ = window->isAilmentCureSkipped_19c7_ == 0;
                var2.recoveryAmount_2_ = *(unsigned short*)(windowView + REGION_VALUE(0x174e, 0x187e));
                var2.isWholeParty_4_ = 1;
                func_ov017_0218d7b0(((unsigned char*)GetGameResources()), (char*)&var2);
                *(int*)(windowView + REGION_VALUE(0x44, 0x78)) = *(int*)(windowView + REGION_VALUE(0x44, 0x78)) + 1;
                return;
            } else if (glyphCode == REGION_VALUE(0xff1e, 0xff1c)) {
                int entryIndex = *(signed char*)(windowView + REGION_VALUE(0x1785, 0x1957));
                if (entryIndex >= 0 && entryIndex < *(signed char*)(windowView + REGION_VALUE(0x1784, 0x1956))) {
                    int memberIndex;
                    int entryKind = *(signed char*)(window->entryKinds_1952_ + entryIndex);
                    memberIndex = *(signed char*)(windowView + REGION_VALUE(0x177c, 0x194e) + entryIndex);
                    if (entryKind > 0) {
                        PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 0x65, 0);
                        if (entryKind == 2) {
                            memberIndex = -1;
                            func_ov016_0218b5c0(1, memberIndex);
                            RequestPartyMemberPanelRedraw_ov017_0218b5f8(memberIndex);
                        }
                    }
                    if (memberIndex >= 0xa && memberIndex <= 0x32) {
                        int tensMemberIndex = memberIndex / 0xa - 1;
                        int isTensMemberValid = tensMemberIndex >= 0 && tensMemberIndex <= 3;
                        if (isTensMemberValid) {
                            func_ov016_0218b5c0(1, tensMemberIndex);
                            RequestPartyMemberPanelRedraw_ov017_0218b5f8(tensMemberIndex);
                        }
                        memberIndex = memberIndex - (tensMemberIndex + 1) * 0xa;
                    }
                    int isMemberValid = memberIndex >= 0 && memberIndex <= 3;
                    if (isMemberValid) {
                        func_ov016_0218b5c0(1, memberIndex);
                        RequestPartyMemberPanelRedraw_ov017_0218b5f8(memberIndex);
                        unsigned char* gameResources = ((unsigned char*)GetGameResources());
                        if (IsTypeInQueue_02046b60((Queue_02038598_5*)(*(void**)(gameResources + REGION_VALUE(0x34ec, 0x36fc))), 0xc) != 0) {
                            RebuildFieldMenuMemberListWindows_ov017_021a5ab0(*(void**)(gameResources + REGION_VALUE(0x350c, 0x371c)));
                        }
                    }
                }
                window->entryIndex_1957_ = *(signed char*)(windowView + REGION_VALUE(0x1785, 0x1957)) + 1;
                *(int*)(windowView + REGION_VALUE(0x44, 0x78)) = *(int*)(windowView + REGION_VALUE(0x44, 0x78)) + 1;
                return;
            } else if (glyphCode == REGION_VALUE(0xff1c, 0xff1a)) {
                if (REGION_FLAG(unknown_0_2_, isMessageHeld_19d0_) != 0) return;
                window->func_02045688();
                ((int*)(windowView + REGION_VALUE(0x173c, 0x186c)))[*(signed char*)(windowView + REGION_VALUE(0x17dc, 0x19ac))] =
                    ((int*)(windowView + REGION_VALUE(0x173c, 0x186c)))[*(signed char*)(windowView + REGION_VALUE(0x17dc, 0x19ac))] - 1;
                if (((int*)(windowView + REGION_VALUE(0x173c, 0x186c)))[*(signed char*)(windowView + REGION_VALUE(0x17dc, 0x19ac))] > 0) return;
                ((int*)(windowView + REGION_VALUE(0x173c, 0x186c)))[*(signed char*)(windowView + REGION_VALUE(0x17dc, 0x19ac))] = 0;
                *(int*)(windowView + REGION_VALUE(0x44, 0x78)) = *(int*)(windowView + REGION_VALUE(0x44, 0x78)) + 1;
                window->waitIndex_19ac_ = *(signed char*)(windowView + REGION_VALUE(0x17dc, 0x19ac)) + 1;
                window->waitIndex_19ac_ = *(signed char*)(windowView + REGION_VALUE(0x17dc, 0x19ac)) & 3;
                *(signed char*)(windowView + REGION_VALUE(0x7e2, 0x912)) = 0;
                return;
            } else if (glyphCode == REGION_VALUE(0xff1f, 0xff1d)) {
                window->messageState_9a0_ = 2;
                window->func_02045688();
                return;
            } else if (glyphCode == REGION_VALUE(0xff20, 0xff1e)) {
                window->func_02045688();
                ((int*)(windowView + REGION_VALUE(0x173c, 0x186c)))[*(signed char*)(windowView + REGION_VALUE(0x17dc, 0x19ac))] =
                    ((int*)(windowView + REGION_VALUE(0x173c, 0x186c)))[*(signed char*)(windowView + REGION_VALUE(0x17dc, 0x19ac))] - 1;
                if (((int*)(windowView + REGION_VALUE(0x173c, 0x186c)))[*(signed char*)(windowView + REGION_VALUE(0x17dc, 0x19ac))] > 0) {
                    if (g_keyManager.TestKeysPressed(0xfe3) == 0 &&
                        g_touchInput.pressed_ == 0) {
                        return;
                    }
                }
                ((int*)(windowView + REGION_VALUE(0x173c, 0x186c)))[*(signed char*)(windowView + REGION_VALUE(0x17dc, 0x19ac))] = 0;
                *(int*)(windowView + REGION_VALUE(0x44, 0x78)) = *(int*)(windowView + REGION_VALUE(0x44, 0x78)) + 1;
                window->waitIndex_19ac_ = *(signed char*)(windowView + REGION_VALUE(0x17dc, 0x19ac)) + 1;
                window->waitIndex_19ac_ = *(signed char*)(windowView + REGION_VALUE(0x17dc, 0x19ac)) & 3;
                *(signed char*)(windowView + REGION_VALUE(0x7e2, 0x912)) = 0;
                return;
            } else if (glyphCode == REGION_VALUE(0xff21, 0xff1f)) {
                window->hasNextPageMarker_19ca_ = 0;
                window->messageState_9a0_ = 2;
                window->func_02045688();
                return;
            } else if (glyphCode == REGION_VALUE(0xff28, 0xff26)) {
                window->isFrameVisible_19b1_ = 1;
                window->isCharacterDataClearPending_19cd_ = 1;
            } else if (glyphCode == REGION_VALUE(0xff29, 0xff27)) {
                window->isFrameVisible_19b1_ = 0;
                window->isCharacterDataClearPending_19cd_ = 1;
            } else if (glyphCode == REGION_VALUE(0xff2a, 0xff28)) {
                window->isTextCentered_19b8_ = 1;
            } else if (glyphCode == REGION_VALUE(0xff2b, 0xff29)) {
                window->isTextCentered_19b8_ = 0;
            } else if (glyphCode == REGION_VALUE(0xff2c, 0xff2a)) {
                window->npcTargetFacing_1844_ = *(int*)(windowView + REGION_VALUE(0x1710, 0x1840));
                window->isTurningNPC_19b6_ = 1;
                *(int*)(windowView + REGION_VALUE(0x44, 0x78)) = *(int*)(windowView + REGION_VALUE(0x44, 0x78)) + 1;
                window->func_02045688();
                return;
            } else if (glyphCode == REGION_VALUE(0xff2e, 0xff2c)) {
                window->npcTargetFacing_1844_ = window->savedNPCFacing_183c_;
                window->isTurningNPC_19b6_ = 1;
                *(int*)(windowView + REGION_VALUE(0x44, 0x78)) = *(int*)(windowView + REGION_VALUE(0x44, 0x78)) + 1;
                window->func_02045688();
                return;
            } else if (glyphCode == REGION_VALUE(0xff2f, 0xff2d)) {
                unsigned char* currentLeader = (unsigned char*)GameState::GetInstance()->GetUnknownGameObject();
                void* npc = GetNPCByIndex_0203dce4((NPCManager_0203dce4_2*)GetNPCManager_0203cf4c(), window->npcIndex_1838_);
                if (currentLeader != 0 && npc != 0) {
                    leaderPosition = *(struct Struct_0203de84*)(currentLeader + 0x44);
                    GetNPCPosition_020406f8(&outPosition, (NPC_0203de84_2*)npc);
                    npcPosition = outPosition;
                    window->npcTargetFacing_1844_ = fix32ReduceAngle0To2Pi(fix32_Atan2(leaderPosition.unknown_0_[0] - npcPosition.unknown_0_[0], leaderPosition.unknown_0_[2] - npcPosition.unknown_0_[2]));
                    window->isTurningNPC_19b6_ = 1;
                    window->func_02045688();
                }
                *(int*)(windowView + REGION_VALUE(0x44, 0x78)) = *(int*)(windowView + REGION_VALUE(0x44, 0x78)) + 1;
                return;
            } else if (glyphCode == REGION_VALUE(0xff30, 0xff2e)) {
                window->func_02045688();
                (windowView + 0x1000)[REGION_VALUE(0x787, 0x959)] = 0x3c;
                (windowView + 0x1000)[REGION_VALUE(0x7e7, 0x9b7)] = 1;
                (windowView + 0x1000)[REGION_VALUE(0x78a, 0x95c)] = 0;
                *(int*)(windowView + REGION_VALUE(0x44, 0x78)) = *(int*)(windowView + REGION_VALUE(0x44, 0x78)) + 1;
                *(signed char*)(windowView + REGION_VALUE(0x7e2, 0x912)) = 0;
                PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 6, 0);
                return;
            } else if (glyphCode == REGION_VALUE(0xff31, 0xff2f)) {
                window->func_02045688();
                (windowView + 0x1000)[REGION_VALUE(0x787, 0x959)] = 0x3c;
                (windowView + 0x1000)[REGION_VALUE(0x7e7, 0x9b7)] = 1;
                (windowView + 0x1000)[REGION_VALUE(0x78a, 0x95c)] = 1;
                *(int*)(windowView + REGION_VALUE(0x44, 0x78)) = *(int*)(windowView + REGION_VALUE(0x44, 0x78)) + 1;
                *(signed char*)(windowView + REGION_VALUE(0x7e2, 0x912)) = 0;
                PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 0x1c, 0);
                return;
            } else if (glyphCode == 0xff04 || glyphCode == 0xff05 || glyphCode == 0xff06 || glyphCode == 0xff07) {
                func_02065418(window->isDrawnOnBG_19cc_);
                int defaultCursorIndex = 0;
                if (*(int*)(windowView + REGION_VALUE(0x218, 0x2c8)) == 1 || glyphCode == 0xff05) defaultCursorIndex = 1;
                *(int*)(windowView + REGION_VALUE(0x218, 0x2c8)) = 0;
#if defined(jpn)
                func_020665bc((char*)(windowView + REGION_VALUE(0x50, 0x90)), defaultCursorIndex, data_020f07b4, data_020f07b9);
#else
                int yesText = ((int)GetGameString((eGameString)(0x1b)));
                int noText = ((int)GetGameString((eGameString)(0x1c)));
                OpenMessageWindowChoiceList_020652d0((char*)(windowView + REGION_VALUE(0x50, 0x90)), defaultCursorIndex, yesText, noText);
#endif
                window->scrollAndChoiceState_94c_[2] = defaultCursorIndex;
                (windowView + 0x1000)[REGION_VALUE(0x7ea, 0x9ba)] = 1;
                *(int*)(windowView + REGION_VALUE(0x85c, 0x98c)) = 0;
                window->messageState_9a0_ = 6;
                window->func_02045688();
                PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 5, 0);
                int isInputCooldownNeeded = 1;
                unsigned char* gameState = (unsigned char*)GameState::GetInstance();
                unsigned char* gameResources = GetResources_0200fb8c((int*)gameState);
                if ((gameState + 0x5000)[REGION_VALUE(0xa68, 0xcc8)] == 2) isInputCooldownNeeded = 0;
                if (gameResources != 0 && isInputCooldownNeeded != 0) (gameResources + 0x4000)[REGION_VALUE(0x134, 0x354)] = 0xa;
                return;
            } else if (glyphCode == 0xff08) {
                volatile unsigned int* displayControl = (volatile unsigned int*)0x4000000;
                unsigned int layerBits = (*displayControl & 0x1f00) >> 8;
                unsigned int otherBits = *displayControl & ~0x1f00;
                *displayControl = otherBits | ((layerBits | 0x10) << 8);
                func_02065418(window->isDrawnOnBG_19cc_);
#if defined(jpn)
                func_020665bc((char*)(windowView + REGION_VALUE(0x50, 0x90)), 0, data_020f07c0, data_020f07c7);
#else
                int acceptText = ((int)GetGameString((eGameString)(0x1d)));
                int declineText = ((int)GetGameString((eGameString)(0x1e)));
                OpenMessageWindowChoiceList_020652d0((char*)(windowView + REGION_VALUE(0x50, 0x90)), 0, acceptText, declineText);
#endif
                window->scrollAndChoiceState_94c_[2] = 0;
                (windowView + 0x1000)[REGION_VALUE(0x7ea, 0x9ba)] = 1;
                *(int*)(windowView + REGION_VALUE(0x85c, 0x98c)) = 1;
                window->messageState_9a0_ = 6;
                window->func_02045688();
                PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 5, 0);
                unsigned char* gameResources = GetResources_0200fb8c((int*)GameState::GetInstance());
                if (gameResources != 0) (gameResources + 0x4000)[REGION_VALUE(0x134, 0x354)] = 0xa;
                return;
            } else if (glyphCode == 0xff0f) {
                unsigned char* questDisplay = window->pQuestDisplay_8c_;
#if defined(jpn)
                {
#else
                if (questDisplay != 0) {
#endif
                    *(unsigned short*)(questDisplay + 0xda) = *(unsigned short*)(questDisplay + 0xda) | 0x40;
                    ReloadQuestDisplay_0208bf28((QuestDisplay_02065990_2*)(window->pQuestDisplay_8c_), *(short*)(windowView + REGION_VALUE(0x1776, 0x1948)), 0);
                    *&window->messageFlags_195b_ |= 1;
                    unsigned char* questManager = GetQuestManager_02094d6c();
                    int questId = GetQuestIdByNumber_020965ac((QuestManager_02065990_3*)questManager, (unsigned char)*(short*)(windowView + REGION_VALUE(0x1776, 0x1948)));
                    GetCurrentDate_020cf0fc((int)&currentDate);
                    GetCurrentTime_020cf1a8((int)&currentTime);
                    timestamp.timestampFields_0_.unknown_0_0_ = currentDate.year_0_;
                    timestamp.timestampFields_0_.unknown_0_7_ = currentDate.month_4_;
                    timestamp.timestampFields_0_.unknown_1_3_ = currentDate.day_8_;
                    timestamp.timestampFields_0_.unknown_2_0_ = currentTime.hour_0_;
                    timestamp.timestampFields_0_.unknown_2_5_ = currentTime.minute_4_;
                    *(unsigned int*)(questManager + questId * 4 + 0x178) = timestamp.packedTimestamp_0_;
                    QueueJingle_0209c830((MusicManager_02109bf4_2*)&gMusicManager_02109bf4, 0x32);
                }
            } else if (glyphCode > REGION_VALUE(0xff39, 0xff34) && glyphCode < REGION_VALUE(0xff4e, 0xff49)) {
                window->func_02045688();
                QueueJingle_0209c830((MusicManager_02109bf4_2*)&gMusicManager_02109bf4, glyphCode - REGION_VALUE(0xff08, 0xff03));
                window->isWaitingForJingle_19c9_ = 1;
                return;
            } else if (glyphCode >= REGION_VALUE(0xff4f, 0xff4a) && glyphCode <= REGION_VALUE(0xff51, 0xff4c)) {
                int soundEffectIndex = -1;
                if (glyphCode == REGION_VALUE(0xff50, 0xff4b)) soundEffectIndex = 0xe;
                if (soundEffectIndex >= 0) {
                    PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 0xe, 0);
                }
            } else if (glyphCode == 0xff10) {
                unsigned char* questDisplay = window->pQuestDisplay_8c_;
                if (questDisplay != 0) *(short*)(questDisplay + 0xd2) = *(short*)(windowView + REGION_VALUE(0x1776, 0x1948));
            } else if (glyphCode == 0xff11) {
                unsigned char* questDisplay = window->pQuestDisplay_8c_;
                if (questDisplay != 0) {
                    *(unsigned short*)(questDisplay + 0xda) = *(unsigned short*)(questDisplay + 0xda) | 0x200;
                    func_0208be94((unsigned char*)(window->pQuestDisplay_8c_));
                    *&window->messageFlags_195b_ |= 1;
                    QueueJingle_0209c830((MusicManager_02109bf4_2*)&gMusicManager_02109bf4, 0x33);
                }
            } else if (glyphCode == 0xff13) {
                unsigned char* questDisplay = window->pQuestDisplay_8c_;
                if (questDisplay != 0) {
                    *(unsigned short*)(questDisplay + 0xda) = *(unsigned short*)(questDisplay + 0xda) | 0x300;
                    func_0208be94((unsigned char*)(window->pQuestDisplay_8c_));
                    *&window->messageFlags_195b_ |= 1;
                    QueueJingle_0209c830((MusicManager_02109bf4_2*)&gMusicManager_02109bf4, 0x44);
                }
            } else if (glyphCode == 0xff12) {
                if (window->pQuestDisplay_8c_ != 0) {
                    func_0208beb4((unsigned char*)(window->pQuestDisplay_8c_));
                }
#if defined(jpn)
            } else if (glyphCode == 0xff37) {
                var12 = true;
            } else if (glyphCode == 0xff38) {
                var12 = false;
#endif
            } else if (glyphCode >= REGION_VALUE(0xff52, 0xff4d) && glyphCode <= REGION_VALUE(0xff55, 0xff50)) {
                int volumeSetting = *(signed char*)(windowView + REGION_VALUE(0x1778, 0x194a) + (glyphCode - REGION_VALUE(0xff52, 0xff4d)));
                SetSoundEffectVolume_0205e944(&gSoundEffectManager_02108760, ((volumeSetting * 0x21dd) >> 10) & 0x7f);
            } else if (glyphCode == 0xff0e) {
                window->isShaking_19c0_ = 1;
                window->timerTicksLeft_195d_ = 0x1e;
#if defined(jpn)
            } else if ((unsigned short)(glyphCode + 0xe6) <= 1) {
                numGlyphs++;
#endif
            }
        }
        window->messageState_9a0_ = 5;
        *(int*)(windowView + REGION_VALUE(0x44, 0x78)) = *(int*)(windowView + REGION_VALUE(0x44, 0x78)) + 1;
#if defined(jpn)
        if (!var12) numGlyphs--;
#else
        numGlyphs--;
#endif
    }
}

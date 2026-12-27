#include "host.h"
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/MessageSystem.h"
#include "Resource/MessageUpdate.h"
#include "Combat/EntryGetterTypes.h"
#include "Input/Input.h"

struct NPCManager_0203dce4_2;
struct SoundEffectManager_02108760;
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern "C" void* GetNPCManager_0203cf4c();
extern "C" NPC_0203dce4* GetNPCByIndex_0203dce4(NPCManager_0203dce4_2*, int);
extern "C" void ReleaseMessageTextGlyphs_0206b104(MessageWindow_02021b84*);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" void func_0208beb4(unsigned char*);
extern "C" void CloseMessageWindow_02043124(MessageWindow_02021b84*);

extern "C" void func_0206b224(MessageWindow_02021b84*);
extern bool SuspendedBattleRecap();

// USA: func_020440cc
ARM int MessageWindow_02021b84::func_020440cc() {
    if (!isOpen_998_) return 1;
    if (!unknown_19c1_) {
        if (isShaking_19c0_) return 0;
    }
    unsigned short var0 = 0x403;
    // A verified scene skip dismisses only text. Choice lists (state 6)
    // and the rest of the game still see no buttons or touches.
    int var1 = gInput.advanceDialogue == 1 && messageState_9a0_ <= 3;
    // A named advance belongs only to its manual wait. Never turn it
    // into an A press that could also reach the next task this tick.
    if (gInput.advanceDialogue == 2 && gInput.answerPage == gInput.messagePage &&
        ((messageState_9a0_ == 1 && func_020656d0() == 0xff0d) ||
         (messageState_9a0_ == 0 && !unknown_19be_ && (func_020656d0() == 0xff01 || func_020656d0() == 0xff02)))) {
        var1 = 1;
        gInput.advanceDialogue = 0;
    }
    if (messageState_9a0_ <= 1 && SuspendedBattleRecap()) var1 = 1;
    if (unknown_19bf_) var0 |= 0x200;
    if (unknown_19cf_) var0 |= 0x100;
    if (g_keyManager.TestKeysPressed(var0)) var1 = 1;
    if (g_keyManager.TestKeysPressed(0xf0)) var1 = 1;
    if (g_touchInput.released_ && (unsigned int)g_touchInput.prevTimeHeld_ < 20) var1 = 1;
    if (func_020656d0() == 0xff0c) {
        unsigned int var2 = GameState::GetInstance()->GetTickCount();
        if (pauseTicksLeft_1961_) {
            if (pauseTicksLeft_1961_ <= var2) {
                pauseTicksLeft_1961_ = 0;
                var1 = 1;
            } else pauseTicksLeft_1961_ -= var2;
        }
    }
    if (!var1) return 0;
    switch (messageState_9a0_) {
    case 0:
        if (unknown_19be_) return 0;
        if (func_020656d0() == 0xff02) {
            NPC_0203dce4* var3 = GetNPCByIndex_0203dce4((NPCManager_0203dce4_2*)GetNPCManager_0203cf4c(), npcIndex_1838_);
            if (var3) SetNPCFacing_02040af0(var3, savedNPCFacing_183c_);
        }
        return 1;
    case 1:
        nextPageMarkerCounter_19ae_ = 0;
        isNextPageMarkerVisible_19af_ = 0;
        isCharacterDataClearPending_19cd_ = 1;
        unknown_40_ = 0;
        unknown_44_ = 0;
        unknown_912_ = 0;
        ReleaseMessageTextGlyphs_0206b104(this);
        messageState_9a0_ = 5;
        func_0206b224(this);
        if (!unknown_19d3_) PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        break;
    case 3:
        unknown_19bd_ = 0;
        break;
    case 2: {
        unsigned short var4 = func_020656d0();
        if (var4 == 0xff1f) {
            int var5 = 0xff01;
            int var6 = 0xff03;
            int var7 = 0xff2c;
            int var8 = 0xff12;
            unsigned short var9;
            while (typingPosition_78_ < glyphCodeCount_6c_) {
                var9 = pGlyphCodes_4c_[typingPosition_78_];
                if (IsControlCode_02044494(this, &var9)) {
                    int var10 = GetControlCodeParamCount_02044420(this, &var9);
                    if (var10) {
                        typingPosition_78_ = typingPosition_78_ + var10 + 1;
                        continue;
                    }
                    if (var9 == var5 || var9 == var6) break;
                    if (var9 == var7) {
                        npcTargetFacing_1844_ = savedNPCFacing_183c_;
                        isTurningNPC_19b6_ = 1;
                        func_020656e4(1);
                    } else if (var9 == var8 && pQuestDisplay_8c_) {
                        func_0208beb4(pQuestDisplay_8c_);
                    }
                }
                ++typingPosition_78_;
            }
            func_02045688();
            messageState_9a0_ = 0;
            func_02043040(this);
            CloseMessageWindow_02043124(this);
            func_020430b0(this);
        } else {
            if (!unknown_19d3_) PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            messageState_9a0_ = 5;
            ++typingPosition_78_;
            unknown_912_ = 0;
        }
        break;
    }
    }
    return 0;
}

#include <globaldefs.h>
#include "Input/Input.h"

struct Struct_ov013_021846a0_2 {
#if defined(jpn)
    char unknown_0_[0x34];
    unsigned char unknown_34_[0xbc];
    char unknown_f0_[0x5ac - 0xf0];
#else
    char unknown1_0_[0x38];
    unsigned char unknown_38_[0xbc];
    char unknown_f4_[0x620 - 0xf4];
#endif
    char stringList_620_[0x18];
    unsigned char unknown_638_[4];
    unsigned char state_63c_;
    unsigned char unknown_63d_;
    unsigned char unknown_63e_;
    bool unknown_63f_;
    bool unknown_640_;
    unsigned int unknown_644_;
    int cursorChange_648_;
#if !defined(jpn)
    int unknown_64c_;
#endif
    int unknown_650_;
    void* unknown_654_;
    char* unknown_658_;
    int unknown_65c_;
    int yesNoCursorIndex_660_;
    unsigned char unknown_664_;
    unsigned char unknown_665_;
    char unknown_666_[2];
    int unknown_668_;
    int unknown_66c_;
    int unknown_670_;
    int unknown_674_[5];
    int unknown_688_[5];
    unsigned char unknown_69c_[5];
    char unknown_6a1_[8];
    unsigned char skills_6a9_[5];
    char unknown_6ae_[0xe];
    unsigned char cursorSpriteFlags_6bc_;
#if defined(jpn)
    enum Enum_ov013_02186160 { Enum_ov013_02186160_m1 = -1, Enum_ov013_02186160_2 = 2, Enum_ov013_02186160_3 = 3, Enum_ov013_02186160_4 = 4 };
    void inline_ov013_02186160();
#endif
};

extern "C" void* __clear(void* arg0, int arg1);
struct TextWindowManager_0205dee8;
extern "C" void SetCursorTextWindow_0205dee8(struct TextWindowManager_0205dee8* windowManager, int windowId);
struct Struct_0205c570;
extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570* windowManager);
extern "C" void SetCursorIndex_0205d7a0(unsigned char* windowManager, int index);
struct TextWindowManager_0205d81c;
extern "C" int HitTestCursorWindowTouch_0205d97c(TextWindowManager_0205d81c* windowManager);
extern "C" int func_ov013_021842a0(void* arg0, int arg1);
struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern int gSoundEffectManager_02108760;
extern "C" void StartSkillPointAllocationMessage_ov013_02185774(void* allocationWindows);
extern "C" void OpenSkillPointAllocationMessageWindow_ov013_02185828(unsigned char* allocationWindows);
struct TextWindowManager_0205d6a0;
extern "C" void CloseTextWindows_0205d6a0(struct TextWindowManager_0205d6a0* windowManager, int isAll);
extern "C" void SetSkillPointAllocationWindowCursorMark_ov013_02186c64(void* allocationWindows, int windowId, int hasCursorMark);
extern "C" void RefreshSkillPointAllocationWindowText_ov013_02186bd4(void* allocationWindows);

#if defined(jpn)
inline void Struct_ov013_021846a0_2::inline_ov013_02186160() {
    SetCursorTextWindow_0205dee8((TextWindowManager_0205dee8*)unknown_34_, 4);
    CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)unknown_34_, 0);
}
#endif

// USA: UpdateSkillPointAllocationRows_ov013_02186160
extern "C" ARM void UpdateSkillPointAllocationRows_ov013_02186160(Struct_ov013_021846a0_2* allocationWindows) {
#if defined(jpn)
    allocationWindows->cursorSpriteFlags_6bc_ |= 1;
    allocationWindows->unknown_638_[0] = 0;
    allocationWindows->unknown_638_[1] = 0;
    SetCursorTextWindow_0205dee8((TextWindowManager_0205dee8*)allocationWindows->unknown_34_, 0);

    int var0[5];
    for (int var1 = 0; var1 < 5; var1++)
        var0[var1] = allocationWindows->unknown_688_[var1];
    bool var2 = false;
    bool var3 = false;
    if (g_keyManager.TestKeyRepeat(0x80)) {
        ++allocationWindows->unknown_65c_;
        var2 = true;
    }
    if (g_keyManager.TestKeyRepeat(0x40)) {
        --allocationWindows->unknown_65c_;
        var2 = true;
    }
    if (allocationWindows->unknown_65c_ < 0) allocationWindows->unknown_65c_ = 5;
    if (allocationWindows->unknown_65c_ >= 6) allocationWindows->unknown_65c_ = 0;
    int var4 = g_touchInput.TestPressInRectangle(0x1e, 0x5a, 0x2a, 0xa);
    if (allocationWindows->cursorChange_648_ == 2) {
        allocationWindows->unknown_65c_ = (signed char)GetCursorIndex_0205d794((Struct_0205c570*)allocationWindows->unknown_34_);
        var2 = true;
    }
    if (allocationWindows->unknown_66c_ >= 0 && allocationWindows->unknown_65c_ < 5) {
        if (g_keyManager.TestKeyRepeat(0x20) ||
            g_keyManager.TestKeyRepeat(2) ||
            (g_touchInput.repeatFired_ && g_touchInput.TestHoldInRectangle(0x52, allocationWindows->unknown_65c_ * 0xd + 0x12, 0xe, 0xb))) {
            if (allocationWindows->unknown_69c_[allocationWindows->unknown_65c_] == 0) {
                allocationWindows->unknown_688_[allocationWindows->unknown_65c_]--;
                var2 = true;
                if (allocationWindows->unknown_688_[allocationWindows->unknown_65c_] < 0)
                    allocationWindows->unknown_688_[allocationWindows->unknown_65c_] = 0;
                else
                    PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 0x5d, 0);
            }
        } else if (allocationWindows->unknown_66c_ > 0 && allocationWindows->unknown_674_[allocationWindows->unknown_65c_] != 0x64) {
            if (allocationWindows->unknown_674_[allocationWindows->unknown_65c_] > allocationWindows->unknown_670_) {
                if (g_keyManager.TestKeyRepeat(0x611) ||
                    (g_touchInput.repeatFired_ && g_touchInput.TestHoldInRectangle(0x8c, allocationWindows->unknown_65c_ * 0xd + 0x14, 0xe, 0xb))) {
                    allocationWindows->cursorSpriteFlags_6bc_ &= ~1;
                    allocationWindows->state_63c_ = Struct_ov013_021846a0_2::Enum_ov013_02186160_2;
                    var3 = true;
                    var2 = true;
                    if (allocationWindows->unknown_640_) OpenSkillPointAllocationMessageWindow_ov013_02185828((unsigned char*)allocationWindows);
                    else StartSkillPointAllocationMessage_ov013_02185774(allocationWindows);
                    if (!allocationWindows->unknown_640_) {
                        allocationWindows->inline_ov013_02186160();
                    }
                }
            } else {
                bool var5 = false;
                if (g_keyManager.TestKeyRepeat(0x611) ||
                    (g_touchInput.repeatFired_ && g_touchInput.TestHoldInRectangle(0x84, allocationWindows->unknown_65c_ * 0xd + 0x14, 0xe, 0xb))) {
                    if (allocationWindows->unknown_69c_[allocationWindows->unknown_65c_] == 0) {
                        allocationWindows->unknown_688_[allocationWindows->unknown_65c_]++;
                        var5 = true;
                        var2 = true;
                    }
                }
                if (allocationWindows->unknown_688_[allocationWindows->unknown_65c_] + allocationWindows->unknown_674_[allocationWindows->unknown_65c_] > allocationWindows->unknown_670_) {
                    allocationWindows->unknown_688_[allocationWindows->unknown_65c_]--;
                    var5 = false;
                    if (allocationWindows->unknown_670_ != 0x64) {
                        allocationWindows->cursorSpriteFlags_6bc_ &= ~1;
                        allocationWindows->state_63c_ = Struct_ov013_021846a0_2::Enum_ov013_02186160_2;
                        var3 = true;
                        var2 = true;
                        if (allocationWindows->unknown_640_) OpenSkillPointAllocationMessageWindow_ov013_02185828((unsigned char*)allocationWindows);
                        else StartSkillPointAllocationMessage_ov013_02185774(allocationWindows);
                        if (!allocationWindows->unknown_640_) {
                            allocationWindows->inline_ov013_02186160();
                        }
                    }
                }
                if (var5)
                    PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 0x5d, 0);
            }
        }
    }
    Struct_ov013_021846a0_2::Enum_ov013_02186160 var6 = Struct_ov013_021846a0_2::Enum_ov013_02186160_m1;
    if (g_keyManager.TestKeysPressed(0x601) && allocationWindows->state_63c_ != Struct_ov013_021846a0_2::Enum_ov013_02186160_2) {
        if (allocationWindows->unknown_65c_ != 5 && allocationWindows->unknown_66c_ == 0) {
            allocationWindows->unknown_65c_ = 5;
            var2 = true;
        } else if (allocationWindows->unknown_65c_ == 5) {
            var6 = Struct_ov013_021846a0_2::Enum_ov013_02186160_3;
        } else if (HitTestCursorWindowTouch_0205d97c((TextWindowManager_0205d81c*)allocationWindows->unknown_34_) == 2) {
            var6 = Struct_ov013_021846a0_2::Enum_ov013_02186160_4;
        }
    } else {
        if ((g_keyManager.TestKeyRepeat(0x611) ||
             (g_touchInput.repeatFired_ && g_touchInput.TestHoldInRectangle(0x84, allocationWindows->unknown_65c_ * 0xd + 0x14, 0xe, 0xb))) &&
            allocationWindows->unknown_65c_ != 5 && allocationWindows->unknown_66c_ == 0) {
            allocationWindows->unknown_65c_ = 5;
            var2 = true;
        } else if (g_keyManager.TestKeysPressed(2) && allocationWindows->state_63c_ != Struct_ov013_021846a0_2::Enum_ov013_02186160_2) {
            if (var0[allocationWindows->unknown_65c_] == 0 || allocationWindows->unknown_65c_ == 5 || allocationWindows->unknown_65c_ == 6)
                var6 = Struct_ov013_021846a0_2::Enum_ov013_02186160_4;
        } else if (allocationWindows->unknown_65c_ == 5 && allocationWindows->state_63c_ != Struct_ov013_021846a0_2::Enum_ov013_02186160_2 && g_touchInput.released_ &&
                   (unsigned int)g_touchInput.prevTimeHeld_ < 0x14 && allocationWindows->unknown_665_ == 1) {
            if (var4) {
                allocationWindows->unknown_665_ = 0;
                var6 = Struct_ov013_021846a0_2::Enum_ov013_02186160_3;
            }
        } else if (HitTestCursorWindowTouch_0205d97c((TextWindowManager_0205d81c*)allocationWindows->unknown_34_) == 2 && allocationWindows->state_63c_ != Struct_ov013_021846a0_2::Enum_ov013_02186160_2) {
            var6 = Struct_ov013_021846a0_2::Enum_ov013_02186160_4;
        }
    }
    if (var6 == Struct_ov013_021846a0_2::Enum_ov013_02186160_3 || var6 == Struct_ov013_021846a0_2::Enum_ov013_02186160_4) {
        if (var6 == Struct_ov013_021846a0_2::Enum_ov013_02186160_3) allocationWindows->state_63c_ = Struct_ov013_021846a0_2::Enum_ov013_02186160_3;
        else allocationWindows->state_63c_ = Struct_ov013_021846a0_2::Enum_ov013_02186160_4;
        allocationWindows->cursorSpriteFlags_6bc_ &= ~1;
        var3 = true;
        var2 = true;
        if (allocationWindows->unknown_640_ == 0) {
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, var3, 0);
            allocationWindows->inline_ov013_02186160();
        } else {
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 5, 0);
        }
        if (allocationWindows->unknown_640_) OpenSkillPointAllocationMessageWindow_ov013_02185828((unsigned char*)allocationWindows);
                        else StartSkillPointAllocationMessage_ov013_02185774(allocationWindows);
    } else {
        if (allocationWindows->unknown_65c_ == 5 && g_touchInput.released_ && var4)
            allocationWindows->unknown_665_ = 1;
        else if (g_touchInput.pressed_ && !var4)
            allocationWindows->unknown_665_ = 0;
    }
    int var7 = 0;
    for (int var8 = 0; var8 < 5; var8++)
        var7 += allocationWindows->unknown_688_[var8];
    allocationWindows->unknown_66c_ = allocationWindows->unknown_668_ - var7;
    if (var3)
        SetSkillPointAllocationWindowCursorMark_ov013_02186c64(allocationWindows, 0, 1);
    else if (var2)
        RefreshSkillPointAllocationWindowText_ov013_02186bd4(allocationWindows);
#else

    allocationWindows->cursorSpriteFlags_6bc_ |= 1;
    allocationWindows->unknown_638_[0] = 0;
    allocationWindows->unknown_638_[1] = 0;
    SetCursorTextWindow_0205dee8((struct TextWindowManager_0205dee8*)allocationWindows->unknown_38_, 0);

    int previousAddedPoints[6];
    __clear(previousAddedPoints, 0x18);
    for (int i = 0; i < 5; i++) {
        previousAddedPoints[i] = allocationWindows->unknown_688_[i];
    }

    int isRefreshNeeded, isQuestionStarted, nextState, previousRow;
    previousRow = allocationWindows->unknown_65c_;
    isRefreshNeeded = 0;
    isQuestionStarted = isRefreshNeeded;
    nextState = isRefreshNeeded - 1;
    allocationWindows->unknown_65c_ = GetCursorIndex_0205d794((struct Struct_0205c570*)allocationWindows->unknown_38_);

    if (g_keyManager.TestKeysPressed(0x601) != 0) {
        if (allocationWindows->unknown_65c_ != 5) {
            if (allocationWindows->unknown_66c_ == 0) {
                allocationWindows->unknown_65c_ = 5;
                SetCursorIndex_0205d7a0(allocationWindows->unknown_38_, 5);
                allocationWindows->unknown_64c_ = isRefreshNeeded;
                isRefreshNeeded = 1;
            }
        } else {
            nextState = 3;
        }
    } else {
        int touchHit = HitTestCursorWindowTouch_0205d97c((TextWindowManager_0205d81c*)allocationWindows->unknown_38_);
        if (touchHit == 2) {
            nextState = 4;
        } else if (g_keyManager.TestKeysPressed(2) != 0) {
            if (previousAddedPoints[allocationWindows->unknown_65c_] == 0) {
                nextState = 4;
            }
        }
    }

    int cursorChange = allocationWindows->cursorChange_648_;
    if (cursorChange == 0) {
        if (allocationWindows->unknown_66c_ >= 0 && allocationWindows->unknown_65c_ < 5) {
            if (g_keyManager.TestKeyRepeat(0x20) != 0 ||
                g_keyManager.TestKeyRepeat(2) != 0 ||
                func_ov013_021842a0((void*)allocationWindows->unknown_38_, 0xa) != 0) {
                allocationWindows->unknown_64c_ = 0;
                if (allocationWindows->unknown_69c_[allocationWindows->unknown_65c_] == 0) {
                    allocationWindows->unknown_688_[allocationWindows->unknown_65c_]--;
                    isRefreshNeeded = 1;
                    if (allocationWindows->unknown_688_[allocationWindows->unknown_65c_] >= 0) {
                        PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 0x5d, 0);
                    } else {
                        allocationWindows->unknown_688_[allocationWindows->unknown_65c_] = 0;
                    }
                }
            } else if (allocationWindows->unknown_66c_ > 0) {
                int isPointAdded = 0;
                allocationWindows->unknown_64c_ = 0;
                int skillPoints = allocationWindows->unknown_674_[allocationWindows->unknown_65c_];
                if (skillPoints != 0x64) {
                    int addedPoints = allocationWindows->unknown_688_[allocationWindows->unknown_65c_];
                    if (skillPoints + addedPoints < 0x64) {
                        if (g_keyManager.TestKeyRepeat(0x611) != 0 ||
                            func_ov013_021842a0((void*)allocationWindows->unknown_38_, 0xb) != 0) {
                            if (allocationWindows->unknown_69c_[allocationWindows->unknown_65c_] == 0) {
                                allocationWindows->unknown_688_[allocationWindows->unknown_65c_]++;
                                isPointAdded = 1;
                                isRefreshNeeded = isPointAdded;
                            }
                        }
                        if (isPointAdded != 0) {
                            PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 0x5d, 0);
                        }
                    }
                }
            }
        }
    } else {
        isRefreshNeeded = 1;
        if (cursorChange == 2 && allocationWindows->unknown_64c_ == cursorChange && previousRow == 5 && allocationWindows->unknown_65c_ == 5) {
            nextState = 3;
        }
        allocationWindows->unknown_64c_ = cursorChange;
    }

    if (nextState >= 0) {
        allocationWindows->unknown_64c_ = 0;
        allocationWindows->state_63c_ = (unsigned char)nextState;
        allocationWindows->unknown_665_ = 0;
        allocationWindows->cursorSpriteFlags_6bc_ &= ~1;
        isQuestionStarted = 1;
        isRefreshNeeded = 1;
        if (allocationWindows->unknown_640_ == 0) {
            PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, isQuestionStarted, 0);
            SetCursorTextWindow_0205dee8((struct TextWindowManager_0205dee8*)allocationWindows->unknown_38_, 4);
            CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0*)allocationWindows->unknown_38_, 0);
        } else {
            PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 5, 0);
        }
        if (allocationWindows->unknown_640_ != 0) {
            OpenSkillPointAllocationMessageWindow_ov013_02185828((unsigned char*)allocationWindows);
        } else {
            StartSkillPointAllocationMessage_ov013_02185774(allocationWindows);
        }
    }

    int totalAddedPoints = 0;
    for (int i = 0; i < 5; i++) {
        totalAddedPoints += allocationWindows->unknown_688_[i];
    }
    allocationWindows->unknown_66c_ = allocationWindows->unknown_668_ - totalAddedPoints;

    if (isQuestionStarted != 0) {
        SetSkillPointAllocationWindowCursorMark_ov013_02186c64(allocationWindows, 0, 1);
    } else if (isRefreshNeeded != 0) {
        RefreshSkillPointAllocationWindowText_ov013_02186bd4(allocationWindows);
    }
#endif
}

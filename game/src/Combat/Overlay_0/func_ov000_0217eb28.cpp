#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Input/Input.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_02109bf4_5;
struct TextWindowManager_0205d0e0_2;
struct TextWindowManager_0205d6a0;
struct TextWindowManager_0205def8;
struct Struct_ov000_02179cdc_2 {
    unsigned char unknown_0_[0xc4];
    unsigned char id_c4_;
};
struct Struct_ov000_0217e870 {
    unsigned char unknown_0_[0x10];
    signed char windowStack_10_[8];
    signed char windowStackTop_18_;
    unsigned char unknown_19_[0xb];
    unsigned char flags_24_;
#if defined(jpn)
    unsigned char unknown_25_[0xa2];
#else
    unsigned char unknown1_25_[0x62];
#endif
    unsigned char isInParty_87_;
};
struct Struct_ov004_021707e8 {
    unsigned char unknown_0_[0x70];
    signed char partyOrder_70_[4];
    unsigned char unknown_74_[0x108];
    int selectedMemberIndex_17c_;
    unsigned char unknown_180_[8];
#if defined(jpn)
    unsigned char unknown_188_[0x1f98 - 0x188];
#else
    unsigned char unknown_188_[0x1bd8];
#endif
    signed char windowStack_1d60_[8];
    signed char windowStackTop_1d68_;
    unsigned char unknown_1d69_[2];
    signed char memberListRow_1d6b_;
    unsigned char unknown_1d6c_[3];
    unsigned char weaponListRow_1d6f_;
    unsigned char unknown_1d70_[0xa];
    unsigned char isJinglePlaying_1d7a_;
};
struct Struct_ov000_0217e870_2 {
    unsigned char unknown_0_[0xf7c];
    unsigned char memberCount_f7c_;
};
extern Struct_02109bf4_5 gMusicManager_02109bf4;
extern "C" int IsJinglePlaying_0209ca2c(void*);
extern "C" void StopJingleAndResumeMusic_0209c73c(Struct_02109bf4_5*);
extern "C" int HitTestCursorWindowTouch_0205d97c(void*);
extern "C" int GetPartyOrderEntryAtMemberListRow_ov000_021815c8(void*);
extern "C" int* func_0202ae18();
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" void SendPartyMemberEquippedItems_ov017_021c3fb4(int, int);
extern "C" void QueuePartyMemberModelLoad_ov017_0218f5a4(GameResources*, int, int, int, int);
extern "C" Struct_ov000_0217e870* FindPartyMemberPanel_ov000_02161318(Struct_ov004_021707e8*, int);
extern "C" int IsPanelMemberIncapacitated_ov000_021719f8(int*);
extern "C" void func_ov000_02171c04(Struct_ov000_0217e870*);
extern "C" Struct_ov000_02179cdc_2* GetLastOpenedTextWindow_0205d888(TextWindowManager_0205d0e0_2*);
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0*, int);
extern "C" void ConfigureBattleMenuCursors_ov000_0217c638(Struct_ov004_021707e8*, int, int);
extern "C" void SetTextWindowVisible_0205def8(TextWindowManager_0205def8*, int, int);

// USA: UpdateBattleMenuMessage_ov000_0217eb28
extern "C" ARM void UpdateBattleMenuMessage_ov000_0217eb28(Struct_ov004_021707e8* battleUI, int panelCount, int enemyTargetCount) {
    if (battleUI->isJinglePlaying_1d7a_) {
        if (IsJinglePlaying_0209ca2c(&gMusicManager_02109bf4)) return;
        StopJingleAndResumeMusic_0209c73c(&gMusicManager_02109bf4);
    }
    int isDismissed = g_keyManager.TestKeysPressed(0x601);
    isDismissed |= g_keyManager.TestKeysPressed(0x802);
    isDismissed |= HitTestCursorWindowTouch_0205d97c(battleUI->unknown_188_) == 2;
    if (!isDismissed) return;
    if (battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_] == 0x20) {
        battleUI->isJinglePlaying_1d7a_ = 0;
        while (battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_] != 2) {
            battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_] = 0;
            battleUI->windowStackTop_1d68_--;
        }
        int equippedMemberIndex = GetPartyOrderEntryAtMemberListRow_ov000_021815c8(battleUI);
        if (IsLocalWirelessOn_0202b7d8(func_0202ae18()))
            SendPartyMemberEquippedItems_ov017_021c3fb4(equippedMemberIndex, 1);
        GameResources* gameResources = GetGameResources();
        BackgroundLoader::GetInstance();
        QueuePartyMemberModelLoad_ov017_0218f5a4(gameResources, equippedMemberIndex, 1, 0, 0);
        Struct_ov000_0217e870* equippedMemberPanel = FindPartyMemberPanel_ov000_02161318(battleUI, equippedMemberIndex);
        if (!equippedMemberPanel) return;
        if (IsPanelMemberIncapacitated_ov000_021719f8((int*)equippedMemberPanel)) {
            equippedMemberPanel->windowStack_10_[equippedMemberPanel->windowStackTop_18_] = 0x64;
            equippedMemberPanel->flags_24_ &= ~4;
        }
        func_ov000_02171c04(equippedMemberPanel);
        Struct_ov000_02179cdc_2* textWindow = GetLastOpenedTextWindow_0205d888((TextWindowManager_0205d0e0_2*)battleUI->unknown_188_);
        while (textWindow) {
            if (textWindow->id_c4_ == 2) break;
            CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)battleUI->unknown_188_, 0);
            textWindow = GetLastOpenedTextWindow_0205d888((TextWindowManager_0205d0e0_2*)battleUI->unknown_188_);
        }
        unsigned char memberCount = ((Struct_ov000_0217e870_2*)GetParty_02010828(GameState::GetInstance()))->memberCount_f7c_;
        for (unsigned char i = 0; i < memberCount; i++) {
            int memberIndex = battleUI->partyOrder_70_[i];
            Struct_ov000_0217e870* panel = FindPartyMemberPanel_ov000_02161318(battleUI, memberIndex);
            if (panel && !IsPanelMemberIncapacitated_ov000_021719f8((int*)panel) && panel->isInParty_87_) {
                battleUI->selectedMemberIndex_17c_ = memberIndex;
                break;
            }
        }
        ConfigureBattleMenuCursors_ov000_0217c638(battleUI, panelCount, enemyTargetCount);
        SetTextWindowVisible_0205def8((TextWindowManager_0205def8*)battleUI->unknown_188_, 1, 1);
        SetTextWindowVisible_0205def8((TextWindowManager_0205def8*)battleUI->unknown_188_, 1, 2);
        SetTextWindowVisible_0205def8((TextWindowManager_0205def8*)battleUI->unknown_188_, 1, 5);
        battleUI->memberListRow_1d6b_ = -1;
        battleUI->weaponListRow_1d6f_ = 0;
    } else {
        CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)battleUI->unknown_188_, 0);
        battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_] = 0;
        battleUI->windowStackTop_1d68_--;
        ConfigureBattleMenuCursors_ov000_0217c638(battleUI, panelCount, enemyTargetCount);
    }
}

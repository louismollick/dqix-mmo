#include <globaldefs.h>

#if defined(jpn)
extern unsigned int data_ov000_02184704[4];
#endif

struct TextWindowManager_0205d81c;
struct Struct_0205c570;
struct TextWindowManager_0205d6a0;
struct SoundEffectManager_02108760;
struct Struct_ov000_021735d0_2;
struct Struct_ov000_021735d0_3;
extern "C" void SetTextWindowPalette_0205deb4(struct TextWindowManager_0205d81c* windowManager, int windowId, int palette);
extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570* windowManager);
extern "C" int IsBattleMenuConfirmPressed_ov000_0217c594(void* battleUI, int delay);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" void* GetCursorItemData_ov000_021815e4(char* battleUI);
extern "C" int GetPartyOrderEntryAtMemberListRow_ov000_021815c8(void* battleUI);
extern "C" int GetEquipRestrictions_020dd4c4(int memberIndex, void* item);
extern "C" struct Struct_ov000_021735d0_2* GetSelectedMemberPanel_ov000_0217f8c0(struct Struct_ov000_021735d0_3* battleUI);
extern "C" void OpenPanelMenu_ov000_02176634(void* battleUI, struct Struct_ov000_021735d0_2* panel, int windowId, int panelCount, int enemyTargetCount);
extern "C" int IsBattleMenuCancelPressed_ov000_0217c5f4(void* battleUI);
extern "C" void CloseTextWindows_0205d6a0(struct TextWindowManager_0205d6a0* windowManager, int isAll);
extern "C" void ConfigureBattleMenuCursors_ov000_0217c638(void* battleUI, int panelCount, int enemyTargetCount);
extern "C" void RebuildBattleMenuWindowText_ov000_02176e3c(void* battleUI, struct Struct_ov000_021735d0_2* panel, int windowId, int panelCount, int enemyTargetCount, int hasCursorMark);

extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;

struct Struct_ov000_0217db4c {
    char unknown_0_[0x188];
    char windowManager_188_[0x240 - 0x188];
    unsigned char cursorMarkWindowId_240_;
    char unknown_241_[0x956 - 0x241];
    unsigned char confirmDelayCount_956_;
#if defined(jpn)
    char unknown_957_[0x1f98 - 0x957];
#else
    char unknown1_957_[0x1d60 - 0x957];
#endif
    signed char windowStack_1d60_[8];
    signed char windowStackTop_1d68_;
    char unknown_1d69_[0x1d6f - 0x1d69];
    signed char itemCursorIndex_1d6f_;
    char unknown_1d70_[2];
    unsigned short flags_1d72_;
};

// USA: UpdateBattleEquipItemMenu_ov000_0217db4c
extern "C" ARM void UpdateBattleEquipItemMenu_ov000_0217db4c(struct Struct_ov000_0217db4c* battleUI, int panelCount, int enemyTargetCount) {
    battleUI->flags_1d72_ |= 0x100;
    SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c*)battleUI->windowManager_188_, 0x21, 0);
    signed char previousCursorIndex = battleUI->itemCursorIndex_1d6f_;
    int cursorIndex = GetCursorIndex_0205d794((struct Struct_0205c570*)battleUI->windowManager_188_);
    battleUI->itemCursorIndex_1d6f_ = cursorIndex;
    if (previousCursorIndex != cursorIndex) {
        return;
    }
    if (IsBattleMenuConfirmPressed_ov000_0217c594(battleUI, 5)) {
        battleUI->confirmDelayCount_956_ = 0;
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        battleUI->cursorMarkWindowId_240_ = 7;
        void* itemData = GetCursorItemData_ov000_021815e4((char*)battleUI);
#if defined(jpn)
        int equipRestrictions = GetEquipRestrictions_020dd4c4(GetPartyOrderEntryAtMemberListRow_ov000_021815c8(battleUI), itemData);
        if (equipRestrictions != 0) {
            for (unsigned char i = 0; data_ov000_02184704[i] != 0; i++) {
                if (equipRestrictions & data_ov000_02184704[i]) {
                    battleUI->windowStackTop_1d68_++;
                    battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_] = 0x1f;
                    OpenPanelMenu_ov000_02176634(battleUI, GetSelectedMemberPanel_ov000_0217f8c0((struct Struct_ov000_021735d0_3*)battleUI), 0x1f, panelCount, enemyTargetCount);
                    return;
                }
            }
            return;
        }
#else
        GetEquipRestrictions_020dd4c4(GetPartyOrderEntryAtMemberListRow_ov000_021815c8(battleUI), itemData);
#endif
        battleUI->windowStackTop_1d68_++;
        battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_] = 0x20;
        OpenPanelMenu_ov000_02176634(battleUI, GetSelectedMemberPanel_ov000_0217f8c0((struct Struct_ov000_021735d0_3*)battleUI), battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_], panelCount, enemyTargetCount);
    } else if (IsBattleMenuCancelPressed_ov000_0217c5f4(battleUI)) {
        battleUI->confirmDelayCount_956_ = 0;
        CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0*)battleUI->windowManager_188_, 0);
        CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0*)battleUI->windowManager_188_, 0);
        battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_] = 0;
        battleUI->windowStackTop_1d68_--;
        ConfigureBattleMenuCursors_ov000_0217c638(battleUI, panelCount, enemyTargetCount);
        RebuildBattleMenuWindowText_ov000_02176e3c(battleUI, GetSelectedMemberPanel_ov000_0217f8c0((struct Struct_ov000_021735d0_3*)battleUI), battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_], panelCount, enemyTargetCount, 0);
    }
}

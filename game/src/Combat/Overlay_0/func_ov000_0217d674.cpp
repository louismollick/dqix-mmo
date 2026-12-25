#include <globaldefs.h>

struct Struct_ov000_0217d674 {
    char unknown_0_[0x10];
    unsigned char windowStack_10_[8];
    signed char windowStackTop_18_;
};

struct Struct_ov000_02178d28_2 {
    char unknown_0_[0x68];
    int unknown_68_;
    char unknown_6c_[0x70 - 0x6c];
    signed char partyOrder_70_[0x17c - 0x70];
    int selectedMemberIndex_17c_;
    char unknown_180_[0x188 - 0x180];
#if defined(jpn)
    char unknown_188_[0x1f98 - 0x188];
#else
    char unknown_188_[0x1d60 - 0x188];
#endif
    unsigned char windowStack_1d60_[8];
    signed char windowStackTop_1d68_;
    char unknown_1d69_[2];
    signed char memberListRow_1d6b_;
    char unknown_1d6c_[2];
    unsigned char weaponTypeRow_1d6e_;
    char unknown_1d6f_[3];
    unsigned short flags_1d72_;
};

struct SoundEffectManager_02108760;
struct Struct_ov000_021735d0_2;

extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;

struct Struct_0205c570;
extern "C" int GetCursorIndex_0205d794(Struct_0205c570*);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
struct TextWindowManager_0205d6a0;
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0*, int);
struct Struct_ov000_021735d0_3;
extern "C" struct Struct_ov000_021735d0_2* GetSelectedMemberPanel_ov000_0217f8c0(Struct_ov000_021735d0_3*);
extern "C" int IsBattleMenuCancelPressed_ov000_0217c5f4(void*);
extern "C" int func_ov000_0218155c(void*);
struct TextWindowManager_0205d81c;
extern "C" void UpdateTextWindowPageNumberShown_ov000_0217a9d0(int, int, int, TextWindowManager_0205d81c*);
struct TextWindowManager_0205def8;
extern "C" void SetTextWindowVisible_0205def8(TextWindowManager_0205def8*, int, int);
extern "C" int func_020dd3cc(int arg0);
extern "C" int IsBattleMenuConfirmPressed_ov000_0217c594(Struct_ov000_02178d28_2* battleUI, int delay);
extern "C" int AddEquippedWeaponTypeBit_ov000_0217c514(int memberIndex, int weaponTypeMask);
extern "C" Struct_ov000_0217d674* FindPartyMemberPanel_ov000_02161318(Struct_ov000_02178d28_2* battleUI, int memberIndex);
extern "C" void ExpandSelectedMemberPanel_ov000_02175258(Struct_ov000_02178d28_2* battleUI);
extern "C" void OpenPanelMenu_ov000_02176634(Struct_ov000_02178d28_2* battleUI, void* panel, int windowId, int panelCount, int enemyTargetCount);
extern "C" void ConfigureBattleMenuCursors_ov000_0217c638(Struct_ov000_02178d28_2* battleUI, int panelCount, int enemyTargetCount);

// USA: UpdateBattleEquipmentMemberList_ov000_0217d674
extern "C" ARM void UpdateBattleEquipmentMemberList_ov000_0217d674(Struct_ov000_02178d28_2* battleUI, int panelCount, int enemyTargetCount) {
    battleUI->flags_1d72_ |= 0x100;
    battleUI->memberListRow_1d6b_ = GetCursorIndex_0205d794((Struct_0205c570*)battleUI->unknown_188_);
    if (IsBattleMenuConfirmPressed_ov000_0217c594(battleUI, 0) != 0) {
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        int memberIndex = battleUI->partyOrder_70_[battleUI->memberListRow_1d6b_];
        battleUI->weaponTypeRow_1d6e_ = 0;
        battleUI->unknown_68_ = func_020dd3cc(memberIndex);
        battleUI->unknown_68_ = AddEquippedWeaponTypeBit_ov000_0217c514(memberIndex, battleUI->unknown_68_);
        if (battleUI->unknown_68_ == 0) {
            battleUI->windowStackTop_1d68_ = battleUI->windowStackTop_1d68_ + 1;
            battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_] = 0x2b;
            OpenPanelMenu_ov000_02176634(battleUI, FindPartyMemberPanel_ov000_02161318(battleUI, battleUI->selectedMemberIndex_17c_), 0x2b, panelCount, enemyTargetCount);
            return;
        }
        battleUI->selectedMemberIndex_17c_ = memberIndex;
        Struct_ov000_0217d674* memberPanel = FindPartyMemberPanel_ov000_02161318(battleUI, memberIndex);
        if (memberPanel == NULL) {
            return;
        }
        memberPanel->windowStack_10_[memberPanel->windowStackTop_18_] = 1;
        ExpandSelectedMemberPanel_ov000_02175258(battleUI);
        battleUI->windowStackTop_1d68_ = battleUI->windowStackTop_1d68_ + 1;
        battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_] = 6;
        OpenPanelMenu_ov000_02176634(battleUI, GetSelectedMemberPanel_ov000_0217f8c0((Struct_ov000_021735d0_3*)battleUI), 6, panelCount, enemyTargetCount);
        UpdateTextWindowPageNumberShown_ov000_0217a9d0(6, func_ov000_0218155c(battleUI), 4, (TextWindowManager_0205d81c*)battleUI->unknown_188_);
        SetTextWindowVisible_0205def8((TextWindowManager_0205def8*)battleUI->unknown_188_, 0, 1);
        SetTextWindowVisible_0205def8((TextWindowManager_0205def8*)battleUI->unknown_188_, 0, 2);
        SetTextWindowVisible_0205def8((TextWindowManager_0205def8*)battleUI->unknown_188_, 0, 5);
    } else if (IsBattleMenuCancelPressed_ov000_0217c5f4(battleUI) != 0) {
        CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)battleUI->unknown_188_, 0);
        battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_] = 0;
        battleUI->windowStackTop_1d68_ = battleUI->windowStackTop_1d68_ - 1;
        ConfigureBattleMenuCursors_ov000_0217c638(battleUI, panelCount, enemyTargetCount);
    }
}

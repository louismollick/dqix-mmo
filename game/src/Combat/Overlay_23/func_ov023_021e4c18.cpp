#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Input/Input.h"
#include "Graphics/BGLayer.h"

extern "C" int FindTouchedLayoutGroup_ov023_021e29d0(char* layout);
extern "C" void func_ov023_021e2ce8(int arg0, void* arg1);
struct BGLayer_0204af14;
extern "C" void LoadPartyMemberColors_020dc7e8(int destination, int partyMemberIndex);
struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern "C" void ReloadEquipMenuEquippedItems_ov005_021551d4(void* equipMenuUI);
extern "C" void ShowSelectedEquipItemInfo_ov005_021551fc(char* equipMenuUI, int memberIndex, int isRestart);
typedef void (*Type_ov023_021e4c18)(char*, int, int);

struct Struct_ov023_021e4c18 {
    void* pEquipMenuUI_0_;
    char unknown_4_[0xc8 - 0x4];
    void* pSpriteSet_c8_;
    char unknown_cc_[0xd4 - 0xcc];
    char unknown_d4_[1];
#if defined(jpn)
    char unknown_d5_[0x130 - 0xd5];
#else
    char unknown1_d5_[0x134 - 0xd5];
#endif

    int unknown_134_;
    char unknown_138_[0x4e5 - 0x138];
    signed char mode_4e5_;
    char unknown_4e6_[0x4e8 - 0x4e6];
    int selectableCount_4e8_;
    int selectableMembers_4ec_[4];
    int memberIndex_4fc_;
#if defined(jpn)
    char unknown1_4fc_[0x56c - 0x4fc];
#else
    char unknown_500_[0x634 - 0x500];
#endif

    unsigned short flags_634_;
};

// USA: SwitchEquipMenuMember_ov023_021e4c18
extern "C" ARM void SwitchEquipMenuMember_ov023_021e4c18(struct Struct_ov023_021e4c18* equipMenu) {
#if defined(jpn)
 enum {Enum_ov023_021e4c18_3716=0xe80, Enum_ov023_021e4c18_15820=0x3d44};
#else
 enum {Enum_ov023_021e4c18_3716=0xe84, Enum_ov023_021e4c18_15820=0x3dcc};
#endif
    unsigned short menuFlags = equipMenu->flags_634_;
    if (menuFlags & 0x40) return;
    if (!(menuFlags & 0x80)) return;

    GameState* gameState = GameState::GetInstance();

    int memberSlot = -1;
    int i;
    for (i = 0; i < 4; i++) {
        if (equipMenu->memberIndex_4fc_ == equipMenu->selectableMembers_4ec_[i]) {
            memberSlot = i;
            break;
        }
    }

    int isSwitchRequested = 0;
    if (g_touchInput.pressed_ != 0) {
        if (FindTouchedLayoutGroup_ov023_021e29d0((char*)equipMenu + 0xd4) == 0x21) isSwitchRequested = 1;
    }
    if (!isSwitchRequested) {
        if (g_keyManager.TestKeysPressed(0x800) != 0) isSwitchRequested = 1;
    }
    if (!isSwitchRequested) return;

    GameObject* member;
    for (;;) {
        memberSlot = memberSlot + isSwitchRequested;
        if (memberSlot < 0) memberSlot = equipMenu->selectableCount_4e8_ - 1;
        if (memberSlot > equipMenu->selectableCount_4e8_ - 1) memberSlot = 0;
        member = gameState->GetGameObjectByIndex(equipMenu->selectableMembers_4ec_[memberSlot]);
        if (member != 0) break;
    }

    if (equipMenu->memberIndex_4fc_ == equipMenu->selectableMembers_4ec_[memberSlot]) return;

    equipMenu->flags_634_ |= 0x400;

    if (equipMenu->pEquipMenuUI_0_ != 0) {
        int memberIndex = equipMenu->selectableMembers_4ec_[memberSlot];
        signed char partyMemberIndex = (signed char)memberIndex;
        struct BGLayer_0204af14* bgLayer = (struct BGLayer_0204af14*)((char*)equipMenu->pEquipMenuUI_0_ + Enum_ov023_021e4c18_3716);
        if (bgLayer != 0) {
            if (((void*)((BGLayer*)(bgLayer))->GetSprite(1)) != 0) {
                LoadPartyMemberColors_020dc7e8(5, partyMemberIndex);
            }
        }
    }

#if defined(jpn)

#else
    func_ov023_021e2ce8(equipMenu->selectableMembers_4ec_[memberSlot], equipMenu->pSpriteSet_c8_);
#endif

    member = gameState->GetGameObjectByIndex(equipMenu->selectableMembers_4ec_[memberSlot]);
    unsigned short classFlags = member->obj3D_.unknown_0_;
    if ((classFlags & 0x1000) || (classFlags & 0x800) || (classFlags & 0x200)) {
        if (equipMenu->unknown_134_ > 0) return;

        equipMenu->memberIndex_4fc_ = equipMenu->selectableMembers_4ec_[memberSlot];
        equipMenu->flags_634_ = equipMenu->flags_634_ | 0x54;

        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);

        if (equipMenu->mode_4e5_ != 3) return;
        if (equipMenu->pEquipMenuUI_0_ == 0) return;

        ReloadEquipMenuEquippedItems_ov005_021551d4(equipMenu->pEquipMenuUI_0_);
        *(int*)((char*)equipMenu->pEquipMenuUI_0_ + Enum_ov023_021e4c18_15820) |= 0x200;
        ((Type_ov023_021e4c18)(void*)&ShowSelectedEquipItemInfo_ov005_021551fc)((char*)equipMenu->pEquipMenuUI_0_, equipMenu->memberIndex_4fc_, 1);
    }
}

#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif
#if defined(jpn)
#define LOW_REGION(j,u) (j)
#else
#define LOW_REGION(j,u) (u)
#endif

struct Struct_0201099c_3;

struct Struct_ov000_02176634_5 {
    char* pSingularText_0_;
    char* pPluralText_4_;
    unsigned int unknown_8_;
};

struct Struct_ov000_02176634_9 {
    Struct_ov000_02176634_5* pActorNoun_0_;
    char unknown_4_[0x10 - 0x4];
    Struct_ov000_02176634_5* pTargetNoun_10_;
    char unknown_14_[0x18 - 0x14];
    Struct_ov000_02176634_5* pItemNoun_18_;
    char unknown_1c_[LOW_REGION(0x28,0x5c) - 0x1c];
    char* pTextBuffer_5c_;
#if defined(jpn)
    char* inline_ov000_02176634_2() const { char* var0 = pTextBuffer_5c_; return var0; }
#endif
};

struct Struct_ov000_02176634_10 {
    char unknown_0_[0xa0];
    short nextWidth_a0_;
    short nextHeight_a2_;
    short nextX_a4_;
    short nextY_a6_;
    short nextTextX_a8_;
    short nextTextY_aa_;
    short nextCharacterAdvance_ac_;
    short nextLineHeight_ae_;
    unsigned char unknown_b0_;
    unsigned char nextWindowId_b1_;
};

struct Struct_ov000_02176634_11 {
    char unknown_0_[0x70];
    signed char partyOrder_70_[0xb8 - 0x70];
    char stringList_b8_[0x188 - 0xb8];
    Struct_ov000_02176634_10 windowManager_188_;
    char unknown_23a_[LOW_REGION(0x1fa3,0x1d6b) - 0x188 - sizeof(Struct_ov000_02176634_10)];
    signed char memberListRow_1d6b_;
    char unknown_1d6c_[0x1d7a - 0x1d6c];
    unsigned char isJinglePlaying_1d7a_;
};

struct Struct_ov000_02176634 {
    char unknown_0_[0x1e];
    short abilityIndex_1e_;
    char unknown_20_[0x44 - 0x20];
    int x_44_;
    int y_48_;
    int memberIndex_4c_;
};

struct Struct_ov000_02176634_2 {
    unsigned int unknown_0_;
    unsigned int id_4_0_ : 12;
    unsigned int unknown_5_4_ : 20;
    char unknown_8_[0x2c - 0x8];
    unsigned int unknown_2c_0_ : 10;
    unsigned int afterEffectType_2d_2_ : 4;
    unsigned int unknown_2d_6_ : 18;
};

struct Struct_ov000_02176634_3 {
    void* unknown_0_;
    int unknown_4_;
    unsigned int category_8_0_ : 4;
    unsigned int subcategory_8_4_ : 5;
    unsigned int unknown_9_1_ : 9;
    unsigned int isCursed_a_2_ : 1;
    unsigned int unknown_a_3_ : 13;
    char unknown_c_[0x18 - 0xc];
    short itemId_18_;
};

struct Struct_ov000_02176634_4 {
    char unknown_0_[0x4c];
    int memberIndex_4c_;
};

struct Struct_ov000_02176634_6 {
    char unknown_0_[0x14];
    unsigned int statusFlags_14_;
};

struct Struct_ov000_02176634_7 {
#if defined(jpn)
    char unknown_0_[0x134];
    char* unknown_134_;
    char* inline_ov000_02176634() const { char* var0 = unknown_134_; return var0; }
#else
    char unknown1_0_[0x138];
#endif
    Struct_ov000_02176634_6* pCurrentStats_138_;
};

struct Struct_ov000_02176634_8 {
    char unknown_0_[0xa8];
    unsigned int statusFlags_a8_;
};

extern "C" void OpenPartyCommandMenu_ov000_02177184(Struct_ov000_02176634_11*, Struct_ov000_02176634*, int, int);
extern "C" void func_ov000_02177454(Struct_ov000_02176634_11*, Struct_ov000_02176634*, int, int);
extern "C" void OpenBattleTacticsMemberMenu_ov000_0217768c(Struct_ov000_02176634_11*, Struct_ov000_02176634*, int, int);
extern "C" void OpenBattleTacticsMenu_ov000_021779b4(Struct_ov000_02176634_11*, Struct_ov000_02176634*, int, int);
extern "C" void OpenBattlePartyMemberWeaponMenu_ov000_02177bf0(Struct_ov000_02176634_11*, Struct_ov000_02176634*, int, int);
extern "C" void func_ov000_02177e50(Struct_ov000_02176634_11*, Struct_ov000_02176634*, int, int);
extern "C" void func_ov000_02178074(Struct_ov000_02176634_11*, Struct_ov000_02176634*, int, int);
extern "C" void func_ov000_021784d4(Struct_ov000_02176634_11*, Struct_ov000_02176634*, int, int);
struct Struct_ov000_02170fd0;
extern "C" void OpenPanelCommandMenu_ov000_02170fd0(Struct_ov000_02170fd0*, int);
extern "C" void func_ov000_021787b8(Struct_ov000_02176634_11*, Struct_ov000_02176634*, int, int);
extern "C" void func_ov000_02178ba8(Struct_ov000_02176634_11*, Struct_ov000_02176634*, int, int);
extern "C" void func_ov000_02179018(Struct_ov000_02176634_11*, Struct_ov000_02176634*, int, int);
extern "C" void func_ov000_021794cc(Struct_ov000_02176634_11*, Struct_ov000_02176634*, int, int);
extern "C" void OpenPanelAllyTargetMenu_ov000_0217992c(Struct_ov000_02176634_11*, Struct_ov000_02176634*, int, int);
extern "C" void func_ov000_02179b70(Struct_ov000_02176634_11*, Struct_ov000_02176634*, int, int);
extern "C" void func_ov000_02179f94(Struct_ov000_02176634_11*, Struct_ov000_02176634*, int, int);
extern "C" void func_ov000_0217a514(Struct_ov000_02176634_11*, Struct_ov000_02176634*, int, int);
extern "C" Struct_ov000_02176634_9* GetMessageWindow_020421a0();
extern "C" void ClearMessageParams_02046380(Struct_ov000_02176634_9*);
extern "C" void __clear(void*, int);
extern "C" void InitNoun_020e46c4(void*);
extern "C" void* memset(void*, int, unsigned int);
extern "C" void InitPartyMemberNoun_020e4bf4(void*, int);
struct Struct_02046574_2;
extern "C" void SetMessageString_02046574(Struct_02046574_2*, int, char*);
extern "C" Struct_ov000_02176634_4* FindPartyMemberPanel_ov000_02161318(Struct_ov000_02176634_11*, int);
extern "C" Struct_ov000_02176634_2* GetPanelAbility_ov000_0217199c(void*, int);
extern "C" int GetPartyOrderEntryAtMemberListRow_ov000_021815c8(void*);
extern "C" Struct_ov000_02176634_3* GetCursorItemData_ov000_021815e4(char*);
extern "C" Struct_ov000_02176634_8* func_02053c6c(unsigned char*);
struct PartyMember_02054000;
extern "C" Struct_ov000_02176634_3* GetEquippedWeaponItemData_02054000(PartyMember_02054000*);
extern "C" void func_020dcf7c(int, void*);
extern "C" void PlayJingle_0209c6d8(void*, int);
extern "C" void AddEquipmentToBag_0207c378(char*, short, int, int);
extern "C" void SetEquippedItem_02052d7c(Struct_ov000_02176634_7*, int, short);
struct EquipmentBag_0207c484;
extern "C" void RemoveEquipmentFromBag_0207c484(EquipmentBag_0207c484*, int, int, int);
extern "C" void SetStatusFlags_020483f0(unsigned char*, unsigned short);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int, int, int, int);
extern "C" void func_02046608(Struct_ov000_02176634_9*, int, char*, char*, int, int, unsigned char);
extern "C" void ConfigurePanelMenuCursors_ov000_0217ab8c(Struct_ov000_02176634*, int, int);
#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(Struct_ov000_02176634_10*, char*, int, int, int, int, int);
extern "C" void func_0203bdf4(void*, char*);
extern "C" int GetEquipRestrictions_020dd4c4(int, Struct_ov000_02176634_3*);
extern "C" void func_020474a8(Struct_ov000_02176634_9*, int, char*, char*);
extern "C" int AppendText_02042058(char*, const char*);
extern unsigned int data_ov000_02184550[];
#else
extern "C" void OpenTextWindow_0205d304(Struct_ov000_02176634_10*, char*, int, int, int, int, int, int);
#endif

struct Struct_ov000_0218352a {
    unsigned short id_0_;
    short unknown_2_;
};

extern Struct_ov000_0218352a data_ov000_0218352a[];
extern Struct_ov000_0218352a data_ov000_0218352c[];
extern char gMusicManager_02109bf4[];

// USA: OpenPanelMenu_ov000_02176634
extern "C" ARM void OpenPanelMenu_ov000_02176634(Struct_ov000_02176634_11* battleUI, Struct_ov000_02176634* panel, int windowId, int panelCount, int enemyTargetCount) {
#if defined(jpn)
    char* text;
#endif
    int panelX;
    int panelY;
    short tileX;
    short tileY;
    Struct_ov000_02176634_3* itemData;
    char* party;
    Struct_ov000_02176634_7* partyMemberBase;
    Struct_ov000_02176634_8* memberData;
    short itemId;
    int isWeaponCursed;
#if !defined(jpn)
    char* text;
#endif
    int partyMemberIndex;
    if (windowId < 0 || panel == NULL) {
        return;
    }
    panelX = panel->x_44_;
    panelY = panel->y_48_;
    switch (windowId) {
    case 1:
        OpenPartyCommandMenu_ov000_02177184(battleUI, panel, panelCount, enemyTargetCount);
        return;
    case 2:
        func_ov000_02177454(battleUI, panel, panelCount, enemyTargetCount);
        return;
    case 3:
        OpenBattleTacticsMemberMenu_ov000_0217768c(battleUI, panel, panelCount, enemyTargetCount);
        return;
    case 4:
        OpenBattleTacticsMenu_ov000_021779b4(battleUI, panel, panelCount, enemyTargetCount);
        return;
    case 5:
        OpenBattlePartyMemberWeaponMenu_ov000_02177bf0(battleUI, panel, panelCount, enemyTargetCount);
        return;
    case 6:
        func_ov000_02177e50(battleUI, panel, panelCount, enemyTargetCount);
        return;
    case 7:
        func_ov000_02178074(battleUI, panel, panelCount, enemyTargetCount);
        return;
    case 8:
        func_ov000_021784d4(battleUI, panel, panelCount, enemyTargetCount);
        return;
    case 13:
        OpenPanelCommandMenu_ov000_02170fd0((Struct_ov000_02170fd0*)panel, 0);
        return;
    case 14:
        func_ov000_021787b8(battleUI, panel, panelCount, enemyTargetCount);
        return;
    case 15:
        func_ov000_02178ba8(battleUI, panel, panelCount, enemyTargetCount);
        return;
    case 16:
        func_ov000_02179018(battleUI, panel, panelCount, enemyTargetCount);
        return;
    case 17:
        func_ov000_021794cc(battleUI, panel, panelCount, enemyTargetCount);
        return;
    case 18:
    case 19:
    case 20:
        OpenPanelAllyTargetMenu_ov000_0217992c(battleUI, panel, panelCount, enemyTargetCount);
        return;
    case 21:
        func_ov000_02179b70(battleUI, panel, panelCount, enemyTargetCount);
        return;
    case 23:
        func_ov000_02179f94(battleUI, panel, panelCount, enemyTargetCount);
        return;
    case 25:
        func_ov000_0217a514(battleUI, panel, panelCount, enemyTargetCount);
        return;
    }

    Struct_ov000_02176634_9* messageWindow = GetMessageWindow_020421a0();
    ClearMessageParams_02046380(messageWindow);
#if defined(jpn)
    char memberName[0x20];
    __clear(memberName, 0x20);
    int nextWindowId;
    text = GetMessageWindow_020421a0()->inline_ov000_02176634_2();
    memset(text, 0, 0x800);
    memset(text, 0, 0x800);
    func_0203bdf4((char*)panel + 0x88, memberName);
    tileX = (panelX >> 3) + 9;
    tileY = (short)(panelY >> 3) + 1;
    switch (windowId) {
    case 0xc:
        nextWindowId = 0xc;
        AppendText_02042058(text, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7554)));
        break;
    case 0x29:
        nextWindowId = 0x29;
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7558)));
        func_020474a8(messageWindow, 10, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7555)), text);
        break;
    case 0x2a:
        nextWindowId = 0x2a;
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7557)));
        func_020474a8(messageWindow, 10, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7555)), text);
        break;
    case 0x2b: {
        Struct_ov000_02176634_4* memberPanel = FindPartyMemberPanel_ov000_02161318(battleUI, battleUI->partyOrder_70_[battleUI->memberListRow_1d6b_]);
        if (memberPanel != NULL) {
            memset(memberName, 0, 0x20);
            func_0203bdf4((char*)memberPanel + 0x88, memberName);
        }
        nextWindowId = 0x2b;
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, memberName);
        func_020474a8(messageWindow, 10, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x23)), text);
        break;
    }
    case 0x1a: {
        short stringId = 0x7544;
        Struct_ov000_02176634_2* ability = GetPanelAbility_ov000_0217199c(panel, panel->abilityIndex_1e_);
        if (ability != NULL && ability->afterEffectType_2d_2_ == 6) stringId = 0x22;
        nextWindowId = 0x1a;
        AppendText_02042058(text, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(stringId)));
        break;
    }
    case 0x1b:
        nextWindowId = 0x1b;
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, memberName);
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7545)));
        func_020474a8(messageWindow, 10, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7547)), text);
        break;
    case 0x1c:
        nextWindowId = 0x1c;
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, memberName);
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7546)));
        func_020474a8(messageWindow, 10, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7547)), text);
        break;
    case 0x1d:
        nextWindowId = 0x1d;
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, memberName);
        func_020474a8(messageWindow, 10, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7548)), text);
        break;
    case 0x1e: {
        short stringId = 0x18;
        Struct_ov000_02176634_2* ability = GetPanelAbility_ov000_0217199c(panel, panel->abilityIndex_1e_);
        if (ability != NULL) {
            for (int i = 0; data_ov000_0218352a[i].id_0_ != 0; i++) {
                if (data_ov000_0218352a[i].id_0_ == ability->id_4_0_) {
                    stringId = data_ov000_0218352c[i].id_0_;
                    break;
                }
            }
        }
        nextWindowId = 0x1e;
        func_020474a8(messageWindow, 10, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(stringId)), text);
        break;
    }
    case 0x1f: {
        Struct_ov000_02176634_3* itemData = GetCursorItemData_ov000_021815e4((char*)battleUI);
        int equipRestrictions = GetEquipRestrictions_020dd4c4(GetPartyOrderEntryAtMemberListRow_ov000_021815c8(battleUI), itemData);
        short stringId = 0x1a;
        for (unsigned char i = 0; data_ov000_02184550[i] != 0; i++) {
            if (equipRestrictions & data_ov000_02184550[i]) {
                stringId = (short)(i + 0x1a);
                break;
            }
        }
        nextWindowId = 0x1f;
        func_020474a8(messageWindow, 10, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(stringId)), text);
        break;
    }
    case 0x20: {
        battleUI->isJinglePlaying_1d7a_ = 0;
        short stringId = 0x14;
        partyMemberIndex = GetPartyOrderEntryAtMemberListRow_ov000_021815c8(battleUI);
        itemData = GetCursorItemData_ov000_021815e4((char*)battleUI);
        GameState* gameState = GameState::GetInstance();
        party = (char*)GetParty_02010828(gameState);
        partyMemberBase = (Struct_ov000_02176634_7*)GetPartyMemberBaseByIndex_0200ff1c(gameState, partyMemberIndex);
        memberData = func_02053c6c((unsigned char*)partyMemberBase);
        Struct_ov000_02176634_3* weaponItemData = GetEquippedWeaponItemData_02054000((PartyMember_02054000*)partyMemberBase);
        nextWindowId = 0x20;
        itemId = itemData->itemId_18_;
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, partyMemberBase->inline_ov000_02176634());
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, (char*)itemData->unknown_4_);

        if (weaponItemData != NULL && itemData->itemId_18_ == weaponItemData->itemId_18_) {
            stringId += 2;
            itemId = -1;
        }
        isWeaponCursed = 0;
        if (weaponItemData != NULL && weaponItemData->itemId_18_ > 0 && weaponItemData->category_8_0_ == 0 && weaponItemData->subcategory_8_4_ <= 0xb && weaponItemData->isCursed_a_2_) {
            isWeaponCursed = 1;
            stringId = 0x25;
            SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, (char*)weaponItemData->unknown_4_);
            PlayJingle_0209c6d8(gMusicManager_02109bf4, 0x3d);
            battleUI->isJinglePlaying_1d7a_ = 1;
        }
        if (isWeaponCursed == 0) {
            if (weaponItemData != NULL) {
                AddEquipmentToBag_0207c378(party + 0x1d4, weaponItemData->itemId_18_, 1, weaponItemData->category_8_0_);
            }
            SetEquippedItem_02052d7c(partyMemberBase, 7, itemId);
            RemoveEquipmentFromBag_0207c484((EquipmentBag_0207c484*)(party + 0x1d4), itemId, 1, 0);
            if (partyMemberBase->pCurrentStats_138_->statusFlags_14_ & 1) stringId++;
            if (itemData->isCursed_a_2_) {
                stringId = 0x24;
                SetStatusFlags_020483f0((unsigned char*)partyMemberBase, 4);
                memberData->statusFlags_a8_ |= 4;
                QueuePartyMemberStatusPacket_ov017_021c9e00(partyMemberIndex, 0, 0, 1);
                PlayJingle_0209c6d8(gMusicManager_02109bf4, 0x3d);
                battleUI->isJinglePlaying_1d7a_ = 1;
            }
        }
        func_020474a8(messageWindow, 10, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(stringId)), text);
        break;
    }
    case 0x25:
        nextWindowId = 0x25;
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, memberName);
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7545)));
        func_020474a8(messageWindow, 10, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7555)), text);
        break;
    case 0x26:
        nextWindowId = 0x26;
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, memberName);
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7546)));
        func_020474a8(messageWindow, 10, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7555)), text);
        break;
    case 0x27:
        nextWindowId = 0x27;
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, memberName);
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7556)));
        func_020474a8(messageWindow, 10, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7555)), text);
        break;
    case 0x28:
        nextWindowId = 0x28;
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7559)));
        func_020474a8(messageWindow, 10, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7555)), text);
        break;
    default:
        return;
    }

#else
    char singularText[0x80];
    char pluralText[0x80];
    __clear(singularText, 0x80);
    __clear(pluralText, 0x80);
    Struct_ov000_02176634_5 memberNoun;
    Struct_ov000_02176634_5 itemNoun;
    InitNoun_020e46c4(&itemNoun);
    itemNoun.pSingularText_0_ = singularText;
    itemNoun.pPluralText_4_ = pluralText;
    int nextWindowId;
    short stringId = 0x7554;
    text = GetMessageWindow_020421a0()->pTextBuffer_5c_;
    memset(text, 0, 0x960);
    memset(text, 0, 0x960);
    InitPartyMemberNoun_020e4bf4(&memberNoun, panel->memberIndex_4c_);
    tileX = (panelX >> 3) + 9;
    tileY = (short)(panelY >> 3) + 1;
    messageWindow->pActorNoun_0_ = &memberNoun;
    messageWindow->pTargetNoun_10_ = &memberNoun;

    switch (windowId) {
    case 0xc:
        nextWindowId = 0xc;
        break;
    case 0x29:
        nextWindowId = 0x29;
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7558)));
        stringId = 0x7555;
        break;
    case 0x2a:
        nextWindowId = 0x2a;
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7557)));
        stringId = 0x7555;
        break;
    case 0x2b: {
        Struct_ov000_02176634_4* memberPanel = FindPartyMemberPanel_ov000_02161318(battleUI, battleUI->partyOrder_70_[battleUI->memberListRow_1d6b_]);
        if (memberPanel != NULL) {
            InitPartyMemberNoun_020e4bf4(&memberNoun, memberPanel->memberIndex_4c_);
        }
        nextWindowId = 0x2b;
        stringId = 0x23;
        break;
    }
    case 0x1a: {
        stringId = 0x7544;
        Struct_ov000_02176634_2* ability = GetPanelAbility_ov000_0217199c(panel, panel->abilityIndex_1e_);
        if (ability != NULL && ability->afterEffectType_2d_2_ == 6) {
            stringId = 0x22;
        }
        nextWindowId = 0x1a;
        break;
    }
    case 0x1b:
        nextWindowId = 0x1b;
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7545)));
        stringId = 0x7547;
        break;
    case 0x1c:
        nextWindowId = 0x1c;
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7546)));
        stringId = 0x7547;
        break;
    case 0x1d:
        nextWindowId = 0x1d;
        stringId = 0x7548;
        break;
    case 0x1e: {
        stringId = 0x18;
        Struct_ov000_02176634_2* ability = GetPanelAbility_ov000_0217199c(panel, panel->abilityIndex_1e_);
        if (ability != NULL) {
            for (int i = 0; data_ov000_0218352a[i].id_0_ != 0; i++) {
                if (data_ov000_0218352a[i].id_0_ == ability->id_4_0_) {
                    stringId = data_ov000_0218352c[i].id_0_;
                    break;
                }
            }
        }
        nextWindowId = 0x1e;
        break;
    }
    case 0x20: {
        battleUI->isJinglePlaying_1d7a_ = 0;
        stringId = 0x14;
        partyMemberIndex = GetPartyOrderEntryAtMemberListRow_ov000_021815c8(battleUI);
        itemData = GetCursorItemData_ov000_021815e4((char*)battleUI);
        GameState* gameState = GameState::GetInstance();
        party = (char*)GetParty_02010828(gameState);
        partyMemberBase = (Struct_ov000_02176634_7*)GetPartyMemberBaseByIndex_0200ff1c(gameState, partyMemberIndex);
        memberData = func_02053c6c((unsigned char*)partyMemberBase);
        Struct_ov000_02176634_3* weaponItemData = GetEquippedWeaponItemData_02054000((PartyMember_02054000*)partyMemberBase);
        nextWindowId = 0x20;
        itemId = itemData->itemId_18_;
        InitPartyMemberNoun_020e4bf4(&memberNoun, partyMemberIndex);
        if (weaponItemData != NULL && itemData->itemId_18_ == weaponItemData->itemId_18_) {
            stringId += 2;
            itemId = -1;
        }
        isWeaponCursed = 0;
        if (weaponItemData != NULL && weaponItemData->itemId_18_ > 0 && weaponItemData->category_8_0_ == 0 && weaponItemData->subcategory_8_4_ <= 0xb && weaponItemData->isCursed_a_2_) {
            isWeaponCursed = 1;
            stringId = 0x25;
            func_020dcf7c(weaponItemData->itemId_18_, &itemNoun);
            messageWindow->pItemNoun_18_ = &itemNoun;
            PlayJingle_0209c6d8(gMusicManager_02109bf4, 0x3d);
            battleUI->isJinglePlaying_1d7a_ = 1;
        }
        if (isWeaponCursed == 0) {
            if (weaponItemData != NULL) {
                AddEquipmentToBag_0207c378(party + 0x1d4, weaponItemData->itemId_18_, 1, weaponItemData->category_8_0_);
            }
            if (itemId < 0) {
                func_020dcf7c(weaponItemData->itemId_18_, &itemNoun);
            } else {
                func_020dcf7c(itemId, &itemNoun);
            }
            messageWindow->pItemNoun_18_ = &itemNoun;
            SetEquippedItem_02052d7c(partyMemberBase, 7, itemId);
            RemoveEquipmentFromBag_0207c484((EquipmentBag_0207c484*)(party + 0x1d4), itemId, 1, 0);
            if (partyMemberBase->pCurrentStats_138_->statusFlags_14_ & 1) {
                stringId++;
            }
            if (itemData->isCursed_a_2_) {
                stringId = 0x24;
                SetStatusFlags_020483f0((unsigned char*)partyMemberBase, 4);
                memberData->statusFlags_a8_ |= 4;
                QueuePartyMemberStatusPacket_ov017_021c9e00(partyMemberIndex, 0, 0, 1);
                PlayJingle_0209c6d8(gMusicManager_02109bf4, 0x3d);
                battleUI->isJinglePlaying_1d7a_ = 1;
            }
        }
        break;
    }
    case 0x25:
        nextWindowId = 0x25;
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7545)));
        stringId = 0x7555;
        break;
    case 0x26:
        nextWindowId = 0x26;
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7546)));
        stringId = 0x7555;
        break;
    case 0x27:
        nextWindowId = 0x27;
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7556)));
        stringId = 0x7555;
        break;
    case 0x28:
        nextWindowId = 0x28;
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7559)));
        stringId = 0x7555;
        break;
    default:
        return;
    }

    func_02046608(messageWindow, 10, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(stringId)), text, 0xa4, 0, 0);
#endif
    ConfigurePanelMenuCursors_ov000_0217ab8c(panel, panelCount, enemyTargetCount);
    Struct_ov000_02176634_10* windowManager = &battleUI->windowManager_188_;
    windowManager->nextWidth_a0_ = 8;
    windowManager->nextHeight_a2_ = 7;
    windowManager->nextX_a4_ = tileX;
    windowManager->nextY_a6_ = tileY;
    windowManager->nextTextX_a8_ = 10;
    windowManager->nextTextY_aa_ = 4;
    windowManager->nextCharacterAdvance_ac_ = 10;
    windowManager->nextLineHeight_ae_ = 0x11;
    windowManager->nextWindowId_b1_ = nextWindowId;
#if defined(jpn)
    OpenTextWindow_0205d304(windowManager, text, 0, 1, 0, 1, 0);
#else
    OpenTextWindow_0205d304(windowManager, text, 0, 1, 0, 1, 0, 0);
    ClearMessageParams_02046380(messageWindow);
#endif
}

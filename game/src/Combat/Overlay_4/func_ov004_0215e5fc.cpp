#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif
struct Struct_ov002_02157d40_19 {
    int unknown_0_;
    int unknown_4_;
    struct Struct_ov002_02157d40* unknown_8_[0xe9];
};
struct Struct_ov002_02157d40 {
    unsigned short unknown_0_;
    char unknown_2_[0x132];
    struct BaseCombatStats* unknown_134_;
    struct ModifiableCombatStats* unknown_138_;
};

struct Struct_ov002_02157634_5;
struct Struct_ov004_0215e5fc_5;

extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObject_ov004_0215e47c(void*, int);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" short func_ov023_021f6f10(void*);
extern "C" void RedrawMenuWindow_ov023_021f809c(void*, void*);
extern "C" void* FindMenuWindow_ov004_0215e4c0(void*, int);
extern "C" void SetMenuWindowTextSpacing_ov023_021f8960(char*, short, unsigned short);
extern "C" struct Struct_ov004_0215e5fc_5* FindItemData_020dedd0(struct Struct_ov002_02157634_5*, int);
extern "C" void UnequipCategory_02083738(void*, int);
extern "C" void SetEquipment_0208358c(void*, void*, int);
extern "C" int func_02046608(int, int, void*, void*, int, int, unsigned char);
extern "C" void CalculatePartyMemberStats_02083e28(void*, int);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" int func_02053c6c(unsigned char*);
extern "C" char* func_020d2f88(char*, char*);

struct Struct_ov004_0215e5fc { int unknown_0_, y_4_, unknown_8_; };

class Struct_ov004_0215e5fc_2 {
public:
    virtual void inline_ov004_0215e5fc();
    virtual void inline_ov004_0215e5fc_2();
    virtual void inline_ov004_0215e5fc_3();
    virtual void inline_ov004_0215e5fc_4();
    virtual void inline_ov004_0215e5fc_5();
    virtual void inline_ov004_0215e5fc_6();
    virtual void inline_ov004_0215e5fc_7();
    virtual void inline_ov004_0215e5fc_8(struct Struct_ov004_0215e5fc*);
    virtual struct Struct_ov004_0215e5fc inline_ov004_0215e5fc_9();
    virtual void inline_ov004_0215e5fc_10();
    virtual void inline_ov004_0215e5fc_11();
    virtual void inline_ov004_0215e5fc_12();
    virtual void inline_ov004_0215e5fc_13();
    virtual void inline_ov004_0215e5fc_14();
    virtual void inline_ov004_0215e5fc_15();
    virtual void inline_ov004_0215e5fc_16();
    virtual void inline_ov004_0215e5fc_17();
    virtual void inline_ov004_0215e5fc_18();
    virtual void inline_ov004_0215e5fc_19();
    virtual void inline_ov004_0215e5fc_20();
    virtual void inline_ov004_0215e5fc_21();
    virtual void inline_ov004_0215e5fc_22();
    virtual void inline_ov004_0215e5fc_23();
    virtual void inline_ov004_0215e5fc_24();
    virtual void inline_ov004_0215e5fc_25();
    virtual void inline_ov004_0215e5fc_26();
    virtual void inline_ov004_0215e5fc_27();
    virtual void inline_ov004_0215e5fc_28();
    virtual void inline_ov004_0215e5fc_29();
    virtual void inline_ov004_0215e5fc_30();
    virtual void inline_ov004_0215e5fc_31();
    virtual void inline_ov004_0215e5fc_32();
    virtual void inline_ov004_0215e5fc_33();
    virtual void inline_ov004_0215e5fc_34();
    virtual void inline_ov004_0215e5fc_35();
    virtual void inline_ov004_0215e5fc_36();
    virtual void inline_ov004_0215e5fc_37();
    virtual void inline_ov004_0215e5fc_38();
    virtual void inline_ov004_0215e5fc_39();
    virtual void inline_ov004_0215e5fc_40();
    virtual void inline_ov004_0215e5fc_41();
    virtual void inline_ov004_0215e5fc_42();
    virtual void inline_ov004_0215e5fc_43();
    virtual void inline_ov004_0215e5fc_44();
    virtual void inline_ov004_0215e5fc_45();
    virtual void inline_ov004_0215e5fc_46();
    virtual void inline_ov004_0215e5fc_47();
    virtual void inline_ov004_0215e5fc_48();
    virtual void inline_ov004_0215e5fc_49();
    virtual void inline_ov004_0215e5fc_50();
    virtual void inline_ov004_0215e5fc_51();
    virtual void inline_ov004_0215e5fc_52();
    virtual void inline_ov004_0215e5fc_53();
    virtual void inline_ov004_0215e5fc_54();
    virtual void inline_ov004_0215e5fc_55(int);
    virtual void inline_ov004_0215e5fc_56();
    virtual void inline_ov004_0215e5fc_57();
    virtual void inline_ov004_0215e5fc_58();
    virtual void* inline_ov004_0215e5fc_59();

    char unknown_4_[8];
    unsigned char flags_c_;
    char unknown_d_[0x13];
    char* pText_20_;
    char unknown_24_[0x21];
    unsigned char textFlags_45_;
};

struct Struct_ov004_0215e5fc_3 {
    void** pEquipData_0_;
    char* pName_4_;
    char unknown_8_[0x10];
    short itemId_18_;
};

struct Struct_ov004_0215e5fc_4 { unsigned int :7; unsigned int weaponType_0_7_ :4; };

extern int gEquipMenuSlots_ov004_0216fe3c[];
extern unsigned char gEquipMenuItemCategories_ov004_0216fdfc[];
extern char data_ov004_021707e8[];
extern char* data_ov004_021704a4[8][4];
extern short data_ov004_02170818[];
extern unsigned char data_ov004_02170814[];
extern short data_ov004_02170888[][4];
extern char data_ov004_02170524[];
extern char gNewlineText_ov004_02170525[];

#if defined(jpn)
extern int data_ov004_021705a4[];
extern unsigned char data_ov004_0217057c[];
extern char* data_ov004_02170d60[8][4];
extern short data_ov004_021710a8[];
extern unsigned char data_ov004_02171090[];
extern short data_ov004_02171118[][4];
extern char data_ov004_02170de0[];

// JPN: UpdateAttributesEquipment_ov004_0215e5fc
extern "C" ARM void UpdateAttributesEquipment_ov004_0215e5fc(void* menu, int memberIndex) {
    struct Struct_ov004_0215e5fc_5* itemData;
    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    char* equippedItemIds;
    short itemId;
    int slotIndex;
    struct GameState* gameState = GameState::GetInstance();
    void* itemTable;
    int isEquipmentChanged = 0;
    char* memberData;
    int itemCategory;
    int replacementItemId;
    int explicitRecordIndex;
    void* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
    if (partyMember != 0) {
        memberData = (char*)func_02053c6c((unsigned char*)partyMember);
        Struct_ov004_0215e5fc_2* itemTableObject = (Struct_ov004_0215e5fc_2*)FindMenuObject_ov004_0215e47c(menu, 0x81);
        if (itemTableObject != 0) {
            itemTable = itemTableObject->inline_ov004_0215e5fc_59();
            if (itemTable != 0) {
                equippedItemIds = memberData + 0x488;
                for (slotIndex = 0; slotIndex < 8; slotIndex++) {
                    itemId = *(short*)(equippedItemIds + data_ov004_021705a4[slotIndex] * 2);
                    if (itemId == data_ov004_02171118[slotIndex][memberIndex] && data_ov004_0217057c[slotIndex] != 1) continue;
                    isEquipmentChanged = 1;
                    itemData = (struct Struct_ov004_0215e5fc_5*)FindItemData_020dedd0((struct Struct_ov002_02157634_5*)itemTable, itemId);
                    if (itemData == 0) {
                        itemCategory = data_ov004_0217057c[slotIndex];
                        UnequipCategory_02083738(memberData, itemCategory);
                        data_ov004_02171118[slotIndex][memberIndex] = -1;
                        if (itemId < 0 && slotIndex == 0) {
                            data_ov004_021710a8[memberIndex] = 0xe;
                        }
                        replacementItemId = -1;
                        explicitRecordIndex = -1;
                        if (itemCategory == 2) {
                            replacementItemId = 1000;
                            explicitRecordIndex = 0;
                        }
                        void* replacementItemData = FindItemData_020dedd0((struct Struct_ov002_02157634_5*)itemTable, replacementItemId);
                        if (replacementItemData != 0) {
                            SetEquipment_0208358c(memberData, replacementItemData, explicitRecordIndex);
                        }
                        data_ov004_02171090[memberIndex] = 0;
                    } else {
                        SetEquipment_0208358c(memberData, itemData, -1);
                        data_ov004_02171118[slotIndex][memberIndex] = ((struct Struct_ov004_0215e5fc_3*)itemData)->itemId_18_;
                        data_ov004_02170d60[slotIndex][memberIndex] = ((struct Struct_ov004_0215e5fc_3*)itemData)->pName_4_;
                        if (slotIndex == 0) {
                            short weaponType = ((struct Struct_ov004_0215e5fc_4*)((struct Struct_ov004_0215e5fc_3*)itemData)->pEquipData_0_)->weaponType_0_7_;
                            if (weaponType == 0) weaponType = 0xe;
                            data_ov004_021710a8[memberIndex] = weaponType;
                        }
                        if (slotIndex == 1) {
                            data_ov004_02171090[memberIndex] = 0;
                            if (((struct Struct_ov004_0215e5fc_3*)itemData)->itemId_18_ != -1) {
                                data_ov004_02171090[memberIndex] = 1;
                            }
                        }
                    }
                }
                if (isEquipmentChanged) {
                    CalculatePartyMemberStats_02083e28(memberData, 0);
                }
            }
        }
    }
    for (int i = 0; i < 8; i++) {
        Struct_ov004_0215e5fc_2* itemLabel = (Struct_ov004_0215e5fc_2*)FindMenuObjectById_ov023_021f6880(objectList, i + 0xfa);
        if (itemLabel == 0) continue;
        if (func_ov023_021f6f10(itemLabel) != 8) continue;
        short shownItemId = data_ov004_02171118[i][memberIndex];
        if (shownItemId < 10000 || (shownItemId >= 14000 && shownItemId < 15000)) {
            itemLabel->pText_20_ = data_ov004_02170de0;
            itemLabel->inline_ov004_0215e5fc_55(3);
        } else {
            itemLabel->pText_20_ = data_ov004_02170d60[i][memberIndex];
            itemLabel->inline_ov004_0215e5fc_55(0xf);
        }
    }
    RedrawMenuWindow_ov023_021f809c(FindMenuWindow_ov004_0215e4c0(menu, 4), menu);
}
#else
// USA: UpdateAttributesEquipment_ov004_0215e5fc
extern "C" ARM void UpdateAttributesEquipment_ov004_0215e5fc(void* menu, int memberIndex) {
    struct Struct_ov004_0215e5fc_5* itemData;
    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    char* equippedItemIds;
    short itemId;
    int slotIndex;
    struct GameState* gameState = GameState::GetInstance();
    int isEquipmentChanged = 0;
    char* memberData;
    int itemCategory;
    int replacementItemId;
    int explicitRecordIndex;
    void* itemTable;
    void* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
    if (partyMember != 0) {
        memberData = (char*)func_02053c6c((unsigned char*)partyMember);
        Struct_ov004_0215e5fc_2* itemTableObject = (Struct_ov004_0215e5fc_2*)FindMenuObject_ov004_0215e47c(menu, 0x81);
        if (itemTableObject != 0) {
            itemTable = itemTableObject->inline_ov004_0215e5fc_59();
            if (itemTable != 0) {
                equippedItemIds = memberData + 0x488;
                for (slotIndex = 0; slotIndex < 8; slotIndex++) {
                    itemId = *(short*)(equippedItemIds + gEquipMenuSlots_ov004_0216fe3c[slotIndex] * 2);
                    if (itemId == data_ov004_02170888[slotIndex][memberIndex] && gEquipMenuItemCategories_ov004_0216fdfc[slotIndex] != 1) continue;
                    isEquipmentChanged = 1;
                    itemData = (struct Struct_ov004_0215e5fc_5*)FindItemData_020dedd0((struct Struct_ov002_02157634_5*)itemTable, itemId);
                    if (itemData == 0) {
                        itemCategory = gEquipMenuItemCategories_ov004_0216fdfc[slotIndex];
                        UnequipCategory_02083738(memberData, itemCategory);
                        data_ov004_02170888[slotIndex][memberIndex] = -1;
                        if (itemId < 0 && slotIndex == 0) {
                            data_ov004_02170818[memberIndex] = 0xe;
                        }
                        replacementItemId = -1;
                        explicitRecordIndex = -1;
                        if (itemCategory == 2) {
                            replacementItemId = 1000;
                            explicitRecordIndex = 0;
                        }
                        void* replacementItemData = FindItemData_020dedd0((struct Struct_ov002_02157634_5*)itemTable, replacementItemId);
                        if (replacementItemData != 0) {
                            SetEquipment_0208358c(memberData, replacementItemData, explicitRecordIndex);
                        }
                        data_ov004_02170814[memberIndex] = 0;
                    } else {
                        char* itemName = *(char**)(data_ov004_021707e8 + 0x18) + (slotIndex + memberIndex * 8) * 0x80;
                        memset(itemName, 0, 0x80);
                        func_02046608(GetMessageWindow_020421a0(), 0, ((struct Struct_ov004_0215e5fc_3*)itemData)->pName_4_, itemName, 0x60, 0, 0);
                        SetEquipment_0208358c(memberData, itemData, -1);
                        data_ov004_02170888[slotIndex][memberIndex] = ((struct Struct_ov004_0215e5fc_3*)itemData)->itemId_18_;
                        data_ov004_021704a4[slotIndex][memberIndex] = itemName;
                        if (slotIndex == 0) {
                            short weaponType = ((struct Struct_ov004_0215e5fc_4*)((struct Struct_ov004_0215e5fc_3*)itemData)->pEquipData_0_)->weaponType_0_7_;
                            if (weaponType == 0) weaponType = 0xe;
                            data_ov004_02170818[memberIndex] = weaponType;
                        }
                        if (slotIndex == 1) {
                            data_ov004_02170814[memberIndex] = 0;
                            if (((struct Struct_ov004_0215e5fc_3*)itemData)->itemId_18_ != -1) {
                                data_ov004_02170814[memberIndex] = 1;
                            }
                        }
                    }
                }
                if (isEquipmentChanged) {
                    CalculatePartyMemberStats_02083e28(memberData, 0);
                }
            }
        }
    }
    for (int i = 0; i < 8; i++) {
        Struct_ov004_0215e5fc_2* itemLabel = (Struct_ov004_0215e5fc_2*)FindMenuObjectById_ov023_021f6880(objectList, i + 0xfa);
        if (itemLabel == 0) continue;
        if (func_ov023_021f6f10(itemLabel) != 8) continue;
        short shownItemId = data_ov004_02170888[i][memberIndex];
        if (shownItemId < 10000 || (shownItemId >= 14000 && shownItemId < 15000)) {
            itemLabel->pText_20_ = data_ov004_02170524;
            Struct_ov004_0215e5fc_2* emptySlotObject = (Struct_ov004_0215e5fc_2*)FindMenuObjectById_ov023_021f6880(objectList, i + 0x141);
            if (emptySlotObject != 0) {
                emptySlotObject->flags_c_ &= ~8;
                emptySlotObject->inline_ov004_0215e5fc_55(3);
            }
        } else {
            char* shownItemName = data_ov004_021704a4[i][memberIndex];
            struct Struct_ov004_0215e5fc labelPosition = itemLabel->inline_ov004_0215e5fc_9();
            int labelY = (i * 20) << 12;
            if (func_020d2f88(shownItemName, gNewlineText_ov004_02170525)) {
                labelY -= 0x5000;
            }
            labelPosition.y_4_ = labelY + 0x15000;
            itemLabel->inline_ov004_0215e5fc_8(&labelPosition);
            itemLabel->pText_20_ = shownItemName;
            itemLabel->textFlags_45_ |= 0x80;
            itemLabel->inline_ov004_0215e5fc_55(0xf);
            Struct_ov004_0215e5fc_2* emptySlotObject = (Struct_ov004_0215e5fc_2*)FindMenuObjectById_ov023_021f6880(objectList, i + 0x141);
            if (emptySlotObject != 0) {
                emptySlotObject->flags_c_ |= 8;
            }
        }
    }
    Struct_ov004_0215e5fc_2* window = (Struct_ov004_0215e5fc_2*)FindMenuWindow_ov004_0215e4c0(menu, 4);
    SetMenuWindowTextSpacing_ov023_021f8960((char*)window, 0, 0xffff);
    RedrawMenuWindow_ov023_021f809c(window, menu);
}
#endif

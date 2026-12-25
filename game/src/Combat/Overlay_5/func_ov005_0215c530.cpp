#include <globaldefs.h>
#include "Resource/GameResources.h"
#include <GameState/GameState.h>

enum Enum_ov005_0215c530
{
    Enum_ov005_0215c530_m1 = -1,
    Enum_ov005_0215c530_32767 = 0x7fff
};

struct Struct_ov005_0215c530_4
{
    unsigned int unknown_0_0_ : 7;
    unsigned int equipmentType_0_7_ : 4;
    unsigned int unknown_1_3_ : 18;
    unsigned int isHeroOnly_3_5_ : 1;
    unsigned int requiredRevocations_3_6_ : 2;
    unsigned int vocationMask_4_0_ : 12;
    unsigned int unknown_5_4_ : 15;
    unsigned int isEquippableByMale_7_3_ : 1;
    unsigned int isEquippableByFemale_7_4_ : 1;
    unsigned int isGenderLockedWithAward_7_5_ : 1;
    unsigned int unknown_7_6_ : 2;
    char unknown_8_[0x20 - 8];
};

struct Struct_ov005_0215c530_6
{
    Struct_ov005_0215c530_4* pEquipData_0_;
    int unknown_4_;
    unsigned int category_8_0_ : 4;
    unsigned int unknown_8_4_ : 28;
    char unknown_c_[0x18 - 0xc];
    short itemId_18_;
    char unknown_1a_[0x20 - 0x1a];
};

struct Struct_ov005_0215c530_7
{
    short itemId_0_;
    unsigned short category_2_0_ : 4;
    unsigned short unknown_2_4_ : 12;
    unsigned int unknown_4_0_ : 7;
    unsigned int equipmentType_4_7_ : 4;
    unsigned int vocationMask_5_3_ : 12;
    unsigned int isHeroOnly_6_7_ : 1;
    unsigned int requiredRevocations_7_0_ : 2;
    unsigned int isEquippableByMale_7_2_ : 1;
    unsigned int isEquippableByFemale_7_3_ : 1;
    unsigned int isGenderLockedWithAward_7_4_ : 1;
    unsigned int unknown_7_5_ : 3;
};

struct Struct_ov005_0215c530
{
    Struct_ov005_0215c530* pNext_0_;
    char unknown_4_[4];
    short itemId_8_;
};

struct Struct_ov005_0215c530_2
{
    short itemId_0_;
    char unknown_2_[0x1c - 2];
};

struct ItemTable_0201099c_10;
struct ItemData_0201099c_9;
struct ItemInfoPanel_ov003_02178910 {
    char unknown_0_[0x48];
    ItemTable_0201099c_10* pItemTable_48_;
    ItemData_0201099c_9* pItemData_4c_;
#if defined(jpn)
    char unknown_50_[0x680];
#else
    char unknown1_50_[0x704];
#endif
    int loadStep_754_;
    char unknown_758_[0x18];
    short shownItemId_770_;
    unsigned short requestedItemId_772_;
    unsigned short flags_774_;
    unsigned char state_776_;
};

struct Struct_01ff8b48_22 {
    Struct_ov005_0215c530_7* unknown_0_;
    unsigned short unknown_4_;
    unsigned short unknown_6_;
};

struct Struct_ov005_0215c530_3
{
#if defined(jpn)
    char unknown_0_[0x1240];
#else
    char unknown1_0_[0x1244];
#endif
    ItemInfoPanel_ov003_02178910 itemInfoPanel_1244_;
#if defined(jpn)
    char unknown_1934_[0x1958 - 0x1240 - sizeof(ItemInfoPanel_ov003_02178910)];
#else
    char unknown_19bc_[0x19e0 - 0x1244 - sizeof(ItemInfoPanel_ov003_02178910)];
#endif
    Struct_ov005_0215c530* pFirstSortEntry_19e0_;
    char unknown_19e4_[8];
    Struct_01ff8b48_22 equipItemTable_19ec_;
    char keyCursor_19f4_[0x2d90 - 0x19f4];
    Struct_ov005_0215c530_2 itemSlots_2d90_[24];
    char unknown_3030_[0x3d98 - 0x3030];
    short bagCapacities_3d98_[8];
    char unknown_3da8_[2];
    unsigned char bagIconStep_3daa_;
    char unknown_3dab_[0x3db9 - 0x3dab];
    unsigned char previousMode_3db9_;
    char unknown_3dba_[0x3dbb - 0x3dba];
    signed char selectionIndex_3dbb_;
    unsigned char categoryIndex_3dbc_;
    signed char page_3dbd_;
    char unknown_3dbe_;
    signed char previousPage_3dbf_;
    char unknown_3dc0_[0x3dcc - 0x3dc0];
    unsigned int flags_3dcc_;
    char unknown_3dd0_[0x3dd4 - 0x3dd0];
    unsigned char sortOrders_3dd4_[8];
};

struct Struct_ov005_0215c530_5
{
#if defined(jpn)
    char unknown_0_[0x4f8];
#else
    char unknown1_0_[0x4fc];
#endif
    int memberIndex_4fc_;
};

struct ItemData_02083508_2;
struct SoundEffectManager_02108760;

extern "C" short* GetEquipmentBagItemIds_0207c5f8(unsigned char*, unsigned int);
extern "C" signed char* GetEquipmentBagCounts_0207c60c(void*, unsigned int);
extern "C" void func_0207c51c(unsigned char*, int);
extern "C" void ResetItemSortOrder_ov023_021e1518(void*);
extern "C" void func_ov023_021e1b5c(void*, int, int, int);
extern "C" void func_ov023_021e1b0c(void*, int, int, int);
extern "C" Struct_ov005_0215c530_5* GetEquipMenu_ov017_021a193c(int*);
extern "C" void InitItemData_020de1d4(ItemData_02083508_2*);
extern "C" void* memset(void*, int, unsigned int);
extern "C" void* memcpy(void*, const void*, unsigned int);
extern "C" Struct_ov005_0215c530_7* func_ov023_021db08c(void*, int);
extern "C" int GetEquipRestrictions_020dd4c4(int, Struct_ov005_0215c530_6*);
extern "C" void PlaceEquipMenuSelectionFrame_ov005_021579ec(Struct_ov005_0215c530_3*, unsigned int, unsigned char);
extern "C" void SetMenuCursorIndex_0205bb04(void*, int);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" void FillEquipMenuItemGrid_ov005_021555c0(Struct_ov005_0215c530_3*);
extern "C" void SetItemInfoPanelItem_ov023_021dcae0(ItemInfoPanel_ov003_02178910*, int);
extern "C" void SetEquipMenuMode_ov005_0215792c(Struct_ov005_0215c530_3*, unsigned char);

#if defined(jpn)
#define data_ov005_0215cd08 data_ov005_0215e0e8
#define data_ov005_0215cd00 data_ov005_0215e0e0
#endif
extern unsigned char data_ov005_0215cd08[];
extern unsigned char data_ov005_0215cd00[];
extern char gSoundEffectManager_02108760[];

// USA: SortEquipMenuBagItems_ov005_0215c530
extern "C" ARM void SortEquipMenuBagItems_ov005_0215c530(Struct_ov005_0215c530_3* equipMenuUI)
{
    unsigned char* party = (unsigned char*)GetParty_02010828(GameState::GetInstance());
    int capacity = equipMenuUI->bagCapacities_3d98_[equipMenuUI->categoryIndex_3dbc_];
    short* itemIds = GetEquipmentBagItemIds_0207c5f8(party + 0x1d4, data_ov005_0215cd08[equipMenuUI->categoryIndex_3dbc_]);
    signed char* counts = GetEquipmentBagCounts_0207c60c(party + 0x1d4, data_ov005_0215cd08[equipMenuUI->categoryIndex_3dbc_]);
    func_0207c51c(party + 0x1d4, data_ov005_0215cd00[equipMenuUI->categoryIndex_3dbc_]);

    int isSorted = 0;
    int isByEquippable = 0;
    if (equipMenuUI->sortOrders_3dd4_[equipMenuUI->categoryIndex_3dbc_] == 0 || equipMenuUI->sortOrders_3dd4_[equipMenuUI->categoryIndex_3dbc_] == 1)
    {
        ResetItemSortOrder_ov023_021e1518(&equipMenuUI->pFirstSortEntry_19e0_);
        func_ov023_021e1b5c(&equipMenuUI->pFirstSortEntry_19e0_, -1, data_ov005_0215cd00[equipMenuUI->categoryIndex_3dbc_], -1);
        isSorted = 1;
    }
    else if (equipMenuUI->sortOrders_3dd4_[equipMenuUI->categoryIndex_3dbc_] == 3)
    {
        ResetItemSortOrder_ov023_021e1518(&equipMenuUI->pFirstSortEntry_19e0_);
        func_ov023_021e1b0c(&equipMenuUI->pFirstSortEntry_19e0_, -1, data_ov005_0215cd00[equipMenuUI->categoryIndex_3dbc_], -1);
        isSorted = 1;
    }
    else if (equipMenuUI->sortOrders_3dd4_[equipMenuUI->categoryIndex_3dbc_] == 2)
    {
        isByEquippable = 1;
        isSorted = 1;
    }

    if (isSorted)
    {
        int selectedItemId = equipMenuUI->itemSlots_2d90_[equipMenuUI->selectionIndex_3dbb_].itemId_0_;
        short sortedItemIds[0x110];
        unsigned char sortedCounts[0x110];
        for (int i = 0; i < 0x110; i++)
        {
            sortedItemIds[i] = Enum_ov005_0215c530_m1;
            sortedCounts[i] = 0;
        }
        if (!isByEquippable)
        {
            Struct_ov005_0215c530* sortEntry = equipMenuUI->pFirstSortEntry_19e0_;
            int sortedCount = 0;
            while (sortEntry)
            {
                for (int i = 0; i < capacity; i++)
                {
                    if (sortEntry->itemId_8_ == itemIds[i])
                    {
                        sortedItemIds[sortedCount] = itemIds[i];
                        sortedCounts[sortedCount] = counts[i];
                        sortedCount++;
                        sortEntry = sortEntry->pNext_0_;
                        break;
                    }
                    if (i == capacity - 1)
                        sortEntry = sortEntry->pNext_0_;
                }
            }
        }
        else
        {
            signed char memberIndex = GetEquipMenu_ov017_021a193c((int*)GetGameResources()->unknown_ptr_array_36fc[3])->memberIndex_4fc_;
            Struct_ov005_0215c530_6 item;
            Struct_ov005_0215c530_4 equipData;
            InitItemData_020de1d4((ItemData_02083508_2*)&item);
            memset(&equipData, 0, 0x20);
            item.pEquipData_0_ = &equipData;
            int equippableCount = 0;
            int restrictedCount = 0;
            for (int i = 0; i < capacity; i++)
            {
                short itemId = itemIds[i];
                if (itemId > 0)
                {
                    InitItemData_020de1d4((ItemData_02083508_2*)&item);
                    memset(&equipData, 0, 0x20);
                    Struct_ov005_0215c530_7* equipRecord;
                    item.pEquipData_0_ = &equipData;
                    equipRecord = func_ov023_021db08c(&equipMenuUI->equipItemTable_19ec_, itemId);
                    if (equipRecord)
                    {
                        item.itemId_18_ = equipRecord->itemId_0_;
                        item.category_8_0_ = equipRecord->category_2_0_;
                        equipData.unknown_0_0_ = equipRecord->unknown_4_0_;
                        equipData.equipmentType_0_7_ = equipRecord->equipmentType_4_7_;
                        equipData.vocationMask_4_0_ = equipRecord->vocationMask_5_3_;
                        equipData.isHeroOnly_3_5_ = equipRecord->isHeroOnly_6_7_;
                        equipData.requiredRevocations_3_6_ = equipRecord->requiredRevocations_7_0_;
                        equipData.isEquippableByMale_7_3_ = equipRecord->isEquippableByMale_7_2_;
                        equipData.isEquippableByFemale_7_4_ = equipRecord->isEquippableByFemale_7_3_;
                        equipData.isGenderLockedWithAward_7_5_ = equipRecord->isGenderLockedWithAward_7_4_;
                    }
                    if (GetEquipRestrictions_020dd4c4(memberIndex, &item))
                    {
                        restrictedCount++;
                    }
                    else
                    {
                        sortedItemIds[equippableCount] = itemIds[i];
                        sortedCounts[equippableCount] = counts[i];
                        equippableCount++;
                        itemIds[i] = Enum_ov005_0215c530_m1;
                        counts[i] = 0;
                    }
                }
            }
            func_0207c51c(party + 0x1d4, data_ov005_0215cd00[equipMenuUI->categoryIndex_3dbc_]);
            memcpy(sortedItemIds + equippableCount, itemIds, restrictedCount * 2);
            memcpy(sortedCounts + equippableCount, counts, restrictedCount);
        }
        memcpy(itemIds, sortedItemIds, capacity * 2);
        memcpy(counts, sortedCounts, capacity);

        int selectedCell = equipMenuUI->selectionIndex_3dbb_;
        if (selectedCell >= 8 && selectedCell < 0x18)
        {
            int newSlot = -1;
            for (int i = 0; i < capacity; i++)
            {
                if (selectedItemId == itemIds[i])
                {
                    newSlot = (short)i;
                    break;
                }
            }
            if (newSlot >= 0)
            {
                equipMenuUI->previousPage_3dbf_ = equipMenuUI->page_3dbd_;
                equipMenuUI->page_3dbd_ = newSlot / 16;
                int previousSelectionIndex = equipMenuUI->selectionIndex_3dbb_;
                equipMenuUI->selectionIndex_3dbb_ = newSlot % 16 + 8;
                if (previousSelectionIndex != equipMenuUI->selectionIndex_3dbb_)
                {
                    PlaceEquipMenuSelectionFrame_ov005_021579ec(equipMenuUI, 4, (unsigned char)equipMenuUI->selectionIndex_3dbb_);
                    SetMenuCursorIndex_0205bb04(equipMenuUI->keyCursor_19f4_, equipMenuUI->selectionIndex_3dbb_ - 8);
                }
            }
        }
        PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
    }

    if (equipMenuUI->sortOrders_3dd4_[equipMenuUI->categoryIndex_3dbc_] == 0 || equipMenuUI->sortOrders_3dd4_[equipMenuUI->categoryIndex_3dbc_] == 1)
    {
        equipMenuUI->sortOrders_3dd4_[equipMenuUI->categoryIndex_3dbc_] = 3;
        equipMenuUI->flags_3dcc_ |= 0x800;
    }
    else if (equipMenuUI->sortOrders_3dd4_[equipMenuUI->categoryIndex_3dbc_] == 3)
    {
        equipMenuUI->sortOrders_3dd4_[equipMenuUI->categoryIndex_3dbc_] = 2;
        equipMenuUI->flags_3dcc_ |= 0x800;
    }
    else if (equipMenuUI->sortOrders_3dd4_[equipMenuUI->categoryIndex_3dbc_] == 2)
    {
        equipMenuUI->sortOrders_3dd4_[equipMenuUI->categoryIndex_3dbc_] = 1;
        equipMenuUI->flags_3dcc_ |= 0x800;
    }
    FillEquipMenuItemGrid_ov005_021555c0(equipMenuUI);
    Enum_ov005_0215c530 shownItemId = (Enum_ov005_0215c530)equipMenuUI->itemSlots_2d90_[equipMenuUI->selectionIndex_3dbb_].itemId_0_;
    SetItemInfoPanelItem_ov023_021dcae0(&equipMenuUI->itemInfoPanel_1244_, shownItemId);
    equipMenuUI->flags_3dcc_ |= 0x40;
    equipMenuUI->bagIconStep_3daa_ = 0;
    SetEquipMenuMode_ov005_0215792c(equipMenuUI, equipMenuUI->previousMode_3db9_);
}

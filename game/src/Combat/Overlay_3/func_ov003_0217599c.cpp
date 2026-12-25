#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include <globaldefs.h>

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct ItemData_0201099c_9;
struct ItemTable_0201099c_10 {
    unsigned short unknown_0_;
    unsigned char unknown_2_[10];
    struct ItemData_0201099c_9* pItems_c_;
    unsigned char unknown_10_[4];
    unsigned char isSorted_14_;
};
struct Struct_02052e2c;
struct Struct_02052df8;

struct Struct_ov003_0217599c_3 {
    int unknown_0_;
    unsigned int unknown_4_0_ : 27;
    unsigned int isEquippableByMale_7_3_ : 1;
    unsigned int isEquippableByFemale_7_4_ : 1;
    unsigned int isGenderLockedWithAward_7_5_ : 1;
    unsigned int unknown_7_6_ : 2;
};
struct Struct_ov003_0217599c_4 {
    Struct_ov003_0217599c_3 *pEquipData_0_;
    unsigned char unknown_4_[4];
    unsigned int category_8_0_ : 4;
    unsigned int unknown_8_4_ : 28;
    unsigned char unknown_c_[0xc];
    short itemId_18_;
    unsigned char unknown_1a_[6];
};
struct Struct_ov003_0217599c_5 {
    unsigned char unknown_0_[0x194];
    Struct_ov003_0217599c_4 equipment_194_[8];
    unsigned char unknown_294_[0x49c - 0x294];
    unsigned char gender_49c_0_ : 1;
};
struct Struct_ov003_0217599c {
    #if defined(jpn)
    unsigned char unknown_0_[0x144];
#else
    unsigned char unknown1_0_[0x150];
#endif
    Struct_ov003_0217599c_5 *pPartyMemberData_150_;
};
struct Struct_ov003_0217e33c {
    unsigned char recordIndices_0_[8];
};
struct Struct_0206b37c {
    SafeAllocator unknown_0_;
    char itemTable_14_[0x18];
    ItemTable_0201099c_10 *pItemTable_2c_;
    int unknown_30_;
    int unknown_34_;
};
struct Struct_01ff91ac_34 {
    char unknown_0_[0x74];
    char unknown_74_[4];
    char unknown_78_[0x103a - 0x78 - 0x800];
};
struct Struct_ov003_0217599c_2 {
#if defined(jpn)
    char unknown_0_[0x7f0];
#else
    char unknown1_0_[0x874];
#endif
    ItemTable_0201099c_10 itemTable_874_;
    char unknown_88c_[0x103a - 0x874 - sizeof(ItemTable_0201099c_10)];
    short itemId_103a_;
    unsigned char quantity_103c_;
    char unknown_103d_[6];
    signed char memberIndex_1043_;
};

extern "C" int *func_0202ae18();
extern "C" int IsLocalWirelessOn_0202b7d8(int *);
extern "C" short *GetAppearance_02052e2c(Struct_02052e2c *);
extern "C" Struct_ov003_0217599c_4 *FindItemData_020dedd0(ItemTable_0201099c_10 *, int);
extern "C" void *InitItemTable_020de824(void *);
extern "C" void ResetItemContext_0207cbe8(char *);
extern "C" void RecordObtainedItem_0207cc18(void *, Struct_ov003_0217599c_4 *);
extern "C" void DestroyItemContext_0207cc0c(char *);
extern "C" int GetEquipRestrictions_020dd4c4(int, void *);
extern "C" int GetEquippedItem_02052df8(Struct_02052df8 *, int);
extern "C" void SetEquippedItem_02052d7c(Struct_ov003_0217599c *, int, short);
extern "C" void *func_02053c6c(unsigned char *);
extern "C" void SetEquipment_0208358c(void *, Struct_ov003_0217599c_4 *, int);
extern "C" void AddEquipmentToBag_0207c378(char *, int, int, int);
static inline int inline_ov003_0217599c(unsigned int arg0) {
    return arg0 <= 7;
}
extern "C" void SendPartyMemberEquippedItems_ov017_021c3fb4(int, int);
extern "C" void SendPartyMemberBodyAppearance_ov017_021c4418(int, int);
GameResources *GetGameResources();
extern "C" void QueuePartyMemberModelLoad_ov017_0218f5a4(GameResources *, int, int, int, int);

#if defined(jpn)
extern int data_ov003_0217e388[9];
extern Struct_ov003_0217e33c data_ov003_0217e33c;
#else
extern int gItemCategoryEquipmentSlots_ov003_0217faf4[9];
extern Struct_ov003_0217e33c gEquipmentEntryIndicesByCategory_ov003_0217faac;
#endif

// JPN: EquipBoughtItem_ov003_0217599c (021749d4)
// USA: EquipBoughtItem_ov003_0217599c
extern "C" ARM int EquipBoughtItem_ov003_0217599c(Struct_ov003_0217599c_2 *shop) {
    GameState *gameState        = GameState::GetInstance();
    int *wireless          = func_0202ae18();
    Struct_ov003_0217599c *partyMember = (Struct_ov003_0217599c *) GetPartyMemberBaseByIndex_0200ff1c(gameState, shop->memberIndex_1043_);
    if (!partyMember) return 0;
    if (!GetAppearance_02052e2c((Struct_02052e2c *) partyMember)) return 0;
    Struct_ov003_0217599c_4 *item =
        FindItemData_020dedd0(&shop->itemTable_874_, shop->itemId_103a_);
    if (!item) return 0;
    unsigned int category = item->category_8_0_;
    Struct_0206b37c itemContext;
    InitItemTable_020de824(itemContext.itemTable_14_);
    ResetItemContext_0207cbe8((char *) &itemContext);
    ResetItemContext_0207cbe8((char *) &itemContext);
    itemContext.pItemTable_2c_ = &shop->itemTable_874_;
    RecordObtainedItem_0207cc18(&itemContext, item);
    DestroyItemContext_0207cc0c((char *) &itemContext);
    if (!inline_ov003_0217599c(category)) return 0;
    if (GetEquipRestrictions_020dd4c4(shop->memberIndex_1043_, item)) return 0;
#if defined(jpn)
    int slot = data_ov003_0217e388[category];
#else
    int slot = gItemCategoryEquipmentSlots_ov003_0217faf4[category];
#endif
    if (slot < 0) return 1;
    char *party      = (char *) GetParty_02010828(gameState);
    int previousItemId = GetEquippedItem_02052df8((Struct_02052df8 *) partyMember, slot);
    int isAlreadyEquipped       = shop->itemId_103a_ == previousItemId;
    if (!isAlreadyEquipped) {
        SetEquippedItem_02052d7c(partyMember, slot, shop->itemId_103a_);
        SetEquipment_0208358c(func_02053c6c((unsigned char *) partyMember), item, -1);
    }
    if (FindItemData_020dedd0(&shop->itemTable_874_, previousItemId)) {
        AddEquipmentToBag_0207c378(party + 0x1d4, previousItemId, 1, category);
    }
    shop->quantity_103c_--;
    if (isAlreadyEquipped) return 1;
    if (previousItemId == 0x4680) {
#if defined(jpn)
        Struct_ov003_0217e33c recordIndices = data_ov003_0217e33c;
#else
        Struct_ov003_0217e33c recordIndices = gEquipmentEntryIndicesByCategory_ov003_0217faac;
#endif
        unsigned char isEquippableByGender[2];
        for (unsigned char i = 0; i < 8; i++) {
            if (recordIndices.recordIndices_0_[i] == 0xff) break;
            Struct_ov003_0217599c_5 *memberData   = partyMember->pPartyMemberData_150_;
            Struct_ov003_0217599c_4 *equippedItem = &partyMember->pPartyMemberData_150_->equipment_194_[recordIndices.recordIndices_0_[i]];
            if (!equippedItem || equippedItem->itemId_18_ < 0) continue;
            Struct_ov003_0217599c_3 *equipData = equippedItem->pEquipData_0_;
            if (!equipData || equipData->isGenderLockedWithAward_7_5_) continue;
            isEquippableByGender[0] = equipData->isEquippableByMale_7_3_ ? 1 : 0;
            isEquippableByGender[1] = equipData->isEquippableByFemale_7_4_ ? 1 : 0;
            if (isEquippableByGender[memberData->gender_49c_0_]) continue;
#if defined(jpn)
            SetEquippedItem_02052d7c(partyMember, data_ov003_0217e388[i], -1);
#else
            SetEquippedItem_02052d7c(partyMember, gItemCategoryEquipmentSlots_ov003_0217faf4[i], -1);
#endif
            if (!equippedItem) continue;
            AddEquipmentToBag_0207c378(party + 0x1d4, equippedItem->itemId_18_, 1, equippedItem->category_8_0_);
        }
    }
    if (IsLocalWirelessOn_0202b7d8(wireless)) {
        SendPartyMemberEquippedItems_ov017_021c3fb4(shop->memberIndex_1043_, 1);
        SendPartyMemberBodyAppearance_ov017_021c4418(shop->memberIndex_1043_, -1);
    }
    GameResources *gameResources = GetGameResources();
    BackgroundLoader::GetInstance();
    QueuePartyMemberModelLoad_ov017_0218f5a4(gameResources, shop->memberIndex_1043_, 1, 0, 0);
    return 1;
}

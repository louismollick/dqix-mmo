#include "host.h"
#include "GameState/GameState.h"

extern unsigned char* gShopMenu_ov017_021d840c;
extern "C" {
    unsigned char* FindItemData_020dedd0(void*, int);
    unsigned GetShopItemPrice_ov003_02175898(void*, void*);
    int func_ov003_021784bc(void*, int, unsigned, int);
    int func_ov003_0217839c(int, void*);
    int func_ov003_02175924(void*);
    int func_ov003_02175d78(void*);
    int EquipBoughtItem_ov003_0217599c(void*);
    int func_ov003_02175cb0(void*, int);
}
void DeliverShopItem(unsigned char*);
void RecordShopPurchase(unsigned char*);
int RemoveShopSale(int category, int item, int count, int owner, int index);
void LeaveShop(unsigned char*);

// Special exchanges, discount sales and wireless visits keep the native UI.
static unsigned char* ordinaryShop()
{
    if (gHost.overlays[2] != 17 || gHost.overlays[0] != 3) return nullptr;
    auto* s = gShopMenu_ov017_021d840c;
    if (!s || s[0x103e] != 1 || s[0x103f] > 1 || *(short*)(s + 0x1036) != -1
        || *(short*)(s + 0x86c) != 100
        || s[0x870] > 5 || !s[0x835] || s[0x835] > 18 || *(short*)(s + 0x86e) < 1
        || *(short*)(s + 0x86e) > 5) return nullptr;
    return s;
}

// The greeting ends a few ticks before Buy/Sell/Cancel accepts input.
extern "C" int shop_greeting()
{
    return ordinaryShop() != nullptr;
}

extern "C" unsigned char* shop_root()
{
    auto* s = ordinaryShop();
    if (!s || s[0x103f] != 1 || *(void**)(s + 0xff8) != s + 0x1004) return nullptr;
    return s;
}

extern "C" unsigned char* shop_item(int id)
{
    auto* s = shop_root();
    return s ? FindItemData_020dedd0(s + 0x874, id) : nullptr;
}

extern "C" unsigned shop_price(void* item)
{
    return GetShopItemPrice_ov003_02175898(shop_root(), item);
}

extern "C" int shop_capacity(unsigned char* item)
{
    return func_ov003_021784bc(GetParty_02010828(GameState::GetInstance()),
        *(short*)(item + 0x18), item[8] & 15, *(int*)(shop_root() + 0x1030));
}

extern "C" int shop_award(int member, void* item)
{
    return func_ov003_0217839c(member, item);
}

// The journal records a complete choice. The server validates stock, quantity,
// recipients and restrictions before starting the original payment and delivery.
extern "C" int shop_buy(int id, int quantity, int recipient, unsigned wear)
{
    auto* s = shop_root();
    auto* item = shop_item(id);
    if (!item || quantity < 1 || quantity > shop_capacity(item)) return 0;
    *(short*)(s + 0x103a) = id;
    s[0x103c] = quantity;
    if (!func_ov003_02175924(s)) return 0;
    if ((item[8] & 15) < 8) {
        while (wear) {
            s[0x1043] = (wear & 15) - 1;
            EquipBoughtItem_ov003_0217599c(s);
            wear >>= 4;
        }
        func_ov003_02175cb0(s, 0);
    } else {
        RecordShopPurchase(s);
        if (recipient < 0) func_ov003_02175cb0(s, 1);
        else {
            s[0x1043] = recipient;
            DeliverShopItem(s);
        }
    }
    return 1;
}

extern "C" void shop_sell(int id, int count, int owner, int index)
{
    auto* s = shop_root();
    auto* item = shop_item(id);
    *(short*)(s + 0x103a) = id;
    s[0x103c] = count;
    func_ov003_02175d78(s);
    RemoveShopSale(item[8] & 15, id, count, owner, index);
}

extern "C" void shop_leave()
{
    LeaveShop(shop_root());
}

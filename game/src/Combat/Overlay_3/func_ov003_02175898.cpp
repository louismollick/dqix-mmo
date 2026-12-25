#include <globaldefs.h>

extern "C" int GetItemBuyPrice_020de194(void* item);
extern "C" unsigned int _u32_div_f(unsigned int arg0, unsigned int arg1);

// USA: GetShopItemPrice_ov003_02175898
extern "C" ARM unsigned int GetShopItemPrice_ov003_02175898(char* shop, void* item) {
    if (item == NULL) {
        return 0;
    }
    int buyPrice = GetItemBuyPrice_020de194(item);
#if defined(jpn)
    enum { Enum_ov003_02175898_2156 = 0x7e8 };
#else
    enum { Enum_ov003_02175898_2156 = 0x86c };
#endif
    unsigned short pricePercent = *(unsigned short*)(shop + Enum_ov003_02175898_2156);
    return _u32_div_f(pricePercent * buyPrice, 100);
}

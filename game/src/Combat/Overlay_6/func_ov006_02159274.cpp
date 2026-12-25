#include <globaldefs.h>

struct KrakPotMenu_ov006_02157a60 {
    char unknown_0_[0x362];
    short categoryTextId_362_;
    short unknown_364_;
    char unknown_366_[0x22];
    unsigned char page_388_;
};

struct Struct_ov006_021591ec;

extern "C" short* func_ov006_0215919c(void* arg0);
extern "C" unsigned char* func_ov006_021591c4(void* arg0);
extern "C" unsigned short func_ov006_021591ec(Struct_ov006_021591ec* arg0);

// USA: GetKrakPotCursorIngredient_ov006_02159274
extern "C" ARM void GetKrakPotCursorIngredient_ov006_02159274(KrakPotMenu_ov006_02157a60* menu, unsigned char* outCategory, short* outItemId, unsigned char* outHeldCount) {
    *outCategory = 0;
    *outItemId = -1;
    *outHeldCount = 0;
    if (menu->unknown_364_ < 0)
        return;
    short category = menu->categoryTextId_362_ - 0x5b;
    short* itemIds = func_ov006_0215919c(menu);
    unsigned char* heldCounts = func_ov006_021591c4(menu);
    unsigned short entryCount = func_ov006_021591ec((Struct_ov006_021591ec*)menu);
    if (itemIds != 0 && heldCounts != 0 && entryCount != 0) {
        unsigned short entryIndex = (unsigned short)(menu->page_388_ * 8);
        entryIndex += menu->unknown_364_ - 0x64;
        *outCategory = category;
        *outItemId = itemIds[entryIndex];
        *outHeldCount = heldCounts[entryIndex];
    }
}

#include <globaldefs.h>

extern unsigned char gEquipmentMenuBagCategories_020e89fc;

// USA: GetEquipmentMenuBagCategory_0207ca94
extern "C" ARM unsigned char GetEquipmentMenuBagCategory_0207ca94(int categoryIndex) {
    return (&gEquipmentMenuBagCategories_020e89fc)[categoryIndex];
}

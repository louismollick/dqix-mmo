#include <globaldefs.h>

// USA: IsConsumableItem_020ddb20
extern "C" ARM int IsConsumableItem_020ddb20(unsigned int* item) {
    return ((item[2] << 12) >> 31) != 0;
}

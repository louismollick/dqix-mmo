#include <globaldefs.h>

struct MenuObject_ov004_02153978 {
    char unknown_0_[0x6];
    unsigned short id_6_;
};

// USA: GetMenuObjectId_ov023_021f6f08
extern "C" ARM unsigned int GetMenuObjectId_ov023_021f6f08(struct MenuObject_ov004_02153978 *object) {
    return object->id_6_;
}

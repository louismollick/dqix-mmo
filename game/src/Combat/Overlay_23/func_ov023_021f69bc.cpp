#include <globaldefs.h>

class MenuObject_ov023_021f69bc {
public:
    virtual void inline_ov023_021f69bc_3();
    virtual void inline_ov023_021f69bc();
    virtual void inline_ov023_021f69bc_2();
    char unknown_4_[0x14];
    MenuObject_ov023_021f69bc* pNext_18_;
};
struct MenuObjectList_ov011_02184750 { MenuObject_ov023_021f69bc* pHead_0_; };

// USA: DrawMenuObjects2D_ov023_021f69bc
extern "C" ARM void DrawMenuObjects2D_ov023_021f69bc(struct MenuObjectList_ov011_02184750* objectList) {
    MenuObject_ov023_021f69bc* object = objectList->pHead_0_;
    while (object != NULL) {
        object->inline_ov023_021f69bc_2();
        object = object->pNext_18_;
    }
}

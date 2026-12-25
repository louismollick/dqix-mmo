#include <globaldefs.h>

class MenuObject_ov023_021f69ec {
public:
    virtual void inline_ov023_021f69ec_6();
    virtual void inline_ov023_021f69ec();
    virtual void inline_ov023_021f69ec_2();
    virtual void inline_ov023_021f69ec_3();
    virtual void inline_ov023_021f69ec_4();
    virtual void inline_ov023_021f69ec_5();
    char unknown_4_[0x14];
    MenuObject_ov023_021f69ec* pNext_18_;
};
struct MenuObjectList_ov011_02184760 { MenuObject_ov023_021f69ec* pHead_0_; };

// USA: CopyMenuObjectsToVRAM_ov023_021f69ec
extern "C" ARM void CopyMenuObjectsToVRAM_ov023_021f69ec(struct MenuObjectList_ov011_02184760* objectList) {
    MenuObject_ov023_021f69ec* object = objectList->pHead_0_;
    while (object != NULL) {
        object->inline_ov023_021f69ec_5();
        object = object->pNext_18_;
    }
}

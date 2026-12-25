#include <globaldefs.h>

class MenuObject_ov023_021f698c {
public:
    virtual void inline_ov023_021f698c_2();
    virtual void inline_ov023_021f698c();
    char unknown_4_[0x14];
    MenuObject_ov023_021f698c* pNext_18_;
};
struct MenuObjectList_ov011_02184740 { MenuObject_ov023_021f698c* pHead_0_; };

// USA: DrawMenuObjects3D_ov023_021f698c
extern "C" ARM void DrawMenuObjects3D_ov023_021f698c(struct MenuObjectList_ov011_02184740* objectList) {
    MenuObject_ov023_021f698c* object = objectList->pHead_0_;
    while (object != NULL) {
        object->inline_ov023_021f698c();
        object = object->pNext_18_;
    }
}

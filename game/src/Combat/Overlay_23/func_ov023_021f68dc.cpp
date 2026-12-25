#include <globaldefs.h>

struct Struct_ov023_021f68dc_2 {
    virtual void inline_ov023_021f68dc_5(void* arg0);
    virtual void inline_ov023_021f68dc();
    virtual void inline_ov023_021f68dc_2();
    virtual void inline_ov023_021f68dc_3(void* arg0);
    virtual void inline_ov023_021f68dc_4(void* arg0);
    char unknown_4_[0x14];
    Struct_ov023_021f68dc_2* pNext_18_;
};

struct Struct_ov023_021f68dc {
    Struct_ov023_021f68dc_2* pHead_0_;
};

extern "C" int RunMenuOutsideTouchActions_ov023_021f6ac8(Struct_ov023_021f68dc* objectList, void* menu);
extern "C" void StartTouchedMenuObjectCallback_ov023_021f6a1c(Struct_ov023_021f68dc* objectList, void* menu);

// USA: UpdateMenuObjects_ov023_021f68dc
extern "C" ARM void UpdateMenuObjects_ov023_021f68dc(Struct_ov023_021f68dc* objectList, void* menu) {
    Struct_ov023_021f68dc_2* object;
    for (object = objectList->pHead_0_; object; object = object->pNext_18_) {
        object->inline_ov023_021f68dc_3(menu);
    }
    for (object = objectList->pHead_0_; object; object = object->pNext_18_) {
        object->inline_ov023_021f68dc_5(menu);
    }
    for (object = objectList->pHead_0_; object; object = object->pNext_18_) {
        object->inline_ov023_021f68dc_4(menu);
    }
    if (RunMenuOutsideTouchActions_ov023_021f6ac8(objectList, menu) != 0) return;
    StartTouchedMenuObjectCallback_ov023_021f6a1c(objectList, menu);
}

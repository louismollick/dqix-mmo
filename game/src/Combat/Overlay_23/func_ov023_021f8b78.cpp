#include <globaldefs.h>

struct Struct_ov023_021f8b78_2 { int x_0_; int y_4_; int unknown_8_; };

class Struct_ov023_021f8b78_3 {
public:
    virtual void inline_ov023_021f8b78(); virtual void inline_ov023_021f8b78_2(); virtual void inline_ov023_021f8b78_3(); virtual void inline_ov023_021f8b78_4();
    virtual void inline_ov023_021f8b78_5(); virtual void inline_ov023_021f8b78_6(); virtual void inline_ov023_021f8b78_7(); virtual void inline_ov023_021f8b78_8();
    virtual Struct_ov023_021f8b78_2 inline_ov023_021f8b78_9();
};

struct Struct_ov023_021f8b78 {
    char unknown_0_[0x34];
    unsigned short windowId_34_;
    char unknown_36_[0x3a - 0x36];
    unsigned short offsetX_3a_;
    unsigned short offsetY_3c_;
};

extern "C" void __clear(void* arg0, int arg1);
extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" Struct_ov023_021f8b78_3* FindMenuObjectById_ov023_021f6880(void* objectList, int id);

// USA: GetMenuTextPosition_ov023_021f8b78
extern "C" ARM Struct_ov023_021f8b78_2 GetMenuTextPosition_ov023_021f8b78(struct Struct_ov023_021f8b78* textObject, void* menu) {
    Struct_ov023_021f8b78_2 position;
    __clear(&position, 0xc);
    position.x_0_ = textObject->offsetX_3a_ << 12;
    position.y_4_ = textObject->offsetY_3c_ << 12;

    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    Struct_ov023_021f8b78_3* window = FindMenuObjectById_ov023_021f6880(objectList, textObject->windowId_34_);
    if (window != NULL) {
        Struct_ov023_021f8b78_2 windowPosition = window->inline_ov023_021f8b78_9();
        position.x_0_ = position.x_0_ + windowPosition.x_0_;
        position.y_4_ = position.y_4_ + windowPosition.y_4_;
    }
    return position;
}

#include <globaldefs.h>

struct Struct_0202f380 { char unknown_0_[8]; int state_8_; char unknown_c_[8]; int heightScale_14_; };

// USA: UpdateWindowFrame_0202f380
extern "C" ARM void UpdateWindowFrame_0202f380(void* frame, int ticks) {
    Struct_0202f380* frameRect = *(Struct_0202f380**)((char*)frame + 0x440);
    if (ticks == 0) ticks = 1;
    if (frameRect == 0) return;
    switch (frameRect->state_8_) {
    case 1:
        frameRect->state_8_ = 2;
        (*(Struct_0202f380**)((char*)frame + 0x440))->heightScale_14_ = 0x1000;
        break;
    case 3:
        frameRect->heightScale_14_ -= ticks * 0x199;
        if ((*(Struct_0202f380**)((char*)frame + 0x440))->heightScale_14_ <= 0) {
            (*(Struct_0202f380**)((char*)frame + 0x440))->state_8_ = 0;
            (*(Struct_0202f380**)((char*)frame + 0x440))->heightScale_14_ = 0;
        }
        break;
    case 0:
    case 2:
    default:
        return;
    }
}

#include <globaldefs.h>
#include "Input/Input.h"

struct Struct_ov023_021fd420;
extern "C" void GetMenuTouchAreaRect_ov023_021fd420(struct Struct_ov023_021fd420*, unsigned short*, unsigned short*, unsigned short*, unsigned short*);

// USA: IsMenuTouchAreaTouched_ov023_021fd46c
extern "C" ARM int IsMenuTouchAreaTouched_ov023_021fd46c(struct Struct_ov023_021fd420* touchArea) {
    if (*((unsigned char*)touchArea + 0xc) & 0x10) return 0;
    unsigned short left, top, right, bottom;
    GetMenuTouchAreaRect_ov023_021fd420(touchArea, &left, &top, &right, &bottom);
    int touchX, touchY;
    g_touchInput.GetTouchPoint(&touchX, &touchY);
    if (left <= touchX && touchX < right && top <= touchY && touchY < bottom) return 1;
    return 0;
}

#include <globaldefs.h>

struct Struct_ov005_02153954;

// USA: GetTouchedEquipmentBagCell_ov005_02155670
extern "C" ARM int GetTouchedEquipmentBagCell_ov005_02155670(Struct_ov005_02153954* equipMenuUI, int touchX, int touchY) {
    for (int i = 0; i < 16; i++) {
        int left = (i % 4) * 26 + 0x8d;
        int top = (i / 4) * 26 + 0x34;
        int right = left + 0x18;
        int bottom = top + 0x18;
        if (touchX >= left && touchY >= top && touchX <= right && touchY <= bottom)
            return i + 8;
    }
    return -1;
}

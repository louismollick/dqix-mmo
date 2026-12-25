#include <globaldefs.h>

struct TextWindow_0204c654 {
    char unknown_0_[0xc];
    short entryXs_c_[18]; // 0xc
    short entryYs_30_[18]; // 0x30
    short entryWidths_54_[18]; // 0x54
    short entryHeights_78_[18]; // 0x78
};

// USA: SetTextWindowEntryRect_0204c654
extern "C" ARM void SetTextWindowEntryRect_0204c654(struct TextWindow_0204c654* textWindow, int entryIndex, short x, short y, short width, short height) {
    if (entryIndex < 0) return;
    if (entryIndex >= 18) return;
    textWindow->entryXs_c_[entryIndex] = x;
    textWindow->entryYs_30_[entryIndex] = y;
    textWindow->entryWidths_54_[entryIndex] = width;
    textWindow->entryHeights_78_[entryIndex] = height;
}

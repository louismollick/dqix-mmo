#include <globaldefs.h>

extern "C" void FillTextWindowRect_0204cc68(void* textWindow, int colorIndex, int left, int top, short right, short bottom);

struct TextWindow_0204f3bc {
    char unknown_0_[0xa8];
    short width_a8_;
    short height_aa_;
};

// USA: DrawTextWindowHorizontalLine_0204f3bc
extern "C" ARM void DrawTextWindowHorizontalLine_0204f3bc(struct TextWindow_0204f3bc* textWindow, int y) {
    if (y < 0) return;
    short height = textWindow->height_aa_;
    short width = textWindow->width_a8_;
    short pixelWidth = width << 3;
    short pixelHeight = height << 3;
    if (y >= pixelHeight) return;
    short right = (short)(pixelWidth - 1);
    short bottom = (short)(y + 1);
    FillTextWindowRect_0204cc68(textWindow, 0xf, 1, y, right, bottom);
}

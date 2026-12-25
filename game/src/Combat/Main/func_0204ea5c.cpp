#include <globaldefs.h>

#if defined(jpn)
enum { Enum_0204ea5c_21 = 31, Enum_0204ea5c_22 = 32, Enum_0204ea5c_24 = 34, Enum_0204ea5c_23 = 33 };
#else
enum { Enum_0204ea5c_21 = 21, Enum_0204ea5c_22 = 22, Enum_0204ea5c_24 = 24, Enum_0204ea5c_23 = 23 };
#endif

struct Struct_0204cd60 {
    char unknown_0_[8];
    unsigned char* unknown_8_;
    short unknown_c_[18];
    short unknown_30_[18];
    short unknown_54_[18];
    short unknown_78_[18];
    char unknown_9c_[4];
    int unknown_a0_;
    int unknown_a4_;
    short width_a8_;
    short height_aa_;
    char unknown_ac_[4];
    short unknown_b0_;
    short unknown_b2_;
    char unknown_b4_[2];
    short unknown_b6_;
    char unknown_b8_[2];
    short unknown_ba_;
    short unknown_bc_;
    short unknown_be_;
    char unknown_c0_[5];
    unsigned char flags_c5_;
    unsigned char unknown_c6_;
    unsigned char unknown_c7_;
    char unknown_c8_[0x10];
    unsigned char unknown_d8_0_ : 2;
    unsigned char unknown_d8_2_ : 1;
    unsigned char unknown_d8_3_ : 5;
    char unknown_d9_[2];
    signed char unknown_db_[4];
};

extern "C" int GetTextWindowCornerOverlap_0204fd00(Struct_0204cd60* textWindow, int cornerMask);
extern "C" void FillTextWindowRect_0204f914(Struct_0204cd60* textWindow, int colorIndex, short left, short top, short right, short bottom);
extern "C" void* GetWindowTile_020421b0(int tileIndex);
extern "C" void DrawTextWindowTile_0204e1c8(Struct_0204cd60* textWindow, char* tile, int left, int y, int width, int height, int oddPixelMask, int evenPixelMask);

// USA: DrawTextWindowCorners_0204ea5c
extern "C" ARM void DrawTextWindowCorners_0204ea5c(Struct_0204cd60* textWindow) {
    if (textWindow->flags_c5_ & 0x10) {
        return;
    }
    if (!GetTextWindowCornerOverlap_0204fd00(textWindow, 1)) {
        FillTextWindowRect_0204f914(textWindow, 0, 0, 0, 8, 8);
        char* tile = (char*)GetWindowTile_020421b0(Enum_0204ea5c_21);
        if (tile) {
            DrawTextWindowTile_0204e1c8(textWindow, tile, 0, 0, 8, 8, 0xf0, 0xf);
        }
    }
    if (!GetTextWindowCornerOverlap_0204fd00(textWindow, 2)) {
        FillTextWindowRect_0204f914(textWindow, 0, (short)((textWindow->width_a8_ - 1) << 3), 0, (short)(textWindow->width_a8_ << 3), 8);
        char* tile = (char*)GetWindowTile_020421b0(Enum_0204ea5c_22);
        if (tile) {
            DrawTextWindowTile_0204e1c8(textWindow, tile, (short)((textWindow->width_a8_ - 1) << 3), 0, 8, 8, 0xf0, 0xf);
        }
    }
    if (!GetTextWindowCornerOverlap_0204fd00(textWindow, 4)) {
        FillTextWindowRect_0204f914(textWindow, 0, 0, (short)((textWindow->height_aa_ - 1) << 3), 8, (short)(textWindow->height_aa_ << 3));
        char* tile = (char*)GetWindowTile_020421b0(Enum_0204ea5c_24);
        if (tile) {
            DrawTextWindowTile_0204e1c8(textWindow, tile, 0, (short)((textWindow->height_aa_ - 1) << 3), 8, 8, 0xf0, 0xf);
        }
    }
    if (!GetTextWindowCornerOverlap_0204fd00(textWindow, 8)) {
        FillTextWindowRect_0204f914(textWindow, 0, (short)((textWindow->width_a8_ - 1) << 3), (short)((textWindow->height_aa_ - 1) << 3), (short)(textWindow->width_a8_ << 3), (short)(textWindow->height_aa_ << 3));
        char* tile = (char*)GetWindowTile_020421b0(Enum_0204ea5c_23);
        if (tile) {
            DrawTextWindowTile_0204e1c8(textWindow, tile, (short)((textWindow->width_a8_ - 1) << 3), (short)((textWindow->height_aa_ - 1) << 3), 8, 8, 0xf0, 0xf);
        }
    }
}

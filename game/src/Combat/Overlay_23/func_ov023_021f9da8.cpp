#include <globaldefs.h>

struct Struct_ov023_021f9da8_3 {
    char unknown_0_[0x20];
    unsigned short* pCells_20_;
    unsigned short rowCount_24_;
    unsigned short columnCount_26_;
};

struct Struct_ov023_021f9da8 {
    char unknown_0_[0xa8];
    short width_a8_;
    short height_aa_;
    short tileX_ac_;
    short tileY_ae_;
};

struct Struct_ov023_021f9da8_2 {
    char unknown_0_[0x20];
    Struct_ov023_021f9da8 textWindow_20_;
    Struct_ov023_021f9da8* inline_ov023_021f9da8() { return &textWindow_20_; }
};

extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" void* FindMenuObjectById_ov023_021f6880(void* objectList, int id);
extern "C" Struct_ov023_021f9da8_2* FindMenuWindowForText_ov023_021f9cb8(void* grid, void* menu, void* textObject);

// USA: GetTouchedPageStep_ov023_021f9da8
extern "C" ARM int GetTouchedPageStep_ov023_021f9da8(Struct_ov023_021f9da8_3* grid, void* menu, int touchX, int touchY) {
    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    unsigned short cellCount = grid->rowCount_24_ * grid->columnCount_26_;
    unsigned short i;
    for (i = 0; i < cellCount; i++) {
        void* textObject = FindMenuObjectById_ov023_021f6880(objectList, grid->pCells_20_[i]);
        Struct_ov023_021f9da8_2* window = FindMenuWindowForText_ov023_021f9cb8(grid, menu, textObject);
        if (window == 0) {
            continue;
        }
        Struct_ov023_021f9da8* textWindow = window->inline_ov023_021f9da8();
        if (textWindow == 0) {
            continue;
        }
        short top = textWindow->tileY_ae_ * 8;
        short left = textWindow->tileX_ac_;
        short width = textWindow->width_a8_;
        left = left * 8;
        width = width * 8;
        short bottom = (short)(textWindow->height_aa_ * 8) + top;
        short right = left + width;
        short leftCornerX = left;
        int pageStep = 0;
        if (bottom - 16 > touchY) {
            return 0;
        }
        if (touchY >= bottom) {
            return 0;
        }
        if (leftCornerX <= touchX && touchX < leftCornerX + 16) {
            pageStep--;
        }
        if (right - 16 > touchX) {
            return pageStep;
        }
        if (touchX < right) {
            pageStep = 1;
        }
        return pageStep;
    }
    return 0;
}

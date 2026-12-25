#include <globaldefs.h>

struct MenuCursor_0205bd04;
extern "C" int GetTouchedMenuCursorIndex_0205bd04(struct MenuCursor_0205bd04*);

struct MenuCursor_0205bcdc;
extern "C" void SetTouchMenuCursorIndex_0205bcdc(struct MenuCursor_0205bcdc*, int);

struct Struct_0205bd78 {
    int itemCount_0_;
    char unknown_4_[0x1c];
    int* pMajorCount_20_;
    int* pMinorCount_24_;
    int* pMajorIndex_28_;
    int* pMinorIndex_2c_;
    char unknown_30_[0x4];
    int entryCount_34_;
    short originX_38_;
    short originY_3a_;
    short* pEntryXs_3c_;
    short* pEntryYs_40_;
    short* pEntryWidths_44_;
    short* pEntryHeights_48_;
};

// USA: MoveMenuCursorToTouchedEntry_0205bd78
extern "C" ARM int MoveMenuCursorToTouchedEntry_0205bd78(struct Struct_0205bd78* cursor, int x, int y) {
    if (cursor->entryCount_34_ == 0) return -1;
    if (cursor->pEntryXs_3c_ == 0) return -1;
    if (cursor->pEntryYs_40_ == 0) return -1;
    if (cursor->pEntryWidths_44_ == 0) return -1;
    if (cursor->pEntryHeights_48_ == 0) return -1;

    x -= cursor->originX_38_;
    y -= cursor->originY_3a_;

    int minorIndex = 0;
    while (minorIndex < *cursor->pMinorCount_24_) {
        int majorIndex = 0;
        while (majorIndex < *cursor->pMajorCount_20_) {
            int entry = majorIndex * *cursor->pMinorCount_24_ + minorIndex;
            if (cursor->entryCount_34_ > entry) {
                short entryX = cursor->pEntryXs_3c_[entry];
                short entryY = cursor->pEntryYs_40_[entry];
                short entryWidth = cursor->pEntryWidths_44_[entry];
                short entryHeight = cursor->pEntryHeights_48_[entry];
                int entryRight = entryX + entryWidth;
                int entryBottom = entryY + entryHeight;
                if (x >= entryX && entryRight >= x && y >= entryY && entryBottom >= y) {
                    *cursor->pMinorIndex_2c_ = minorIndex;
                    *cursor->pMajorIndex_28_ = majorIndex;
                    int touchedIndex = GetTouchedMenuCursorIndex_0205bd04((struct MenuCursor_0205bd04*)cursor);
                    if (cursor->itemCount_0_ <= touchedIndex) touchedIndex = -1;
                    SetTouchMenuCursorIndex_0205bcdc((struct MenuCursor_0205bcdc*)cursor, touchedIndex);
                    return touchedIndex;
                }
            }
            majorIndex++;
        }
        minorIndex++;
    }
    return -1;
}

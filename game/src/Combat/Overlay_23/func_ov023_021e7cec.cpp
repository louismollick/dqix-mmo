#include <globaldefs.h>

struct Struct_ov023_021fd7fc { unsigned char windowId_0_; unsigned char textX_1_; unsigned char textY_2_; signed char width_3_; signed char height_4_; unsigned char characterAdvance_5_; unsigned char lineHeight_6_; };
extern Struct_ov023_021fd7fc gPlayerInfoPanelTextWindowEntries_ov023_021fd7fc[];

struct Struct_ov023_021e7cec {
    char unknown_0_[0x118];
    unsigned short nextWidth_118_;
    unsigned short nextHeight_11a_;
    unsigned short nextX_11c_;
    unsigned short nextY_11e_;
    unsigned short nextTextX_120_;
    unsigned short nextTextY_122_;
    unsigned short nextCharacterAdvance_124_;
    unsigned short nextLineHeight_126_;
    char unknown_128_[0x129 - 0x128];
    unsigned char nextWindowId_129_;
    char unknown_12a_[0x12d - 0x12a];
    unsigned char isNextWindowTransparent_12d_;
    unsigned char isNextWindowFrameless_12e_;
};

// USA: SetNextPlayerInfoPanelTextWindow_ov023_021e7cec
extern "C" ARM void SetNextPlayerInfoPanelTextWindow_ov023_021e7cec(struct Struct_ov023_021e7cec* panel, unsigned char windowId, unsigned short x, unsigned short y) {
    int i = 0;
    struct Struct_ov023_021fd7fc* windowEntry;
    while (gPlayerInfoPanelTextWindowEntries_ov023_021fd7fc[i].windowId_0_ != 0xff) {
        windowEntry = &gPlayerInfoPanelTextWindowEntries_ov023_021fd7fc[i];
        if (windowEntry->windowId_0_ == windowId) {
            panel->nextWindowId_129_ = windowEntry->windowId_0_;
            panel->nextX_11c_ = x;
            panel->nextY_11e_ = y;
            unsigned char textY = windowEntry->textY_2_;
            unsigned char textX = windowEntry->textX_1_;
            panel->nextTextX_120_ = textX;
            panel->nextTextY_122_ = textY;
            signed char height = windowEntry->height_4_;
            signed char width = windowEntry->width_3_;
            panel->nextWidth_118_ = width;
            panel->nextHeight_11a_ = height;
            unsigned char lineHeight = windowEntry->lineHeight_6_;
            unsigned char characterAdvance = windowEntry->characterAdvance_5_;
            panel->nextCharacterAdvance_124_ = characterAdvance;
            panel->nextLineHeight_126_ = lineHeight;
            panel->isNextWindowTransparent_12d_ = 0;
            panel->isNextWindowFrameless_12e_ = 0;
            if (windowEntry->windowId_0_ == 0x10) {
                panel->isNextWindowTransparent_12d_ = 1;
                panel->isNextWindowFrameless_12e_ = 1;
            }
            return;
        }
        i++;
    }
}

#include <globaldefs.h>

struct BGLayer_0204fd00_2 {
    char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char unknown_1c_4_ : 4;
};

struct TextWindow_0204fd00 {
    TextWindow_0204fd00* pPreviousTextWindow_0_;
    BGLayer_0204fd00_2* pBGLayer_4_;
    char unknown_8_[0xa8 - 0x8];
    short width_a8_;
    short height_aa_;
    short tileX_ac_;
    short tileY_ae_;
    char unknown_b0_[0xc5 - 0xb0];
    unsigned char flags_c5_;
};

extern "C" int IsPointInRect_0204ea28(short x, short y, short left, short top, short right, short bottom);

// USA: GetTextWindowCornerOverlap_0204fd00
extern "C" ARM int GetTextWindowCornerOverlap_0204fd00(TextWindow_0204fd00* textWindow, int cornerMask) {
    int overlap;
    short top;
    short earlierLeft;
    short earlierTop;
    short earlierRight;
    short earlierBottom;
    short left;
    short right;
    short bottom;
    unsigned char isSubScreen;
    TextWindow_0204fd00* earlierWindow;
    earlierWindow = textWindow->pPreviousTextWindow_0_;
    if (earlierWindow == NULL) {
        return 0;
    }
    left = textWindow->tileX_ac_;
    top = textWindow->tileY_ae_;
    right = left + textWindow->width_a8_;
    bottom = top + textWindow->height_aa_;
    isSubScreen = 0;
    overlap = 0;
    if (textWindow->pBGLayer_4_ != NULL) {
        isSubScreen = textWindow->pBGLayer_4_->isSubScreen_1c_0_;
    }
    while (earlierWindow != NULL) {
        if (earlierWindow->pBGLayer_4_ != NULL && textWindow->pBGLayer_4_ != NULL && isSubScreen != earlierWindow->pBGLayer_4_->isSubScreen_1c_0_) {
            earlierWindow = earlierWindow->pPreviousTextWindow_0_;
            continue;
        }
        if (earlierWindow->flags_c5_ & 0x20) {
            earlierWindow = earlierWindow->pPreviousTextWindow_0_;
            continue;
        }
        if ((earlierWindow->flags_c5_ & 4) && (earlierWindow->flags_c5_ & 0x10)) {
            earlierWindow = earlierWindow->pPreviousTextWindow_0_;
            continue;
        }
        earlierLeft = earlierWindow->tileX_ac_;
        earlierTop = earlierWindow->tileY_ae_;
        earlierRight = earlierLeft + earlierWindow->width_a8_;
        earlierBottom = earlierTop + earlierWindow->height_aa_;
        if (cornerMask & 1) {
            if (IsPointInRect_0204ea28(left, top, earlierLeft, earlierTop, earlierRight, earlierBottom)) {
                if (left != earlierLeft || top != earlierTop) {
                    overlap = 5;
                    if (left == earlierLeft) {
                        overlap = 1;
                    } else if (top == earlierTop) {
                        overlap = 2;
                    }
                    break;
                }
            }
        }
        if (cornerMask & 2) {
            if (IsPointInRect_0204ea28(right - 1, top, earlierLeft, earlierTop, earlierRight, earlierBottom)) {
                if (right != earlierRight || top != earlierTop) {
                    overlap = 5;
                    if (right == earlierRight) {
                        overlap = 3;
                    } else if (top == earlierTop) {
                        overlap = 2;
                    }
                    break;
                }
            }
        }
        if (cornerMask & 4) {
            if (IsPointInRect_0204ea28(left, bottom - 1, earlierLeft, earlierTop, earlierRight, earlierBottom)) {
                if (left != earlierLeft || bottom != earlierBottom) {
                    overlap = 5;
                    if (left == earlierLeft) {
                        overlap = 1;
                    } else if (bottom == earlierBottom) {
                        overlap = 4;
                    }
                    break;
                }
            }
        }
        if (cornerMask & 8) {
            if (IsPointInRect_0204ea28(right - 1, bottom - 1, earlierLeft, earlierTop, earlierRight, earlierBottom)) {
                if (right != earlierRight || bottom != earlierBottom) {
                    overlap = 5;
                    if (right == earlierRight) {
                        overlap = 3;
                    } else if (bottom == earlierBottom) {
                        overlap = 4;
                    }
                    break;
                }
            }
        }
        earlierWindow = earlierWindow->pPreviousTextWindow_0_;
    }
    return overlap;
}

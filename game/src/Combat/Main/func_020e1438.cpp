#include <globaldefs.h>

struct CanvasRectSize_020ee958 {
    unsigned char width_0_;
    unsigned char height_1_;
    unsigned char unknown_2_[2];
    unsigned int oamSizeBits_4_;
};

struct CanvasRectDefinition_020e1438 {
    unsigned int oamSizeBits_0_;
    unsigned int unknown_4_;
    unsigned char x_8_;
    unsigned char y_9_;
    unsigned char width_a_;
    unsigned char height_b_;
};

extern CanvasRectSize_020ee958 gCanvasRectSizeTable_020ee958[];

#pragma opt_common_subs off

// USA: FillCanvasRectDefinitions_020e1438
extern "C" ARM unsigned int FillCanvasRectDefinitions_020e1438(CanvasRectDefinition_020e1438* rectDefinitions, unsigned int maxRectCount,
                                                      unsigned int x, unsigned int y,
                                                      unsigned int width, unsigned int height) {
    unsigned int rectCount;
    unsigned int offsetY;
    unsigned char rectX;

    if (maxRectCount == 0) {
        return 0;
    }
    rectCount = 0;
    offsetY = 0;
    rectX = (unsigned char)x;

    while (offsetY < height) {
        CanvasRectSize_020ee958* rectSize = 0;
        CanvasRectSize_020ee958* sizeEntry = gCanvasRectSizeTable_020ee958;
        unsigned int i = 0;
        unsigned int remainingHeight = height - offsetY;

        while (i < 12) {
            if (sizeEntry->width_0_ == width && sizeEntry->height_1_ <= remainingHeight) {
                rectSize = sizeEntry;
                break;
            }
            i++;
            sizeEntry++;
        }

        if (rectSize != 0) {
            rectDefinitions[rectCount].x_8_ = rectX;
            rectDefinitions[rectCount].y_9_ = (unsigned char)(offsetY + y);
            rectDefinitions[rectCount].width_a_ = rectSize->width_0_;
            rectDefinitions[rectCount].height_b_ = rectSize->height_1_;
            rectDefinitions[rectCount].oamSizeBits_0_ = rectSize->oamSizeBits_4_;
            rectCount++;
            offsetY += rectSize->height_1_;
        } else {
            unsigned int halfWidth = width >> 1;
            unsigned int splitHeight = height - offsetY;
            rectCount += FillCanvasRectDefinitions_020e1438(rectDefinitions + rectCount, maxRectCount - rectCount, x, offsetY, halfWidth, splitHeight);
            rectCount += FillCanvasRectDefinitions_020e1438(rectDefinitions + rectCount, maxRectCount - rectCount, x + (width >> 1), offsetY,
                                               halfWidth, splitHeight);
            break;
        }

        if (rectCount >= maxRectCount) {
            break;
        }
    }
    return rectCount;
}

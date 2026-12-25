#include <globaldefs.h>

struct CanvasRect_0205b1ac {
    int characterOffset_0_;
    short x_4_;
    short y_6_;
    short width_8_;
    short height_a_;
};

// USA: FindCanvasRect_0205b1ac
extern "C" ARM struct CanvasRect_0205b1ac* FindCanvasRect_0205b1ac(struct CanvasRect_0205b1ac* rects, unsigned int rectCount, int x, int y) {
    struct CanvasRect_0205b1ac* rect = rects;
    unsigned char i;
    for (i = 0; i < rectCount; i++) {
        if (rect->x_4_ <= x && x < rect->x_4_ + rect->width_8_ && rect->y_6_ <= y && y < rect->y_6_ + rect->height_a_) {
            return rect;
        }
        rect++;
    }
    return NULL;
}

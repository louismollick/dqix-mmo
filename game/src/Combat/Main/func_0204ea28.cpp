#include <globaldefs.h>

// USA: IsPointInRect_0204ea28
extern "C" ARM int IsPointInRect_0204ea28(short x, short y, short left, short top, short right, short bottom) {
    int isInside = 0;
    if (left <= x && x < right && top <= y && y < bottom) {
        isInside = 1;
    }
    return isInside;
}

#include "host.h"
#include <globaldefs.h>

struct Struct_020437bc {
    short unknown_0_, unknown_2_, unknown_4_, unknown_6_;
};

extern const unsigned char data_020e7ade[][8];

// USA: func_020437bc
extern "C" ARM void func_020437bc(unsigned short* arg0, const Struct_020437bc* arg1, int arg2) {
    if (arg0 == NULL || arg1 == NULL) return;
    if (arg1->unknown_4_ == 0 || arg1->unknown_6_ == 0) return;
    const unsigned char* tiles = data_020e7ade[arg2];
    int left = arg1->unknown_0_ >> 3;
    int top = arg1->unknown_2_ >> 3;
    int right = (arg1->unknown_0_ + arg1->unknown_4_) >> 3;
    int bottom = (arg1->unknown_2_ + arg1->unknown_6_) >> 3;
    // The dialogue frame consists of four corners, four repeating edges
    // and a solid centre. Record only the tiles that are actually painted.
    auto paint = [](unsigned short* dst, int count, unsigned short tile) {
        if (count <= 0) return;
        host_tile_run(dst, count, tile, false);
        for (int i = 0; i < count; ++i) dst[i] = tile;
    };
    for (int y = top; y <= bottom; ++y) {
        unsigned short* row = arg0 + y * 32;
        int corner = y == bottom ? 2 : y == top ? 0 : 6;
        paint(row + left, 1, tiles[corner] - 0x13);
        paint(row + right, 1, tiles[corner + 1] - 0x13);
        paint(row + left + 1, right - left - 1, y == bottom ? tiles[5] - 0x13 : y == top ? tiles[4] - 0x13 : 1);
    }
}

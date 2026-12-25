#include <globaldefs.h>
#include "host.h"
#include "NitroSDK/Cache.h"

// USA: func_0203b97c
extern "C" ARM void func_0203b97c(void*, unsigned short* screen, int width, int height,
    int left, int top, const unsigned short* image, unsigned int columns, unsigned int rows, unsigned short firstTile) {
    if (left >= width || top >= height) return;
    for (unsigned int row = 0; row < rows; ++row) {
        int y = top + row;
        if (y < 0 || y >= height) continue;
        // A 64-wide map is two consecutive 32x32 blocks. Split clipped
        // rows at their boundary so the client can use the same ROM row.
        for (int x = left < 0 ? 0 : left; x < width && (unsigned)(x - left) < columns; ) {
            unsigned int count = 32 - (x & 31);
            if (count > (unsigned)(width - x)) count = width - x;
            if (count > columns - (x - left)) count = columns - (x - left);
            unsigned int block = (y / 32) * (width / 32) + x / 32;
            unsigned short* dst = screen + x + (y << 5) + block * 0x3e0;
            const unsigned short* src = image + row * columns + (x - left);
            host_map_row(src, dst, count * 2, firstTile);
            for (unsigned int i = 0; i < count; ++i) dst[i] = src[i] + firstTile;
            x += count;
        }
    }
    CleanInvalidateCacheRange(screen, height * (width << 1));
}

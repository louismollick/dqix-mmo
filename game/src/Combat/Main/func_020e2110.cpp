#include <globaldefs.h>

extern "C" ARM void* GetWindowTile_020421b0(int tileIndex);
extern "C" ARM void func_0205b530(void* arg0, void* arg1, short arg2, short arg3, int arg4, int arg5);
extern "C" ARM void* __clear(void* arg0, int arg1);

extern unsigned char gFrameCornerTileIndices_020ee94c;

// USA: DrawCanvasFrame_020e2110
extern "C" ARM void DrawCanvasFrame_020e2110(void* canvasWindow) {
    void* layout = *(void**)((char*)canvasWindow + 4);
    void* canvas = *(void**)((char*)layout + 4);
    unsigned char width = ((unsigned char*)layout)[0x3a];
    unsigned char height = ((unsigned char*)layout)[0x3b];

    void* topTile = GetWindowTile_020421b0(1);
    void* bottomTile = GetWindowTile_020421b0(6);
    if (topTile != 0 && bottomTile != 0) {
        int x, i;
        int edgeWidth = width - 9;
        for (x = 8, i = 0; i < edgeWidth >> 3; x += 8, i++) {
            func_0205b530(canvas, topTile, x, 0, 8, 0xf);
            func_0205b530(canvas, bottomTile, x, (short)(height - 8), 8, 0xf);
        }
    }

    void* leftTile = GetWindowTile_020421b0(3);
    void* rightTile = GetWindowTile_020421b0(4);
    if (leftTile != 0 && rightTile != 0) {
        int y, i;
        int edgeHeight = height - 9;
        for (y = 8, i = 0; i < edgeHeight >> 3; y += 8, i++) {
            func_0205b530(canvas, leftTile, 0, y, 8, 0xf);
            func_0205b530(canvas, rightTile, (short)(width - 8), y, 8, 0xf);
        }
    }

    short cornerX[4];
    short cornerY[4];
    __clear(cornerX, 8);
    short rightX = (short)(width - 8);
    cornerX[1] = rightX;
    cornerX[3] = rightX;
    __clear(cornerY, 8);
    short bottomY = (short)(height - 8);
    cornerY[2] = bottomY;
    cornerY[3] = bottomY;

    int i;
    for (i = 0; i < 4; i++) {
        int tileId = (&gFrameCornerTileIndices_020ee94c)[i];
        void* tile = GetWindowTile_020421b0(tileId);
        if (tile != 0) {
            func_0205b530(canvas, tile, cornerX[i], cornerY[i], 8, 0xf);
        }
    }
}

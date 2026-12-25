#include <globaldefs.h>


extern "C" int func_020420e8(void* arg0, int arg1);
extern "C" int AppendPositionTag_02041a90(char* buffer, int x, int y);
extern "C" int AppendText_02042058(char* buffer, const char* text);
extern "C" int AppendFilledRectTag_02041bac(char* buffer, int colorIndex, int x, int y, int width, int height);


// USA: BuildAccoladeText_ov023_021ed254
extern "C" ARM void BuildAccoladeText_ov023_021ed254(char* display, char* buffer) {
    if (buffer == 0) return;

    unsigned char entryIndex = *(unsigned char*)(display + 0x28);
    char* entries = *(char**)(display + 0x20);
    char* name = entries + entryIndex * 0x244 + 0xc;
    int nameWidth = func_020420e8(name, 1);
    int freeWidth = 0xa0 - nameWidth;
    int x = freeWidth / 2;
    if (x < 0) x = 0;
    AppendPositionTag_02041a90(buffer, x, 6);

    if (name != 0) {
        AppendText_02042058(buffer, name);
    }


    if (!(*(unsigned short*)(display + 0x438) & 0x2)) {
        short sweepX = *(short*)(display + 0x448);
        short boxX = sweepX - 0xc;
        short boxWidth = 0xa0 - boxX;
        if (boxX > 0 && boxWidth > 0) {
            AppendFilledRectTag_02041bac(buffer, 1, boxX, 1, boxWidth, 0x16);
        } else if (boxX <= 0) {
            AppendFilledRectTag_02041bac(buffer, 1, 1, 1, 0x9e, 0x16);
        }
    }
    *(unsigned short*)(display + 0x438) &= ~0x2;
}

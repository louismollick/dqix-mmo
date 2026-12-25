#include <globaldefs.h>

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

extern "C" int func_020420e8(void* arg0, int arg1);
extern "C" int AppendPositionTag_02041a90(char* buffer, int x, int y);
extern "C" int AppendText_02042058(char* buffer, const char* text);
extern "C" int AppendFilledRectTag_02041bac(char* buffer, int colorIndex, int x, int y, int width, int height);

#if defined(jpn)
extern "C" void __clear(void*, int);
extern "C" void func_02041f50(const char*, char*);
extern "C" int func_020d2ff0(const char*);
#endif

// USA: BuildAccoladeText_ov023_021ed254
extern "C" ARM void BuildAccoladeText_ov023_021ed254(char* display, char* buffer) {
    if (buffer == 0) return;

    unsigned char entryIndex = *(unsigned char*)(display + 0x28);
    char* entries = *(char**)(display + 0x20);
#if defined(jpn)
    char* entry = entries + entryIndex * 0x15c;
    char convertedName[0x80];
    __clear(convertedName, 0x80);
    func_02041f50(entry + 0xc, convertedName);
    int length = func_020d2ff0(convertedName);
    int x = (0x80 - (length / 2) * 12) / 2;
    int y = 6;
    if (length != func_020d2ff0(entry + 0xc)) y = 8;
    AppendPositionTag_02041a90(buffer, x, y);
    AppendText_02042058(buffer, entry + 0xc);
#else
    char* name = entries + entryIndex * 0x244 + 0xc;
    int nameWidth = func_020420e8(name, 1);
    int freeWidth = 0xa0 - nameWidth;
    int x = freeWidth / 2;
    if (x < 0) x = 0;
    AppendPositionTag_02041a90(buffer, x, 6);

    if (name != 0) {
        AppendText_02042058(buffer, name);
    }

    #endif

    if (!(*(unsigned short*)(display + 0x438) & 0x2)) {
        short sweepX = *(short*)(display + 0x448);
#if defined(jpn)
        short boxX = sweepX - 0x1c;
        short boxWidth = 0x80 - boxX;
#else
        short boxX = sweepX - 0xc;
        short boxWidth = 0xa0 - boxX;
#endif
        if (boxX > 0 && boxWidth > 0) {
            AppendFilledRectTag_02041bac(buffer, 1, boxX, 1, boxWidth, 0x16);
        } else if (boxX <= 0) {
#if defined(jpn)
            AppendFilledRectTag_02041bac(buffer, 1, 1, 1, 0x7e, 0x16);
#else
            AppendFilledRectTag_02041bac(buffer, 1, 1, 1, 0x9e, 0x16);
#endif
        }
    }
    *(unsigned short*)(display + 0x438) &= ~0x2;
}

#include <globaldefs.h>

#if defined(jpn)
#define func_02045f3c func_02046c78
#endif

extern "C" int GetMessageWindow_020421a0();
#if defined(jpn)
extern "C" void func_02046c78(void*, void*, int, int, int, int, int, int);
#define DRAW_DIGIT(ctx, rec, x, y, color) func_02046c78(ctx, rec, x, y, color, 8, 0, 0)
#define DIGIT_BASE 0x3d84
#define DIGIT_STEP 8
#else
extern "C" void func_02045f3c(void*, void*, int, int, int, int, int, int, int, int);
#define DRAW_DIGIT(ctx, rec, x, y, color) func_02045f3c(ctx, rec, x, y, color, 8, 0, 0, 0, 0x11)
#define DIGIT_BASE 0x3e0c
#define DIGIT_STEP 5
#endif

// USA: DrawEquipMenuTwoDigitNumber_ov005_02155258
extern "C" ARM void DrawEquipMenuTwoDigitNumber_ov005_02155258(void* equipMenuUI, int number,
#if defined(jpn)
    int x, int y
#else
    short x, short y
#endif
    , unsigned short color) {
    int messageWindow = GetMessageWindow_020421a0();
    volatile unsigned int* geometryRegisters = (volatile unsigned int*)0x04000444;
    geometryRegisters[0] = 0;
    geometryRegisters[0x2f] = 1;
    geometryRegisters[0xb] = 0;
    geometryRegisters[0xb] = 0;
    geometryRegisters[0xb] = 0xffc01000;
    int tens = number / 10;
    int ones = number % 10;
    #if defined(jpn)
    int digitX = x;
#else
    short digitX = x;
#endif
    if (tens != 0) {
#if !defined(jpn)
        if (ones == 1) digitX++;
        if (tens == 1) digitX++;
#endif
        DRAW_DIGIT((void*)messageWindow, (char*)equipMenuUI + DIGIT_BASE + tens * 6, digitX, y, color);
    }
    digitX = x + DIGIT_STEP;
#if !defined(jpn)
    if (ones == 1) digitX++;
#endif
    DRAW_DIGIT((void*)messageWindow, (char*)equipMenuUI + DIGIT_BASE + ones * 6, digitX, y, color);
    *(volatile unsigned int*)0x04000504 = 0;
    *(volatile unsigned int*)0x04000448 = 1;
}

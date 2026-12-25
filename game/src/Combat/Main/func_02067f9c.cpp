#include <globaldefs.h>

struct FontGlyph_0204254c;
extern "C" FontGlyph_0204254c* FindFontGlyph_0204254c(int text, int font);

// USA: StartsWithVowel_02067f9c
extern "C" ARM int StartsWithVowel_02067f9c(int* noun, int text, int font) {
    if (noun != 0) {
        int grammar = *(int*)((char*)noun + 8);
        unsigned int hasInitialVowelSound = ((unsigned int)grammar << 3) >> 31;
        if (hasInitialVowelSound != 0) {
            return 1;
        }
    }
    if (text == 0) {
        return 0;
    }
    FontGlyph_0204254c* glyph = FindFontGlyph_0204254c(text, font);
    if (glyph != 0) {
        signed char codeLengthAndFlags = *((signed char*)glyph + 5);
        return (codeLengthAndFlags << 25) >> 31;
    }
    return 0;
}

#include <globaldefs.h>

struct FontGlyph_0204254c
{
    char unknown_0_[5];
    signed char codeLength_5_0_ : 6;
    signed char unknown_5_6_ : 1;
    signed char isLowercase_5_7_ : 1;
};
struct Struct_02067fec
{
    unsigned int unknown_0_0_ : 28;
    unsigned int hasInitialVowelSound_3_4_ : 1;
    unsigned int unknown_3_5_ : 1;
    unsigned int isInitialVowelFromText_3_6_ : 1;
    unsigned int unknown_3_7_ : 1;
};
struct Struct_02067fec_2
{
    char unknown_0_[8];
    Struct_02067fec grammar_8_;
};
extern "C" FontGlyph_0204254c* FindFontGlyph_0204254c(int, int);
extern "C" int StartsWithVowel_02067f9c(Struct_02067fec_2*, int, int);

// USA: StartsWithFrenchVowelSound_02067fec
extern "C" ARM int StartsWithFrenchVowelSound_02067fec(Struct_02067fec_2* noun, signed char* text, int font)
{
    if (noun && !noun->grammar_8_.isInitialVowelFromText_3_6_)
        return noun->grammar_8_.hasInitialVowelSound_3_4_;
    signed char* cursor = text;
    FontGlyph_0204254c* glyph = FindFontGlyph_0204254c((int)cursor, font);
    if (glyph)
    {
        if (glyph->unknown_5_6_)
            return 1;
        int firstLetter = *cursor;
        cursor += glyph->codeLength_5_0_;
        if (firstLetter == 'h')
        {
            glyph = FindFontGlyph_0204254c((int)cursor, font);
            if (glyph && glyph->unknown_5_6_)
                return !StartsWithVowel_02067f9c(noun, (int)(cursor + glyph->codeLength_5_0_), font);
        }
        else if (firstLetter == 'y')
            return !StartsWithVowel_02067f9c(noun, (int)cursor, font);
    }
    return 0;
}

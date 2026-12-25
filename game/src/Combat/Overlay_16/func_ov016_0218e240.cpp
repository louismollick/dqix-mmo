#include <globaldefs.h>
#include <std_library_functions.h>

struct Struct_ov016_0218e240 {
    int unknown_0_;
    signed char width_4_;
    signed char codeLength_5_0_ : 6;
    signed char unknown_5_6_ : 2;
    char unknown_6_[2];
};

extern "C" char data_ov016_0219d06d[];
extern "C" char gEscapedNewline_ov016_0219d06f[];

extern "C" int GetFontDefaultWidth_02042648(int font);
extern "C" int FindFontGlyphIndex_020424e4(int text, int font);
extern "C" struct Struct_ov016_0218e240* GetFontGlyph_020425b4(int glyphIndex, int font);
extern "C" int GetFontKerning_020425e4(int previousGlyphIndex, int glyphIndex, int font);
extern "C" void* __clear(void* arg0, int arg1);
extern "C" int func_020420e8(char* arg0, int arg1);
extern "C" void func_ov016_0218e17c(unsigned short* arg0, int arg1, int arg2, void* arg3, int arg4, int arg5);

// USA: DrawMovieSubtitle_ov016_0218e240
extern "C" ARM void DrawMovieSubtitle_ov016_0218e240(unsigned short* backBuffer, char* text, unsigned short color, int x, int y, unsigned char isCentered, unsigned short isOutlined, int visibleCharacterCount) {
    int characterCount = 0;
    int glyphX = x;
    struct Struct_ov016_0218e240* glyph;
    int nextLineIndex;
    int glyphY = y;
    short previousGlyphIndex = 0xff;
    int defaultWidth = GetFontDefaultWidth_02042648(1) & 0xff;
    int codeLength;
    int lineStartX[3];
    lineStartX[0] = glyphX;
    lineStartX[1] = glyphX;
    lineStartX[2] = glyphX;

    if (isCentered != 0) {
        int firstNewlineLength = 1;
        char* firstNewline = strstr(text, data_ov016_0219d06d);
        if (firstNewline == 0) {
            firstNewline = strstr(text, gEscapedNewline_ov016_0219d06f);
            firstNewlineLength = 2;
        }
        if (firstNewline != 0) {
                        int firstLineLength = firstNewline - text;
            char textCopy[0x200];
            __clear(textCopy, 0x200);
            sprintf(textCopy, text);
            memset(textCopy + firstLineLength, 0, firstNewlineLength);
            lineStartX[0] = (0x100 - func_020420e8(textCopy, 1)) >> 1;
            lineStartX[1] = (0x100 - func_020420e8(textCopy + (firstLineLength + firstNewlineLength), 1)) >> 1;
            glyphY -= 0xe;
        } else {
            lineStartX[0] = (0x100 - func_020420e8(text, 1)) >> 1;
        }
    }

    nextLineIndex = 0;
    glyphX = lineStartX[nextLineIndex];
    nextLineIndex++;

    for (;;) {
        if (visibleCharacterCount <= characterCount) break;
        if (text[0] == 0) break;
        int newlineLength = 1;
                int isNewline = (text[0] == '\n') ? newlineLength : 0;
        if (memcmp((unsigned char*)text, (unsigned char*)gEscapedNewline_ov016_0219d06f, 2) == 0) {
                        isNewline = 1; 1;
            newlineLength = 2;
        }
        if (isNewline != 0) {
            glyphX = lineStartX[nextLineIndex];
            text += newlineLength;
            nextLineIndex++;
            previousGlyphIndex = 0xff;
            glyphY += 0xe;
            continue;
        }

                int advance = defaultWidth + 1;
        codeLength = 1;
        unsigned char glyphIndex = FindFontGlyphIndex_020424e4((int)text, 1);
        if (glyphIndex != 0xff) {
                        glyph = GetFontGlyph_020425b4(glyphIndex, 1);
            if (isOutlined != 0) {
                func_ov016_0218e17c(backBuffer, glyphX - 1, glyphY, glyph, 0, 1);
                func_ov016_0218e17c(backBuffer, glyphX + 1, glyphY, glyph, 0, 1);
                func_ov016_0218e17c(backBuffer, glyphX, glyphY - 1, glyph, 0, 1);
                func_ov016_0218e17c(backBuffer, glyphX, glyphY + 1, glyph, 0, 1);
            }
            glyphX += GetFontKerning_020425e4(previousGlyphIndex, glyphIndex, 1);
            func_ov016_0218e17c(backBuffer, glyphX, glyphY, glyph, color, 1);
            previousGlyphIndex = glyphIndex;
                        advance = glyph->width_4_ + 1;
            codeLength = glyph->codeLength_5_0_;
        } else {
            previousGlyphIndex = 0xff;
        }
        glyphX += advance;
        text += codeLength;
        characterCount++;
    }
}

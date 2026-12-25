#include <globaldefs.h>

extern "C" int func_020420e8(const char* arg0, int arg1);
extern "C" int AppendXPositionTag_02041a28(char* buffer, int x);
extern "C" int AppendText_02042058(char* buffer, const char* text);
extern "C" int AppendXOffsetTag_02041acc(char* buffer, int xOffset);

struct TextBuffer_ov002_0215b8c8 { char* pBuffer_0_; };

// USA: AppendCenteredText_ov002_0215b8c8
extern "C" ARM void AppendCenteredText_ov002_0215b8c8(struct TextBuffer_ov002_0215b8c8* textBuffer, const char* text, int font) {
    int textWidth = func_020420e8(text, font & 0xff);
    int padding = (((textWidth + 0x17) & ~7) - textWidth) >> 1;
    AppendXPositionTag_02041a28(textBuffer->pBuffer_0_, padding);
    AppendText_02042058(textBuffer->pBuffer_0_, text);
    AppendXOffsetTag_02041acc(textBuffer->pBuffer_0_, padding - 5);
}

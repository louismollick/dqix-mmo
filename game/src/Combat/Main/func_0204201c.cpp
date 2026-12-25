#include <globaldefs.h>

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

extern char gRightAlignedTextFormat_020efffc;

extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern "C" ARM int func_020d2ff0(const char* arg0);

// USA: AppendRightAlignedText_0204201c
extern "C" ARM int AppendRightAlignedText_0204201c(char* buffer, int text, int rightX) {
    char* end = buffer + func_020d2ff0(buffer);
    return (end + sprintf(end, &gRightAlignedTextFormat_020efffc, rightX, text)) - buffer;
}

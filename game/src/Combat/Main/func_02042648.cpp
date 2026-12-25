#include <globaldefs.h>

extern int gFontDefaultWidths_020e7a94[];

// USA: GetFontDefaultWidth_02042648
extern "C" ARM int GetFontDefaultWidth_02042648(int font) {
    return gFontDefaultWidths_020e7a94[font];
}

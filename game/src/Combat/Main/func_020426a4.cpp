#include <globaldefs.h>
extern "C" int func_02042658(void*, int);

extern "C" int GetFontForFontSize_02042190(int fontSize);

// USA: GetNumberTextWidth_020426a4
extern "C" ARM int GetNumberTextWidth_020426a4(int fontSize, int number) {
    return func_02042658((void*)(GetFontForFontSize_02042190(fontSize)), (int)(number));
}

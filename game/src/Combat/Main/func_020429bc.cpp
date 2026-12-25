#include <globaldefs.h>
#include "Resource/FontGlyphTable.h"

struct Struct_02107800_2 {
    char unknown1_0_[0x10];
    Struct_0203bebc* pFontSet_10_;
};

extern Struct_02107800_2 data_02107800;

// USA: GetFontSetForFontSize_020429bc
extern "C" ARM Struct_0203bebc* GetFontSetForFontSize_020429bc(int fontSize) {
    Struct_0203bebc* var0 = NULL;
    if (fontSize == 8) var0 = data_02107800.pFontSet_10_;
    return var0;
}

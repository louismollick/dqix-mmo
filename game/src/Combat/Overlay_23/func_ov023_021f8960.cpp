#include <globaldefs.h>

struct Struct_ov023_021f8960 {
    char unknown_0_[0xc];
    short characterSpacing_c_;
    short lineSpacing_e_;
};

// USA: SetMenuWindowTextSpacing_ov023_021f8960
extern "C" ARM void SetMenuWindowTextSpacing_ov023_021f8960(char* window, short characterSpacing, unsigned short lineSpacing) {
    struct Struct_ov023_021f8960 *textSpacing = (struct Struct_ov023_021f8960 *)(window + 0x100);
    textSpacing->characterSpacing_c_ = characterSpacing;
    textSpacing->lineSpacing_e_ = lineSpacing;
}

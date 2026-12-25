#include <globaldefs.h>

// USA: GetMenuTextLabelDrawnWidth_ov023_021f8c50
extern "C" ARM unsigned short GetMenuTextLabelDrawnWidth_ov023_021f8c50(unsigned char* label) {
    return *(unsigned short*)(label + 0x3e);
}

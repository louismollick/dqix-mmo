#include <globaldefs.h>

// USA: GetMenuTextLabelDrawnHeight_ov023_021f8c60
extern "C" ARM unsigned short GetMenuTextLabelDrawnHeight_ov023_021f8c60(unsigned char* label) {
    return *(unsigned short*)(label + 0x40);
}

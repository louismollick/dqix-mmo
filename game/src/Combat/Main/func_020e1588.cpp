#include <globaldefs.h>

struct Struct_020e1568;
extern "C" void ClearVRAMAreaRange_020e1354(unsigned char* areaRange);
extern "C" void ClearCanvasRectDefinition_020e1568(struct Struct_020e1568* rectDefinition);

// USA: ResetCanvasLayout_020e1588
extern "C" ARM void ResetCanvasLayout_020e1588(unsigned char* layout) {
    *(int*)(layout + 0x0) = 0;
    *(int*)(layout + 0x4) = 0;
    *(int*)(layout + 0x8) = 0;
    ClearVRAMAreaRange_020e1354(layout + 0xc);
    ClearVRAMAreaRange_020e1354(layout + 0x18);
    ClearCanvasRectDefinition_020e1568((struct Struct_020e1568*)(layout + 0x24));
    *(int*)(layout + 0x30) = 0;
    *(int*)(layout + 0x34) = 0;
    layout[0x39] = 0;
    layout[0x38] = 0;
    layout[0x3b] = 0;
    layout[0x3a] = 0;
    layout[0x3c] = 0;
    layout[0x3d] = 0;
    layout[0x3e] = 0;
    struct CanvasLayoutFlags_020e1588 { unsigned char isOpen_0_0_ : 1; unsigned char isClosePending_0_1_ : 1; unsigned char unknown_0_2_ : 6; };
    struct CanvasLayoutFlags_020e1588* flags = (struct CanvasLayoutFlags_020e1588*)(layout + 0x3f);
    flags->isOpen_0_0_ = 0;
    flags->isClosePending_0_1_ = 0;
}

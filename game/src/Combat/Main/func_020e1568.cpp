#include <globaldefs.h>

struct Struct_020e1568 {
    int oamSizeBits_0_;
    int characterOffset_4_;
    unsigned char x_8_;
    unsigned char y_9_;
    unsigned char width_a_;
    unsigned char height_b_;
};

// USA: ClearCanvasRectDefinition_020e1568
extern "C" ARM void ClearCanvasRectDefinition_020e1568(struct Struct_020e1568* rectDefinition) {
    rectDefinition->oamSizeBits_0_ = 0;
    rectDefinition->characterOffset_4_ = 0;
    rectDefinition->y_9_ = 0;
    rectDefinition->x_8_ = 0;
    rectDefinition->height_b_ = 0;
    rectDefinition->width_a_ = 0;
}

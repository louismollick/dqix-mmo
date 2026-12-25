#include <globaldefs.h>

struct CanvasRectDefinition_020e1288_2 {
    unsigned char unknown_0_[0xa];
    unsigned char width_a_;
    unsigned char height_b_;
};

struct CanvasLayout_020e1288 {
    unsigned char unknown_0_[8];
    struct CanvasRectDefinition_020e1288_2* pRectDefinitions_8_;
};

// USA: GetFirstCanvasRectBytes_020e1288
extern "C" ARM int GetFirstCanvasRectBytes_020e1288(struct CanvasLayout_020e1288* layout) {
    struct CanvasRectDefinition_020e1288_2* firstRectDefinition = layout->pRectDefinitions_8_;
    if (firstRectDefinition != NULL) {
        return (firstRectDefinition->width_a_ * firstRectDefinition->height_b_) >> 1;
    }
    return 0;
}

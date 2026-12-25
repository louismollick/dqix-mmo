#include <globaldefs.h>

struct MenuTextureNode_ov011_02184374 {
    short id_0_;
    short unknown_2_;
    char unknown_4_[0x74 - 4];
    int unknown_74_;
    int pNext_78_;
};

// USA: InitMenuTextureNode_ov011_02184374
extern "C" ARM void InitMenuTextureNode_ov011_02184374(MenuTextureNode_ov011_02184374* node) {
    node->id_0_ = 0;
    node->unknown_2_ = 0;
    node->unknown_74_ = 0;
    node->pNext_78_ = 0;
}

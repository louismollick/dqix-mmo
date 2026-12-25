#include <globaldefs.h>

struct MenuTextureNode_ov011_0218466c {
    unsigned short id_0_;
};

// USA: FindMenuTextureNode_ov011_0218466c
extern "C" ARM void* FindMenuTextureNode_ov011_0218466c(void* menu, unsigned short id) {
    char* node = (char*)menu + 0x20;
    while (node) {
        if (((struct MenuTextureNode_ov011_0218466c*)node)->id_0_ == id) return node;
        node = *(char**)(node + 0x78);
    }
    return 0;
}

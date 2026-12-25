#include <globaldefs.h>

struct Struct_020578e8 {
    int frame_0_;
    float value_4_;
};
struct Struct_020557a4 {
    Struct_020578e8* pKey_0_;
};

// USA: GetBeffKeyValueStep_020578e8
extern "C" ARM float GetBeffKeyValueStep_020578e8(Struct_020557a4* node, Struct_020557a4* nextNode) {
    Struct_020578e8* key = node->pKey_0_;
    Struct_020578e8* nextKey = nextNode->pKey_0_;
    return (nextKey->value_4_ - key->value_4_) / (float)(nextKey->frame_0_ - key->frame_0_);
}

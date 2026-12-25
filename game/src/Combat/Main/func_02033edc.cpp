#include <globaldefs.h>

struct Struct_02033edc_3 {
    unsigned int unknown_0_[9];
};

struct Struct_02033edc_4 {
    unsigned int unknown_0_[3];
};

struct Struct_02033edc {
    struct Struct_02033edc_3 vertices_0_;
    struct Struct_02033edc_4 normal_24_;
};

struct Struct_02033edc_2 {
    unsigned char unknown_0_[0xe0];
    unsigned char stateFlags_e0_;
    unsigned char unknown_e1_[3];
    struct Struct_02033edc_3 wallTriangleVertices_e4_;
    struct Struct_02033edc_4 wallTriangleNormal_108_;
};

// USA: SetWallCollision_02033edc
extern "C" ARM void SetWallCollision_02033edc(struct Struct_02033edc_2* object, struct Struct_02033edc* wallTriangle) {
    object->stateFlags_e0_ |= 0x40;
    object->wallTriangleVertices_e4_ = wallTriangle->vertices_0_;
    object->wallTriangleNormal_108_ = wallTriangle->normal_24_;
}

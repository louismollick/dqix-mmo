#include <globaldefs.h>

struct Struct_0208b5b4_2 { int unknown_0_, unknown_4_, unknown_8_, unknown_c_; };
struct Struct_0208b5b4 { int unknown_0_, unknown_4_, unknown_8_; };

extern "C" void DrawBoxSides_0208b610(struct Struct_0208b5b4 position, unsigned short color, int width, int height, int depth, short rotationY);

// USA: func_0208b5b4
extern "C" ARM void func_0208b5b4(struct Struct_0208b5b4 position, struct Struct_0208b5b4 size, short rotationY, unsigned short color) {
    position.unknown_4_ += ((int)(size.unknown_4_ + ((unsigned int)size.unknown_4_ >> 31))) >> 1;   // v.y += height / 2 (toward zero)
    DrawBoxSides_0208b610(position, color, size.unknown_0_, size.unknown_4_, size.unknown_8_, rotationY);
}

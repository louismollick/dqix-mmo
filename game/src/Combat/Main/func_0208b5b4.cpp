#include <globaldefs.h>

struct Struct_0208b5b4_2 { int unknown_0_, unknown_4_, unknown_8_, unknown_c_; };
struct Struct_0208b5b4 { int unknown_0_, unknown_4_, unknown_8_; };

extern "C" void DrawBoxSides_0208b610(struct Struct_0208b5b4 position, unsigned short color, int width, int height, int depth, short rotationY);

// USA: func_0208b5b4
extern "C" ARM void func_0208b5b4(struct Struct_0208b5b4_2 arg0, int arg1, int arg2, short arg3, unsigned short arg4) {
    arg0.unknown_4_ += ((int)(arg1 + ((unsigned int)arg1 >> 31))) >> 1;   // v.y += height / 2 (toward zero)
    DrawBoxSides_0208b610(*(struct Struct_0208b5b4*)&arg0, arg4, arg0.unknown_c_, arg1, arg2, arg3);
}

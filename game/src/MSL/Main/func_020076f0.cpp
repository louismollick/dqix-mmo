#include <globaldefs.h>

static const double one = 1.00000000000000000000e+00;
static const double C1 = 4.16666666666666019037e-02;
static const double C2 = -1.38888888888741095749e-03;
static const double C3 = 2.48015872894767294178e-05;
static const double C4 = -2.75573143513906633035e-07;
static const double C5 = 2.08757232129817482790e-09;
static const double C6 = -1.13596475577881948265e-11;

// USA: ComputeReducedAngleCosine_020076f0
extern "C" ARM double ComputeReducedAngleCosine_020076f0(double angle, double angleTail) {
    double oneLessOffset, halfSquareLessOffset, angleSquared, polynomial, offset;
    int highWord;

    highWord = ((int*)&angle)[1] & 0x7fffffff;
    if (highWord < 0x3e400000) {
        if ((int)angle == 0) {
            return one;
        }
    }
    angleSquared = angle * angle;
    polynomial = angleSquared * (C1 + angleSquared * (C2 + angleSquared * (C3 + angleSquared * (C4 + angleSquared * (C5 + angleSquared * C6)))));
    if (highWord < 0x3fd33333) {
        return one - (0.5 * angleSquared - (angleSquared * polynomial - angle * angleTail));
    } else {
        if (highWord > 0x3fe90000) {
            offset = 0.28125;
        } else {
            ((int*)&offset)[1] = highWord - 0x00200000;
            ((int*)&offset)[0] = 0;
        }
        halfSquareLessOffset = 0.5 * angleSquared - offset;
        oneLessOffset = one - offset;
        return oneLessOffset - (halfSquareLessOffset - (angleSquared * polynomial - angle * angleTail));
    }
}

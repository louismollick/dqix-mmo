#include <globaldefs.h>

static const double
half = 5.00000000000000000000e-01,
S1 = -1.66666666666666324348e-01,
S2 = 8.33333333332248946124e-03,
S3 = -1.98412698298579493134e-04,
S4 = 2.75573137070700676789e-06,
S5 = -2.50507602534068634195e-08,
S6 = 1.58969099521155010221e-10;

// USA: ComputeReducedAngleSine_020085cc
extern "C" ARM double ComputeReducedAngleSine_020085cc(double angle, double angleTail, int hasAngleTail) {
    double angleSquared, polynomial, angleCubed;
    int highWord;

    highWord = ((int*)&angle)[1] & 0x7fffffff;
    if (highWord < 0x3e400000) {
        if ((int)angle == 0) return angle;
    }
    angleSquared = angle * angle;
    angleCubed = angleSquared * angle;
    polynomial = S2 + angleSquared * (S3 + angleSquared * (S4 + angleSquared * (S5 + angleSquared * S6)));
    if (hasAngleTail == 0) return angle + angleCubed * (S1 + angleSquared * polynomial);
    else return angle - ((angleSquared * (half * angleTail - angleCubed * polynomial) - angleTail) - angleCubed * S1);
}

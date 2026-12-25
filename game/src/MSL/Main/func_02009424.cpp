#include <globaldefs.h>

extern "C" double ComputeReducedAngleSine_020085cc(double angle, double angleTail, int hasAngleTail);
extern "C" int func_02007028(double arg0, double* arg1);
extern "C" double ComputeReducedAngleCosine_020076f0(double angle, double angleTail);

// USA: ComputeSine_02009424
extern "C" ARM double ComputeSine_02009424(double angle) {
    double reducedAngle[2];
    double angleTail = 0.0;
    int quadrant;
    int highWord;

    highWord = ((int*)&angle)[1];

    highWord &= 0x7fffffff;
    if (highWord <= 0x3fe921fb) {
        return ComputeReducedAngleSine_020085cc(angle, angleTail, 0);
    } else if (highWord >= 0x7ff00000) {
        return angle - angle;
    } else {
        quadrant = func_02007028(angle, reducedAngle);
        switch (quadrant & 3) {
        case 0:
            return ComputeReducedAngleSine_020085cc(reducedAngle[0], reducedAngle[1], 1);
        case 1:
            return ComputeReducedAngleCosine_020076f0(reducedAngle[0], reducedAngle[1]);
        case 2:
            return -ComputeReducedAngleSine_020085cc(reducedAngle[0], reducedAngle[1], 1);
        default:
            return -ComputeReducedAngleCosine_020076f0(reducedAngle[0], reducedAngle[1]);
        }
    }
}

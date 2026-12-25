#include <globaldefs.h>

extern int gZoneNPCGroupIndices_020e8de4[];

// USA: func_02098284
extern "C" ARM int func_02098284(int arg0, int arg1) {
    return gZoneNPCGroupIndices_020e8de4[arg1 % 100];
}

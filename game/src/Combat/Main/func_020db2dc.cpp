#include <globaldefs.h>




extern "C" int func_0203bd08(int arg0);
extern "C" int func_0203be4c(int arg0);
extern "C" int func_0203be40(int arg0);

// USA: GetScreenOAMBuffer_020db2dc
extern "C" ARM int GetScreenOAMBuffer_020db2dc(int indicator, int isSubScreen) {
    int oamManager = func_0203bd08(indicator);
    int subOAMBuffer = func_0203be4c(oamManager);
    if (isSubScreen != 0) return subOAMBuffer;
    return func_0203be40(oamManager);
}

#include <globaldefs.h>

// USA: SetOAMUploadEnabled_0203be58
extern "C" ARM void SetOAMUploadEnabled_0203be58(char* oamManager, int isSubScreen, int isEnabled) {
    *(oamManager + isSubScreen + 0xc) = isEnabled;
}

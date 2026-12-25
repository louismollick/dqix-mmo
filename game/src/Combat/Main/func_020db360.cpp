#include <globaldefs.h>

#if defined(jpn)
#define func_0203bd08 func_0203b760
#endif

struct Struct_020db264;
extern "C" int GetLoadingIndicatorScreen_020db9a8(struct Struct_020db264* indicator);

extern "C" void* func_0203bd08(void* arg0);
extern "C" void SetOAMUploadEnabled_0203be58(char*, int, int);

// USA: SetLoadingIndicatorOAMUpload_020db360
extern "C" ARM void SetLoadingIndicatorOAMUpload_020db360(struct Struct_020db264* indicator, int isOAMUploadEnabled) {
    void* oamManager = func_0203bd08(indicator);
    int isSubScreen = GetLoadingIndicatorScreen_020db9a8(indicator);
    SetOAMUploadEnabled_0203be58((char*)oamManager, isSubScreen & 0xff, isOAMUploadEnabled);
    SetOAMUploadEnabled_0203be58((char*)oamManager, (isSubScreen ^ 1) & 0xff, 1);
}

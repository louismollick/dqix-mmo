#include <globaldefs.h>

extern "C" void SaveAndDisableVCounterInterrupt_020d8654(void);
struct Struct_020db264;
extern "C" void SetLoadingIndicatorOAMUpload_020db360(struct Struct_020db264* indicator, int isOAMUploadEnabled);
extern "C" int GetLoadingIndicatorScreen_020db9a8(struct Struct_020db264* indicator);
extern "C" void RestoreVCounterInterrupt_020d8694(void);

// USA: SetLoadingIndicatorRequest_020db264
extern "C" ARM void SetLoadingIndicatorRequest_020db264(void* indicator, int isShown, int isFadeWaitSkipped, int isScreenBlanked, int isMainScreenForced) {
    char* indicatorBytes = (char*)indicator;
    if (*(unsigned char*)(indicatorBytes + 0x50) != 0 && isShown != 0) {
        return;
    }
    SaveAndDisableVCounterInterrupt_020d8654();
    if (isScreenBlanked == 0) {
        *(short*)(indicatorBytes + 0x66) = 0;
    }
    *(unsigned char*)(indicatorBytes + 0x50) = (unsigned char)isShown;
    *(unsigned char*)(indicatorBytes + 0x52) = (unsigned char)isFadeWaitSkipped;
    int isOAMUploadEnabled = (isShown == 0);
    unsigned char isMainForced = (unsigned char)isMainScreenForced;
    *(unsigned char*)(indicatorBytes + 0x53) = (unsigned char)isScreenBlanked;
    *(unsigned char*)(indicatorBytes + 0x54) = isMainForced;
    SetLoadingIndicatorOAMUpload_020db360((struct Struct_020db264*)indicator, isOAMUploadEnabled);
    *(unsigned char*)(indicatorBytes + 0x3c) = GetLoadingIndicatorScreen_020db9a8((struct Struct_020db264*)indicator);
    RestoreVCounterInterrupt_020d8694();
}

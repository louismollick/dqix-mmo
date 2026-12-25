#include <globaldefs.h>

extern int gMusicArchivePath_020f1730;
extern int data_ov032_02200180;

extern "C" int func_0203a974(void*, void*, void*, int, int);

// USA: func_0209c2b8
extern "C" ARM int func_0209c2b8(void* arg0) {
    return func_0203a974(arg0, &gMusicArchivePath_020f1730, &data_ov032_02200180, 0xa2000, 1);
}

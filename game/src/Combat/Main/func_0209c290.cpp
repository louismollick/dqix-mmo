#include <globaldefs.h>

extern int gMusicArchivePath_020f1730;
extern int data_ov032_02200180;

extern "C" void func_0203a974(void*, void*, void*, int, int);

// USA: OpenMusicArchive_0209c290
extern "C" ARM void OpenMusicArchive_0209c290(void* manager) {
    func_0203a974(manager, &gMusicArchivePath_020f1730, &data_ov032_02200180, 0x57000, 1);
}

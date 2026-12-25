#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"

extern "C" void func_02042804(void*, const char*, int*, int*);
extern char gSmallFontName_020f0079;
extern char gLargeFontName_020f007c;
extern int data_0210782c[];
extern int data_02107834[];
extern int data_02107830[];
extern int data_02107838[];

// USA: func_02042944
extern "C" ARM void func_02042944(void* arg0) {
    BackgroundLoader::AddLockGlobal();
    func_02042804(arg0, &gSmallFontName_020f0079, data_0210782c, data_02107834);
    func_02042804(arg0, &gLargeFontName_020f007c, data_02107830, data_02107838);
    BackgroundLoader::RemoveLockGlobal();
}

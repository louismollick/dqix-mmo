#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Resource/MonsterDefinition.h"
#include "Filesystem/FileIO.h"



extern char gMonsterDataPath_020f0a64;
extern char gMonsterDataFileName_020f0a7a;

// USA: func_0206efd8
extern "C" ARM void func_0206efd8(void* arg0, void* arg1) {
    BackgroundLoader::AddLockGlobal();
    unsigned int var0;
    void* var1 = ExtractFileFromGP2((const char*)(&gMonsterDataPath_020f0a64), (const char*)(&gMonsterDataFileName_020f0a7a), (unsigned int*)(&var0));
    func_0206f01c(static_cast<Struct_0206ef48*>(arg0), static_cast<SafeAllocator*>(arg1),
                   static_cast<Struct_0206efd8*>(var1), var0);
    BackgroundLoader::RemoveLockGlobal();
}

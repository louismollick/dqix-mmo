#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/GPC.h"
#include "Filesystem/FileIO.h"


extern char gEnemyModelArchivePath_ov000_02183a2f[];

// USA: LoadEnemyModelArchiveHeader_ov000_02166008
extern "C" ARM unsigned int LoadEnemyModelArchiveHeader_ov000_02166008(void* battleScene, GPCReadPair* reader, int isLoaderLockTaken) {
    unsigned int bufferOffset;
    if (isLoaderLockTaken) {
        BackgroundLoader::AddLockGlobal();
        BackgroundLoader::FreeAllocationsGlobal();
    }
    reader->ZeroInitialize();
    LoadAndDecompressGPCHeaderAndInnerFileInfo(&reader->pGPCFile, &reader->machine, gEnemyModelArchivePath_ov000_02183a2f, g_fileScratchSpace, &bufferOffset, 0x30000, false, NULL);
    return bufferOffset;
}

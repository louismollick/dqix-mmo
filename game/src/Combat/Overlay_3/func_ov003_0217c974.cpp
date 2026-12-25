#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "Memory/SafeAllocator.h"
#include "World/Object3D.h"
#include "Resource/GameResources.h"
#include "Graphics/TextureArena.h"

#if defined(jpn)
enum { Enum_ov003_0217c974_716 = 0x27c };
#else
enum { Enum_ov003_0217c974_716 = 0x2cc };
#endif

struct Struct_020534ac;

struct TextureVRAMArea_0203d028;
struct Vector3i;

extern char gCCHRExtension_ov003_02180c1d;
extern char data_ov003_02180c23;

struct Struct_ov003_0217fb8c { unsigned int unknown_0_[3]; };
extern struct Struct_ov003_0217fb8c data_ov003_0217fb8c;

// USA: LoadEnemyAppearanceModel_ov003_0217c974
extern "C" ARM void LoadEnemyAppearanceModel_ov003_0217c974(char* legacyBossMapGift) {
    int backgroundLoader = (int)BackgroundLoader::GetInstance();
    int archiveData, archiveSize;
    ((BackgroundLoader*)((struct Struct_020534ac*)backgroundLoader))->GetLoadedFileByID((int)(*(int*)(legacyBossMapGift + 0x130)), (void**)(&archiveData), (unsigned int*)(&archiveSize));

    void* gameResources = GetGameResources();
    ((TextureArena*)((struct TextureVRAMArea_0203d028*)((char*)gameResources + Enum_ov003_0217c974_716)))->Reset();
    ((TextureArena*)((char*)gameResources + Enum_ov003_0217c974_716))->Restore();

    unsigned int innerLength;
    const void* innerFile;
    if (FindFilesInNarcBySubstring((const void*)archiveData, &gCCHRExtension_ov003_02180c1d, &innerFile, &innerLength, 1) == 0) {
        return;
    }

    unsigned int decompressedSize;
    void* cchrData = DecompressLZ77FileIntoAllocatedSpace(&(*(SafeAllocator*)(legacyBossMapGift + 4)), innerFile, &decompressedSize);
    if (cchrData == 0) {
        return;
    }

    ObjectArchiveLoadInfo loadInfo;
    loadInfo.unk_0 = 0;
    loadInfo.fileData = cchrData;
    loadInfo.unk_14 = 0;
    loadInfo.unk_18 = 0;
    loadInfo.packageID = 0;
    loadInfo.allocator = (SafeAllocator*)(legacyBossMapGift + 4);
    loadInfo.unk_8 = decompressedSize;
    loadInfo.unk_10 = 1;
    ((Object3D*)(legacyBossMapGift + 0x80))->LoadFromCCHROrCMOTArchive(&loadInfo, 0);

    ((TextureArena*)((char*)gameResources + Enum_ov003_0217c974_716))->Save();

    struct Struct_ov003_0217fb8c scale = data_ov003_0217fb8c;
    *(int*)(legacyBossMapGift + 0xc4) = 0;
    *(int*)(legacyBossMapGift + 0xc8) = 0xfae;
    *(int*)(legacyBossMapGift + 0xcc) = 0;
    ((Object3D*)((unsigned char*)(legacyBossMapGift + 0x80)))->SetScale((Vector3i const*)&scale);

    ((Object3D*)(legacyBossMapGift + 0x80))->MaybeSetRegularAnimation((char const*)&data_ov003_02180c23, 0);
}

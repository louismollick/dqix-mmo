#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"

#define RG(u, j) (u)

struct SkillTable_0200f3a4_8;

extern const char* data_020f2a0c;
extern const char* data_020f2a18;
extern char gSpellTablePath_ov002_0216cf21[];
extern char gSkillTablePath_ov002_0216cf39[];
extern "C" void ClearSpellTable_0209a804(int*);
extern "C" void ClearSkillTable_0209a338(SkillTable_0200f3a4_8*);

// USA: QueueMenuTableLoads_ov002_02156bc8
extern "C" ARM void QueueMenuTableLoads_ov002_02156bc8(char* menu) {
    if (*(unsigned int*)(menu + RG(0x247c, 0x22ac)) & 0x10) {
        return;
    }
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    loader->AddFence();
    *(int*)(menu + 0x1ba4) = loader->QueueLoadFileInGP2(data_020f2a18, data_020f2a0c, 0);
    *(int*)(menu + RG(0x1ba8, 0x1a70)) = loader->QueueLoadFile(gSpellTablePath_ov002_0216cf21, 0);
    *(int*)(menu + RG(0x1bac, 0x1a74)) = loader->QueueLoadFile(gSkillTablePath_ov002_0216cf39, 0);
    ClearSpellTable_0209a804((int*)(menu + RG(0x2444, 0x227c)));
    ClearSkillTable_0209a338((SkillTable_0200f3a4_8*)(menu + RG(0x243c, 0x2274)));
    *(unsigned int*)(menu + RG(0x247c, 0x22ac)) |= 0x10;
}

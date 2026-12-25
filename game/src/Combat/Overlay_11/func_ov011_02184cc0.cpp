#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Brightness.h"

extern "C" void* GetCurrentMenu_ov017_021b2164(void);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* GetNPCManager_0203cf4c(void);

struct ScriptValue_ov011_02184c30;
extern "C" int func_ov011_02184c30(struct ScriptValue_ov011_02184c30* arg0);

struct Menu_ov011_021849bc;
extern "C" int TestMenuFieldUnloadFlags_ov011_021849bc(struct Menu_ov011_021849bc* menu, int flags);
extern "C" void SetMenuFieldUnloadFlags_ov011_021849ac(void* menu, unsigned int flags);

extern "C" void SaveNPCStates_0203e0a0(void* manager, unsigned short zoneId);
extern "C" void* UnloadZone_ov017_0219bf74(void);
extern "C" void ClearEffectResourcesAndMonsterModelTemplates_ov017_021a27e8(void* gameResources);

struct NPCManager_0203cfb4;
extern "C" void ResetNPCManager_0203cfb4(struct NPCManager_0203cfb4* npcManager);

extern "C" void UnloadFieldObjects_ov017_021a316c(int gameResources);

extern "C" void UnloadFieldIcons_ov017_0219b938(int gameResources);

// USA: UnloadFieldForCurrentMenu_ov011_02184cc0
extern "C" ARM int UnloadFieldForCurrentMenu_ov011_02184cc0(struct ScriptValue_ov011_02184c30* params) {
    int resources = (int)GetGameResources();
    struct Menu_ov011_021849bc* menu = (struct Menu_ov011_021849bc*)GetCurrentMenu_ov017_021b2164();
    void* npcManager = GetNPCManager_0203cf4c();
    void* zone = GetZone3D_02012fe4();

    switch (func_ov011_02184c30(params)) {
    case 0:
        if (TestMenuFieldUnloadFlags_ov011_021849bc(menu, 1)) return 1;
        SaveNPCStates_0203e0a0(npcManager, *(unsigned short*)zone);
        UnloadZone_ov017_0219bf74();
        SetMenuFieldUnloadFlags_ov011_021849ac(menu, 1);
        break;
    case 1:
        if (TestMenuFieldUnloadFlags_ov011_021849bc(menu, 2)) return 1;
        SaveNPCStates_0203e0a0(npcManager, *(unsigned short*)zone);
        ClearEffectResourcesAndMonsterModelTemplates_ov017_021a27e8((void*)resources);
        ResetNPCManager_0203cfb4((struct NPCManager_0203cfb4*)npcManager);
        UnloadFieldObjects_ov017_021a316c(resources);
        SetFlags04((GameResources*)resources, 8);
        SetFlags04((GameResources*)resources, 0x10);
        SetMenuFieldUnloadFlags_ov011_021849ac(menu, 2);
        break;
    case 2:
        if (TestMenuFieldUnloadFlags_ov011_021849bc(menu, 4)) return 1;
        UnloadFieldIcons_ov017_0219b938(resources);
        ((SafeAllocator*)((void*)(resources + 0x9c)))->Reset();
        SetMenuFieldUnloadFlags_ov011_021849ac(menu, 4);
        break;
    }
    return 1;
}

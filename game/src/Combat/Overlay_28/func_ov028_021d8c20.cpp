#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Cache.h"
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Resource/Brightness.h"

extern "C" void* GetResources_0200fb8c(int*);
struct GameResources;
void SetBrightness(GameResources*, int, int);

struct Struct_02097b34;
extern "C" void RestoreVRAMBanks_02097b34(struct Struct_02097b34* bankSwitch);

struct BGControlSave_02074bd0;
extern "C" void RestoreMainBGControl_02074bd0(struct BGControlSave_02074bd0* save);

extern "C" void LoadToMainBG1CharacterData(int arg0, int arg1, unsigned int arg2);

extern "C" void func_ov028_021d98d4(void* arg0);
extern "C" void ResetStaffRollPlayer_ov028_021d8b90(void* staffRollPlayer);

// USA: CloseStaffRoll_ov028_021d8c20
extern "C" ARM void CloseStaffRoll_ov028_021d8c20(char* staffRollPlayer) {
    void* gameState = GameState::GetInstance();
    void* gameResources = GetResources_0200fb8c((int*)gameState);
    SetBrightness((GameResources*)gameResources, -16, 0);

    *(int*)0x4000014 = 0;
    *(int*)0x4001014 = 0;

    if (((SafeAllocator*)(staffRollPlayer + 0x44))->GetSignedAllocator() != 0) {
        ((SafeAllocator*)(staffRollPlayer + 0x44))->Destroy();
    }
    RestoreVRAMBanks_02097b34((struct Struct_02097b34*)(staffRollPlayer + 0x20));
    RestoreMainBGControl_02074bd0((struct BGControlSave_02074bd0*)(staffRollPlayer + 0xc));

    void* characterData = *(void**)(staffRollPlayer + 0x40);
    if (characterData != 0) {
        memset(characterData, 0, 0x20);
        characterData = *(void**)(staffRollPlayer + 0x40);
        CleanInvalidateCacheRange((const void*)(characterData), 0x20);
        characterData = *(void**)(staffRollPlayer + 0x40);
        LoadToMainBG1CharacterData((int)characterData, 0, 0x20);
    }

    func_ov028_021d98d4(staffRollPlayer);

    unsigned int* resourceFlags = (unsigned int*)gameResources;
    ClearFlags00((GameResources*)resourceFlags, ~0u);
    ClearFlags04((GameResources*)resourceFlags, ~0u);
    ClearFlags08((GameResources*)resourceFlags, ~0u);
    SetFlags00((GameResources*)resourceFlags, *(unsigned int*)(staffRollPlayer + 0x74));
    SetFlags04((GameResources*)resourceFlags, *(unsigned int*)(staffRollPlayer + 0x78));
    SetFlags08((GameResources*)resourceFlags, *(unsigned int*)(staffRollPlayer + 0x7c));

    unsigned int* mainDisplayControl = (unsigned int*)0x4000000;
    *mainDisplayControl = (*mainDisplayControl & ~0x1f00) | (*(unsigned int*)(staffRollPlayer + 0x58) << 8);
    unsigned int* subDisplayControl = (unsigned int*)0x4001000;
    *subDisplayControl = (*subDisplayControl & ~0x1f00) | (*(unsigned int*)(staffRollPlayer + 0x5c) << 8);

    ResetStaffRollPlayer_ov028_021d8b90(staffRollPlayer);
}
